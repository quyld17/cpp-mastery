// Helper dùng chung cho các bài CUDA.
#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>

#define CUDA_CHECK(call)                                                                  \
    do {                                                                                  \
        cudaError_t err_ = (call);                                                        \
        if (err_ != cudaSuccess) {                                                        \
            std::fprintf(stderr, "CUDA error '%s' at %s:%d\n", cudaGetErrorString(err_),  \
                         __FILE__, __LINE__);                                             \
            std::exit(1);                                                                 \
        }                                                                                 \
    } while (0)

// Kiểm tra lỗi sau khi launch kernel (lỗi cấu hình launch + lỗi khi chạy).
#define CUDA_CHECK_KERNEL()                       \
    do {                                          \
        CUDA_CHECK(cudaGetLastError());           \
        CUDA_CHECK(cudaDeviceSynchronize());      \
    } while (0)

// Đo thời gian GPU bằng cudaEvent (chính xác hơn đo bằng clock CPU vì launch là bất đồng bộ).
struct GpuTimer {
    cudaEvent_t start_, stop_;
    GpuTimer() { cudaEventCreate(&start_); cudaEventCreate(&stop_); }
    ~GpuTimer() { cudaEventDestroy(start_); cudaEventDestroy(stop_); }
    void start() { cudaEventRecord(start_); }
    float stop_ms() {
        cudaEventRecord(stop_);
        cudaEventSynchronize(stop_);
        float ms = 0;
        cudaEventElapsedTime(&ms, start_, stop_);
        return ms;
    }
};

inline int g_pass = 0, g_fail = 0;
inline void check(bool ok, const char* what) {
    if (ok) { ++g_pass; std::printf("  [ OK ] %s\n", what); }
    else    { ++g_fail; std::printf("  [FAIL] %s\n", what); }
}
inline int summary() {
    std::printf("%s %d/%d checks passed\n", g_fail ? "[FAILED]" : "[ALL PASSED]", g_pass, g_pass + g_fail);
    return g_fail ? 1 : 0;
}
