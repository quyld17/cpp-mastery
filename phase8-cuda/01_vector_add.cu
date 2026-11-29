// =====================================================================================
// Phase 8 - Bài 01: Hello CUDA — vector add, memory model, đo bandwidth
// Chạy (cần GPU NVIDIA, xem README.md của phase 8):
//     nvcc -O3 -std=c++17 01_vector_add.cu -o vadd && ./vadd
// -------------------------------------------------------------------------------------
// Đọc: CUDA C++ Programming Guide ch.2 (Programming Model); PMPP (Hwu, Kirk, El Hajj) ch.2-3.
//  - Host (CPU) vs Device (GPU) có bộ nhớ RIÊNG. cudaMalloc / cudaMemcpy / cudaFree.
//  - Kernel: hàm __global__, gọi bằng kernel<<<numBlocks, threadsPerBlock>>>(args).
//  - Mỗi thread có threadIdx, blockIdx, blockDim, gridDim -> tự tính chỉ số phần tử của mình.
//  - Launch là BẤT ĐỒNG BỘ: CPU tiếp tục chạy; cudaDeviceSynchronize / cudaMemcpy để đợi.
//  - Grid-stride loop: kernel chạy đúng với bất kỳ số block nào.
//  - Vector add là bài "memory-bound": tốc độ bị giới hạn bởi băng thông bộ nhớ, không phải tính toán.
// =====================================================================================
#include <vector>
#include "cuda_common.h"

// TODO 1: c[i] = a[i] + b[i], dùng grid-stride loop.
__global__ void vec_add(const float* a, const float* b, float* c, int n) {
    // TODO
}

// TODO 2: SAXPY: y[i] = alpha * x[i] + y[i]
__global__ void saxpy(float alpha, const float* x, float* y, int n) {
    // TODO
}

int main() {
    // TODO 0: In thông tin GPU: name, multiProcessorCount, warpSize, sharedMemPerBlock,
    //         maxThreadsPerBlock, memoryBusWidth, memoryClockRate -> tính băng thông lý thuyết.
    cudaDeviceProp prop{};
    CUDA_CHECK(cudaGetDeviceProperties(&prop, 0));
    std::printf("GPU: %s, SMs=%d\n", prop.name, prop.multiProcessorCount);

    const int n = 1 << 26;  // 64M phần tử
    const size_t bytes = size_t(n) * sizeof(float);
    std::vector<float> a(n), b(n), c(n, 0.f);
    for (int i = 0; i < n; ++i) a[i] = float(i % 1000), b[i] = 2.f * float(i % 777);

    float *d_a = nullptr, *d_b = nullptr, *d_c = nullptr;
    // TODO 3: cudaMalloc 3 mảng, cudaMemcpy a, b sang device.

    const int threads = 256;
    const int blocks = prop.multiProcessorCount * 8;  // TODO: thử cả (n + threads - 1) / threads
    GpuTimer t;
    t.start();
    vec_add<<<blocks, threads>>>(d_a, d_b, d_c, n);
    float ms = t.stop_ms();
    CUDA_CHECK_KERNEL();

    // TODO 4: copy d_c về c.

    bool ok = true;
    for (int i = 0; i < n; ++i)
        if (c[i] != a[i] + b[i]) { ok = false; break; }
    check(ok, "vec_add correct");
    // 3 mảng * n * 4 byte (đọc a, đọc b, ghi c)
    std::printf("  vec_add: %.3f ms, effective bandwidth %.1f GB/s\n", ms, 3.0 * bytes / ms / 1e6);

    // TODO 5: chạy saxpy(2.0, d_a, d_c) và kiểm tra c[i] == 2*a[i] + (a[i] + b[i]).

    // TODO 6: Đo thời gian cudaMemcpy H2D cho 'bytes' byte -> băng thông PCIe. So sánh với kernel.
    //         Rồi thử bộ nhớ "pinned" (cudaMallocHost) cho host buffer: nhanh hơn bao nhiêu? Vì sao?
    // TODO 7: Viết lại bằng Unified Memory (cudaMallocManaged) — đơn giản hơn nhưng có page fault lần đầu.

    // TODO 8: cudaFree tất cả.
    return summary();
}
