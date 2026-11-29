// =====================================================================================
// Phase 7 - Project 05 (CAPSTONE): Mini trading pipeline — ghép mọi thứ lại
// -------------------------------------------------------------------------------------
// Đây là project mở, không có test sẵn. Mục tiêu: một "hệ thống" nhỏ chạy end-to-end, có thể
// đưa lên GitHub và kể trong phỏng vấn.
//
//   [Feed thread]                     [Engine thread (pin 1 core, busy-spin)]
//   sinh binary messages  --SPSC-->   parse (02) -> OrderBook (01) -> Strategy (03) -> Orders
//   + gắn timestamp                   đo tick-to-trade latency bằng LatencyHistogram (04)
//
// Yêu cầu:
//  1. Tách code thành header/source thật sự (đây là lúc học tổ chức project C++):
//        capstone/
//          CMakeLists.txt
//          include/mt/{spsc_queue.h, order_book.h, feed_parser.h, stats.h, latency.h, object_pool.h}
//          src/main.cpp
//          tests/   (thử GoogleTest hoặc Catch2 qua CMake FetchContent)
//          bench/   (thử Google Benchmark)
//     -> brew install cmake ; cmake -B build -DCMAKE_BUILD_TYPE=Release ; cmake --build build
//  2. Feed thread sinh luồng AddOrder/Cancel/Execute ngẫu nhiên (seed cố định), timestamp mỗi message
//     bằng steady_clock (hoặc counter phần cứng), đẩy qua SPSCQueue (phase 6) dưới dạng block bytes.
//  3. Engine thread: parse -> cập nhật OrderBook -> Strategy đơn giản: nếu mid-price EMA ngắn cắt EMA dài
//     thì "gửi" lệnh (ghi vào một ring buffer output). Đo latency từ timestamp message tới lúc ra quyết định.
//  4. Không cấp phát động trên hot path (kiểm chứng: override operator new đếm số lần gọi sau warm-up).
//  5. In báo cáo: throughput (msg/s), p50/p99/p99.9/max latency.
//  6. Viết README cho project: kiến trúc, các tối ưu đã làm và số đo TRƯỚC/SAU mỗi tối ưu.
//
// Tối ưu gợi ý (đo từng bước!): -O3 -march=native, LTO, cache-line alignment, tránh false sharing,
// branch hint [[likely]]/[[unlikely]], flat array order book, intrusive list, prefetch, huge pages (Linux).
// Trên Linux có thêm: isolcpus, taskset/pthread_setaffinity_np, perf stat / perf record.
// =====================================================================================
#include <cstdio>

int main() {
    std::puts("Capstone: xem hướng dẫn trong comment đầu file và tạo project CMake riêng.");
    return 0;
}
