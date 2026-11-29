// =====================================================================================
// Phase 8 - Bài 05: Monte Carlo định giá quyền chọn châu Âu trên GPU — nơi quant gặp CUDA
// Chạy: nvcc -O3 -std=c++17 05_monte_carlo_option.cu -o mc && ./mc
// -------------------------------------------------------------------------------------
// Mô hình Black-Scholes: S_T = S0 * exp((r - σ²/2) T + σ √T Z),  Z ~ N(0, 1)
// Giá call = e^{-rT} * E[max(S_T - K, 0)]  ≈ e^{-rT} * (1/P) Σ max(S_T^(i) - K, 0)
// Mỗi thread sinh nhiều path (grid-stride), cộng dồn payoff local, rồi reduce (dùng lại bài 02!).
// RNG: cuRAND device API — curand_init(seed, subsequence = thread id, offset, &state); curand_normal(&state).
//   (curand_init với subsequence khác nhau đảm bảo các thread có dòng số ngẫu nhiên độc lập.)
// Mở rộng:
//   - Antithetic variates (dùng cả Z và -Z) -> giảm phương sai. So sánh sai số chuẩn.
//   - Định giá nhiều option (nhiều strike) trong 1 kernel.
//   - Asian option (payoff phụ thuộc giá trung bình trên đường đi) — path-dependent, không có công thức đóng.
//   - Tính Greeks (delta) bằng bump-and-revalue với cùng seed (common random numbers).
// =====================================================================================
#include <curand_kernel.h>
#include <algorithm>
#include <vector>
#include "cuda_common.h"

struct OptionParams {
    float S0, K, r, sigma, T;
};

// Công thức đóng Black-Scholes (CPU) để kiểm tra.
double norm_cdf(double x) { return 0.5 * std::erfc(-x / std::sqrt(2.0)); }
double bs_call(const OptionParams& p) {
    double d1 = (std::log(p.S0 / p.K) + (p.r + 0.5 * p.sigma * p.sigma) * p.T) / (p.sigma * std::sqrt(p.T));
    double d2 = d1 - p.sigma * std::sqrt(p.T);
    return p.S0 * norm_cdf(d1) - p.K * std::exp(-p.r * p.T) * norm_cdf(d2);
}

constexpr int THREADS = 256;

// TODO 1: Mỗi thread: khởi tạo curandState, mô phỏng paths_per_thread path, cộng payoff (và payoff^2 để
//         tính sai số chuẩn) vào biến local; reduce trong block (shared/warp shuffle); thread 0 ghi
//         block_sum[blockIdx.x] và block_sumsq[blockIdx.x].
__global__ void mc_call(OptionParams p, unsigned long long seed, int paths_per_thread,
                        float* block_sum, float* block_sumsq) {
    // TODO
}

int main() {
    OptionParams p{100.f, 100.f, 0.05f, 0.2f, 1.f};
    double exact = bs_call(p);
    std::printf("Black-Scholes closed form: %.4f\n", exact);  // ~10.4506

    const int blocks = 1024, paths_per_thread = 64;
    const long long total_paths = 1LL * blocks * THREADS * paths_per_thread;
    float *d_sum, *d_sumsq;
    CUDA_CHECK(cudaMalloc(&d_sum, blocks * sizeof(float)));
    CUDA_CHECK(cudaMalloc(&d_sumsq, blocks * sizeof(float)));
    CUDA_CHECK(cudaMemset(d_sum, 0, blocks * sizeof(float)));
    CUDA_CHECK(cudaMemset(d_sumsq, 0, blocks * sizeof(float)));

    GpuTimer t;
    t.start();
    mc_call<<<blocks, THREADS>>>(p, 1234ULL, paths_per_thread, d_sum, d_sumsq);
    float ms = t.stop_ms();
    CUDA_CHECK_KERNEL();

    std::vector<float> s(blocks), sq(blocks);
    CUDA_CHECK(cudaMemcpy(s.data(), d_sum, blocks * sizeof(float), cudaMemcpyDeviceToHost));
    CUDA_CHECK(cudaMemcpy(sq.data(), d_sumsq, blocks * sizeof(float), cudaMemcpyDeviceToHost));
    double sum = 0, sumsq = 0;
    for (int i = 0; i < blocks; ++i) sum += s[i], sumsq += sq[i];
    double mean = sum / total_paths;
    double var = sumsq / total_paths - mean * mean;
    double disc = std::exp(-p.r * p.T);
    double price = disc * mean;
    double stderr_ = disc * std::sqrt(std::max(var, 0.0) / total_paths);

    std::printf("  MC: %.4f ± %.4f (%lld paths, %.2f ms, %.1f M paths/s)\n", price, stderr_, total_paths, ms,
                total_paths / ms / 1e3);
    check(std::fabs(price - exact) < 4 * stderr_ + 1e-3, "MC price within 4 standard errors");
    check(stderr_ > 0 && stderr_ < 0.05, "standard error reasonable");

    // TODO 2: antithetic variates — stderr giảm bao nhiêu?
    // TODO 3: viết bản CPU đơn luồng (std::mt19937 + normal_distribution) cho cùng số path, so sánh thời gian.
    // TODO 4: Asian arithmetic-average call với 252 bước thời gian.

    cudaFree(d_sum), cudaFree(d_sumsq);
    return summary();
}
