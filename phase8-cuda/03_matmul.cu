// =====================================================================================
// Phase 8 - Bài 03: Matrix multiplication — naive -> tiled shared memory -> (so với cuBLAS)
// Chạy: nvcc -O3 -std=c++17 03_matmul.cu -o matmul -lcublas && ./matmul
// -------------------------------------------------------------------------------------
// Đọc: PMPP ch.5 (Memory architecture & data locality), ch.6 (Performance considerations).
//      Simon Boehm, "How to Optimize a CUDA Matmul Kernel for cuBLAS-like Performance" (blog) — RẤT NÊN ĐỌC.
//  naive: mỗi thread tính 1 phần tử C, đọc cả hàng A + cột B từ global memory -> memory-bound.
//  tiled: block nạp tile TILExTILE của A và B vào __shared__, __syncthreads, tính, lặp qua K/TILE tile.
//         -> mỗi phần tử global được đọc TILE lần ít hơn.
//  Nâng cao: mỗi thread tính nhiều phần tử (register tiling), vectorized load (float4), double buffering.
//  Coalescing: các thread liên tiếp trong warp nên đọc địa chỉ liên tiếp -> chú ý threadIdx.x ứng với CỘT.
// Ma trận row-major, C[M x N] = A[M x K] * B[K x N].
// =====================================================================================
#include <vector>
#include <random>
#include <cublas_v2.h>
#include "cuda_common.h"

constexpr int TILE = 32;

__global__ void matmul_naive(const float* A, const float* B, float* C, int M, int N, int K) {
    // TODO: row = blockIdx.y*blockDim.y + threadIdx.y; col = blockIdx.x*blockDim.x + threadIdx.x
}

__global__ void matmul_tiled(const float* A, const float* B, float* C, int M, int N, int K) {
    __shared__ float As[TILE][TILE];
    __shared__ float Bs[TILE][TILE];
    // TODO: for t in 0..ceil(K/TILE): load As, Bs (0 nếu ngoài biên); __syncthreads; cộng dồn; __syncthreads
}

void matmul_cpu(const std::vector<float>& A, const std::vector<float>& B, std::vector<float>& C, int M, int N, int K) {
    for (int i = 0; i < M; ++i)
        for (int k = 0; k < K; ++k) {  // thứ tự i-k-j: cache-friendly trên CPU (nhớ phase 6!)
            float a = A[i * K + k];
            for (int j = 0; j < N; ++j) C[i * N + j] += a * B[k * N + j];
        }
}

int main() {
    const int M = 1024, N = 1024, K = 1024;
    std::vector<float> A(M * K), B(K * N), C(M * N), ref(M * N, 0.f);
    std::mt19937 rng(0);
    std::uniform_real_distribution<float> dist(-1.f, 1.f);
    for (auto& x : A) x = dist(rng);
    for (auto& x : B) x = dist(rng);
    matmul_cpu(A, B, ref, M, N, K);

    float *dA, *dB, *dC;
    CUDA_CHECK(cudaMalloc(&dA, A.size() * 4));
    CUDA_CHECK(cudaMalloc(&dB, B.size() * 4));
    CUDA_CHECK(cudaMalloc(&dC, C.size() * 4));
    CUDA_CHECK(cudaMemcpy(dA, A.data(), A.size() * 4, cudaMemcpyHostToDevice));
    CUDA_CHECK(cudaMemcpy(dB, B.data(), B.size() * 4, cudaMemcpyHostToDevice));

    auto verify = [&](const char* name, float ms) {
        CUDA_CHECK(cudaMemcpy(C.data(), dC, C.size() * 4, cudaMemcpyDeviceToHost));
        float max_err = 0;
        for (size_t i = 0; i < C.size(); ++i) max_err = std::fmax(max_err, std::fabs(C[i] - ref[i]));
        double gflops = 2.0 * M * N * K / (ms * 1e6);
        char buf[160];
        std::snprintf(buf, sizeof buf, "%-8s %8.3f ms  %8.1f GFLOP/s  max_err=%.2e", name, ms, gflops, max_err);
        check(max_err < 1e-2f, buf);
    };

    dim3 block(TILE, TILE), grid((N + TILE - 1) / TILE, (M + TILE - 1) / TILE);
    GpuTimer t;

    CUDA_CHECK(cudaMemset(dC, 0, C.size() * 4));
    t.start();
    matmul_naive<<<grid, block>>>(dA, dB, dC, M, N, K);
    float ms = t.stop_ms();
    CUDA_CHECK_KERNEL();
    verify("naive", ms);

    CUDA_CHECK(cudaMemset(dC, 0, C.size() * 4));
    t.start();
    matmul_tiled<<<grid, block>>>(dA, dB, dC, M, N, K);
    ms = t.stop_ms();
    CUDA_CHECK_KERNEL();
    verify("tiled", ms);

    // cuBLAS (column-major!). Mẹo: C^T = B^T * A^T, nên gọi với (B, A) và đổi M/N để dùng dữ liệu row-major.
    cublasHandle_t h;
    cublasCreate(&h);
    const float alpha = 1.f, beta = 0.f;
    cublasSgemm(h, CUBLAS_OP_N, CUBLAS_OP_N, N, M, K, &alpha, dB, N, dA, K, &beta, dC, N);  // warm-up
    t.start();
    cublasSgemm(h, CUBLAS_OP_N, CUBLAS_OP_N, N, M, K, &alpha, dB, N, dA, K, &beta, dC, N);
    ms = t.stop_ms();
    CUDA_CHECK_KERNEL();
    verify("cuBLAS", ms);
    cublasDestroy(h);

    // TODO: kernel 2D register tiling (mỗi thread tính 4x4 hoặc 8x8 phần tử) — mục tiêu > 50% cuBLAS.
    // TODO: profile bằng Nsight Compute (ncu) — xem "Memory Throughput" và "Achieved Occupancy".

    cudaFree(dA), cudaFree(dB), cudaFree(dC);
    return summary();
}
