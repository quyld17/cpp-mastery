// =====================================================================================
// Phase 8 - Bài 02: Parallel reduction — bài kinh điển để hiểu shared memory, warp, divergence
// Chạy: nvcc -O3 -std=c++17 02_reduction.cu -o reduce && ./reduce
// -------------------------------------------------------------------------------------
// Đọc: Mark Harris, "Optimizing Parallel Reduction in CUDA" (NVIDIA slides) — làm theo từng bước.
//  v0: mỗi thread atomicAdd vào 1 biến global                     -> cực chậm (serialize)
//  v1: shared memory, interleaved addressing (if (tid % (2*s) == 0)) -> warp divergence
//  v2: sequential addressing (s = blockDim/2; s > 0; s >>= 1)       -> hết divergence & bank conflict
//  v3: mỗi thread cộng nhiều phần tử trước khi vào shared (grid-stride) -> ít block hơn, nhiều việc/thread
//  v4: warp shuffle (__shfl_down_sync) cho 32 phần tử cuối -> không cần __syncthreads ở đó
//  Baseline: cub::DeviceReduce::Sum (thư viện CUB đi kèm CUDA) — xem bạn đạt bao nhiêu % của nó.
// Kết quả mỗi block ghi vào partial[blockIdx.x]; host (hoặc kernel thứ 2 / atomicAdd) cộng phần còn lại.
// =====================================================================================
#include <vector>
#include <numeric>
#include "cuda_common.h"

constexpr int THREADS = 256;

__global__ void reduce_v0_atomic(const float* in, float* out, int n) {
    // TODO: mỗi thread atomicAdd(out, in[i]) (grid-stride)
}

__global__ void reduce_v1_interleaved(const float* in, float* partial, int n) {
    __shared__ float s[THREADS];
    // TODO: load 1 phần tử/thread vào s[tid] (0 nếu ngoài biên), __syncthreads,
    //       for (s=1; s<blockDim.x; s*=2) if (tid % (2*s) == 0) s[tid] += s[tid+s]; __syncthreads
    //       tid 0 ghi partial[blockIdx.x]
}

__global__ void reduce_v2_sequential(const float* in, float* partial, int n) {
    __shared__ float s[THREADS];
    // TODO
}

__global__ void reduce_v3_multi(const float* in, float* partial, int n) {
    __shared__ float s[THREADS];
    // TODO: mỗi thread cộng dồn grid-stride vào biến local trước, rồi giống v2
}

__device__ float warp_reduce_sum(float v) {
    // TODO: for (int off = 16; off > 0; off >>= 1) v += __shfl_down_sync(0xffffffff, v, off);
    return v;
}

__global__ void reduce_v4_shuffle(const float* in, float* partial, int n) {
    // TODO: cộng grid-stride vào local -> warp_reduce_sum -> lane 0 mỗi warp ghi vào shared[warpId]
    //       -> warp 0 reduce tiếp các giá trị trong shared -> thread 0 ghi partial[blockIdx.x]
}

int main() {
    const int n = 1 << 25;
    std::vector<float> h(n);
    for (int i = 0; i < n; ++i) h[i] = float((i * 7) % 13) * 0.5f;
    double expected = std::accumulate(h.begin(), h.end(), 0.0);

    float *d_in, *d_out;
    CUDA_CHECK(cudaMalloc(&d_in, n * sizeof(float)));
    CUDA_CHECK(cudaMemcpy(d_in, h.data(), n * sizeof(float), cudaMemcpyHostToDevice));
    const int max_blocks = (n + THREADS - 1) / THREADS;
    CUDA_CHECK(cudaMalloc(&d_out, max_blocks * sizeof(float)));
    std::vector<float> partial(max_blocks);

    auto run = [&](const char* name, auto kernel, int blocks, bool atomic_single) {
        CUDA_CHECK(cudaMemset(d_out, 0, max_blocks * sizeof(float)));
        GpuTimer t;
        t.start();
        kernel<<<blocks, THREADS>>>(d_in, d_out, n);
        float ms = t.stop_ms();
        CUDA_CHECK_KERNEL();
        int cnt = atomic_single ? 1 : blocks;
        CUDA_CHECK(cudaMemcpy(partial.data(), d_out, cnt * sizeof(float), cudaMemcpyDeviceToHost));
        double sum = std::accumulate(partial.begin(), partial.begin() + cnt, 0.0);
        bool ok = std::fabs(sum - expected) <= 1e-3 * std::fabs(expected);
        char buf[128];
        std::snprintf(buf, sizeof buf, "%-22s %8.3f ms  %7.1f GB/s", name, ms, n * 4.0 / ms / 1e6);
        check(ok, buf);
    };

    run("v0 atomic", reduce_v0_atomic, 1024, true);
    run("v1 interleaved", reduce_v1_interleaved, max_blocks, false);
    run("v2 sequential", reduce_v2_sequential, max_blocks, false);
    run("v3 multi-element", reduce_v3_multi, 1024, false);
    run("v4 warp shuffle", reduce_v4_shuffle, 1024, false);
    // TODO: thêm baseline cub::DeviceReduce::Sum (#include <cub/cub.cuh>)
    // TODO: vì sao kết quả float có sai số so với double? Thử Kahan summation hoặc tích luỹ bằng double.

    cudaFree(d_in), cudaFree(d_out);
    return summary();
}
