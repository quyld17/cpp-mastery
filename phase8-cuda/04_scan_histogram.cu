// =====================================================================================
// Phase 8 - Bài 04: Histogram (atomics, privatization) & Prefix scan
// Chạy: nvcc -O3 -std=c++17 04_scan_histogram.cu -o scan && ./scan
// -------------------------------------------------------------------------------------
// Đọc: PMPP ch.9 (Histogram), ch.11 (Prefix sum); GPU Gems 3 ch.39 "Parallel Prefix Sum with CUDA".
//  Histogram:
//    v1: atomicAdd trực tiếp vào global bins  -> contention cao khi dữ liệu lệch
//    v2: privatization — mỗi block có bins riêng trong __shared__, cuối cùng cộng vào global
//  Scan (exclusive prefix sum):
//    block_scan: Blelloch (up-sweep + down-sweep) hoặc Hillis-Steele trong 1 block (<= 1024 phần tử)
//    full scan: (1) scan từng block + ghi tổng block, (2) scan mảng tổng block, (3) cộng offset vào từng block
//  Ứng dụng: stream compaction, radix sort, tính cumulative volume...
// =====================================================================================
#include <vector>
#include <random>
#include "cuda_common.h"

constexpr int BINS = 256;
constexpr int SCAN_BLOCK = 1024;  // mỗi block scan 1024 phần tử (512 thread * 2)

__global__ void hist_global(const unsigned char* in, unsigned int* bins, int n) {
    // TODO
}

__global__ void hist_shared(const unsigned char* in, unsigned int* bins, int n) {
    __shared__ unsigned int local[BINS];
    // TODO: khởi tạo local = 0 (các thread chia nhau), __syncthreads, atomicAdd vào local,
    //       __syncthreads, cộng local vào bins (atomicAdd global)
}

// Exclusive scan trong mỗi block cho SCAN_BLOCK phần tử; ghi tổng block vào block_sums[blockIdx.x] (nếu != nullptr).
__global__ void block_scan(const int* in, int* out, int* block_sums, int n) {
    __shared__ int s[SCAN_BLOCK];
    // TODO: Blelloch scan
}

__global__ void add_offsets(int* out, const int* scanned_block_sums, int n) {
    // TODO: out[i] += scanned_block_sums[blockIdx.x]
}

// Host: scan đệ quy nhiều cấp.
void exclusive_scan(const int* d_in, int* d_out, int n) {
    // TODO:
    // int blocks = (n + SCAN_BLOCK - 1) / SCAN_BLOCK;
    // block_scan<<<blocks, SCAN_BLOCK / 2>>>(d_in, d_out, d_sums, n);
    // nếu blocks > 1: exclusive_scan(d_sums, d_sums_scanned, blocks) (đệ quy); add_offsets<<<blocks, SCAN_BLOCK>>>(...)
}

int main() {
    // ---- Histogram ----
    const int n = 1 << 26;
    std::vector<unsigned char> data(n);
    std::mt19937 rng(1);
    for (auto& x : data) x = (rng() % 10 == 0) ? (unsigned char)(rng() % 256) : 'A';  // dữ liệu lệch
    std::vector<unsigned int> ref(BINS, 0);
    for (auto x : data) ref[x]++;

    unsigned char* d_data;
    unsigned int* d_bins;
    CUDA_CHECK(cudaMalloc(&d_data, n));
    CUDA_CHECK(cudaMalloc(&d_bins, BINS * sizeof(unsigned int)));
    CUDA_CHECK(cudaMemcpy(d_data, data.data(), n, cudaMemcpyHostToDevice));
    std::vector<unsigned int> got(BINS);
    GpuTimer t;

    for (int version = 1; version <= 2; ++version) {
        CUDA_CHECK(cudaMemset(d_bins, 0, BINS * sizeof(unsigned int)));
        t.start();
        if (version == 1) hist_global<<<1024, 256>>>(d_data, d_bins, n);
        else hist_shared<<<1024, 256>>>(d_data, d_bins, n);
        float ms = t.stop_ms();
        CUDA_CHECK_KERNEL();
        CUDA_CHECK(cudaMemcpy(got.data(), d_bins, BINS * sizeof(unsigned int), cudaMemcpyDeviceToHost));
        char buf[96];
        std::snprintf(buf, sizeof buf, "histogram v%d  %.3f ms", version, ms);
        check(got == ref, buf);
    }

    // ---- Scan ----
    for (int m : {1000, 1024, 5000, 1 << 22}) {
        std::vector<int> in(m), out(m), expect(m);
        for (int i = 0; i < m; ++i) in[i] = int(rng() % 10);
        int acc = 0;
        for (int i = 0; i < m; ++i) expect[i] = acc, acc += in[i];
        int *d_in, *d_out;
        CUDA_CHECK(cudaMalloc(&d_in, m * sizeof(int)));
        CUDA_CHECK(cudaMalloc(&d_out, m * sizeof(int)));
        CUDA_CHECK(cudaMemcpy(d_in, in.data(), m * sizeof(int), cudaMemcpyHostToDevice));
        CUDA_CHECK(cudaMemset(d_out, 0, m * sizeof(int)));
        exclusive_scan(d_in, d_out, m);
        CUDA_CHECK_KERNEL();
        CUDA_CHECK(cudaMemcpy(out.data(), d_out, m * sizeof(int), cudaMemcpyDeviceToHost));
        char buf[64];
        std::snprintf(buf, sizeof buf, "exclusive_scan n=%d", m);
        check(out == expect, buf);
        cudaFree(d_in), cudaFree(d_out);
    }
    // TODO: so sánh tốc độ với thrust::exclusive_scan (#include <thrust/scan.h>, <thrust/device_ptr.h>).

    cudaFree(d_data), cudaFree(d_bins);
    return summary();
}
