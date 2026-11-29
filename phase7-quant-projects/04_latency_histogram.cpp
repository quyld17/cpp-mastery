// =====================================================================================
// Phase 7 - Project 04: Đo latency đúng cách — histogram & percentile
// Chạy: ./run.sh -O phase7-quant-projects/04_latency_histogram.cpp
// -------------------------------------------------------------------------------------
// Trong trading, TRUNG BÌNH gần như vô nghĩa. Người ta nhìn p50, p99, p99.9, max (tail latency).
// Lưu từng mẫu rồi sort thì tốn bộ nhớ và chậm -> dùng histogram kiểu HdrHistogram:
//   - Chia trục giá trị theo lũy thừa 2 (bucket chính = bit_width(v)), mỗi bucket chia 2^S sub-bucket tuyến tính
//     -> sai số tương đối <= 1/2^S, bộ nhớ cố định (vd. 64 * 32 counters), record() O(1) không cấp phát.
//   - percentile(p): duyệt cộng dồn tới khi >= p * count, trả về CẬN TRÊN của sub-bucket đó.
// Đo thời gian:
//   - steady_clock::now() tốn ~20-40ns (trên mac có thể khác) -> tự đo xem.
//   - x86: rdtsc / rdtscp (~7ns). ARM: đọc cntvct_el0.
//   - Coordinated omission: hãy tìm hiểu khái niệm này (Gil Tene, "How NOT to Measure Latency").
// =====================================================================================
#include <bits/stdc++.h>
#include "bench.h"
#include "test.h"
using namespace std;

class LatencyHistogram {
public:
    static constexpr int SUB_BITS = 5;  // 32 sub-bucket -> sai số ~3%
    void record(uint64_t v) noexcept {
        // TODO: tính (bucket, sub) từ v; ++counts_[...]; cập nhật count_, min_, max_, sum_
    }
    uint64_t count() const noexcept { return count_; }
    uint64_t min() const noexcept { return min_; }
    uint64_t max() const noexcept { return max_; }
    double mean() const noexcept { return count_ ? double(sum_) / count_ : 0; }
    // p trong [0, 100]. Trả về cận trên của bucket chứa percentile p (không vượt quá max()).
    uint64_t percentile(double p) const noexcept {
        // TODO
        return 0;
    }
    void print(const char* name) const {
        printf("  %-22s n=%-8llu p50=%-6llu p99=%-6llu p99.9=%-7llu max=%-8llu mean=%.1f (ns)\n", name,
               (unsigned long long)count(), (unsigned long long)percentile(50), (unsigned long long)percentile(99),
               (unsigned long long)percentile(99.9), (unsigned long long)max(), mean());
    }

private:
    // 65 bucket chính (bit_width 0..64) * 2^SUB_BITS sub-bucket
    array<uint64_t, 65 * (1 << SUB_BITS)> counts_{};
    uint64_t count_ = 0, min_ = UINT64_MAX, max_ = 0, sum_ = 0;
};

// TODO: đo latency TỪNG LẦN gọi của f (n lần), ghi vào histogram.
template <class F>
LatencyHistogram measure(F&& f, int n) {
    LatencyHistogram h;
    // TODO: for: t0 = steady_clock::now(); f(); t1 = ...; h.record(ns)
    (void)f, (void)n;
    return h;
}

int main() {
    LatencyHistogram h;
    for (uint64_t v = 1; v <= 10000; ++v) h.record(v);
    CHECK_EQ(h.count(), 10000ull);
    CHECK_EQ(h.min(), 1ull);
    CHECK_EQ(h.max(), 10000ull);
    CHECK_NEAR(h.mean(), 5000.5, 1e-9);
    auto within = [](uint64_t got, double want, double rel) { return got >= want * (1 - rel) && got <= want * (1 + rel); };
    CHECK(within(h.percentile(50), 5000, 0.04));
    CHECK(within(h.percentile(99), 9900, 0.04));
    CHECK_EQ(h.percentile(100), 10000ull);

    LatencyHistogram small;
    for (uint64_t v : {0, 1, 2, 3}) small.record(v);
    CHECK_EQ(small.percentile(100), 3ull);
    CHECK_EQ(small.percentile(25), 0ull);

    // ---- Thí nghiệm (chạy với -O) ----
    measure([] {}, 100000).print("empty (clock overhead)");

    vector<void*> keep;
    keep.reserve(200000);
    measure([&] { keep.push_back(malloc(64)); }, 200000).print("malloc(64)");
    for (void* p : keep) free(p);

    map<int, int> m;
    mt19937 rng(3);
    measure([&] { m[rng()] = 1; }, 200000).print("map insert");

    unordered_map<int, int> um;
    measure([&] { um[rng()] = 1; }, 200000).print("unordered_map insert");
    // TODO: quan sát max/p99.9 của unordered_map — rehash gây spike! Thử um.reserve trước rồi đo lại.
    // TODO: đo OrderBook (project 01) add_limit/cancel và ObjectPool (phase 6) bằng histogram này.

    return tst::summary();
}
