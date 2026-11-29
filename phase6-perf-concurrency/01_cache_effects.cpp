// =====================================================================================
// Phase 6 - Bài 01: Cache, memory layout, branch prediction — tại sao "Big-O như nhau" mà chậm gấp 10 lần
// Chạy: ./run.sh -O phase6-perf-concurrency/01_cache_effects.cpp     (BẮT BUỘC -O)
// -------------------------------------------------------------------------------------
// Đọc/xem:
//   - "What every programmer should know about memory" (Ulrich Drepper) — chương 3, 6
//   - CppCon 2014: Mike Acton "Data-Oriented Design and C++"
//   - CppCon 2017: Carl Cook "When a Microsecond Is an Eternity: High Performance Trading Systems in C++"
//   - Số liệu cần nhớ: L1 ~1ns, L2 ~4ns, L3 ~10-20ns, RAM ~80-100ns, cache line 64B (Apple M-series: 128B)
//
// Bài này KHÔNG có đúng/sai cứng: bạn implement các hàm, chạy benchmark, và GHI NHẬN XÉT vào cuối file.
// Có CHECK để đảm bảo các phiên bản cho cùng kết quả.
// =====================================================================================
#include <bits/stdc++.h>
#include "bench.h"
#include "test.h"
using namespace std;

constexpr int N = 4096;

// TODO 1: Tổng ma trận N x N lưu phẳng (row-major) — duyệt theo HÀNG.
long long sum_row_major(const vector<int>& m) {
    // TODO: for i for j: m[i * N + j]
    return 0;
}
// TODO 2: Cùng ma trận — duyệt theo CỘT. Dự đoán: chậm hơn bao nhiêu lần?
long long sum_col_major(const vector<int>& m) {
    // TODO: for j for i: m[i * N + j]
    return 0;
}

// TODO 3: AoS vs SoA. Tính tổng notional (price * qty) chỉ cho các lệnh side == 'B'.
struct OrderAoS {
    long long id;
    long long price;
    int qty;
    char side;
    char pad[43];  // giả lập object "béo" như ngoài đời (timestamp, account, flags...)
};
struct OrdersSoA {
    vector<long long> id, price;
    vector<int> qty;
    vector<char> side;
};
long long notional_aos(const vector<OrderAoS>& v) {
    // TODO
    return 0;
}
long long notional_soa(const OrdersSoA& s) {
    // TODO
    return 0;
}

// TODO 4: Branch prediction. Tổng các phần tử >= 128 — chạy trên mảng chưa sort vs đã sort.
//         Sau đó viết bản branchless (dùng phép nhân/mask) và so sánh.
long long sum_ge_128(const vector<int>& v) {
    // TODO: if (x >= 128) s += x;
    return 0;
}
long long sum_ge_128_branchless(const vector<int>& v) {
    // TODO: gợi ý: s += x & -(x >= 128)  hoặc  s += (x >= 128) * x
    return 0;
}

// TODO 5: vector vs list vs map: tổng 1 triệu phần tử. (Chỉ cần viết vòng lặp.)
long long sum_list(const list<int>& l) {
    // TODO
    return 0;
}

// TODO 6: Pointer chasing — random linked "next index" trong mảng, đi N bước.
//         Cho thấy độ trễ RAM khi CPU không prefetch được.
int chase(const vector<int>& next, int steps) {
    int i = 0;
    // TODO: for steps: i = next[i];
    (void)next, (void)steps;
    return i;
}

int main() {
    mt19937 rng(123);

    vector<int> m(N * N);
    for (auto& x : m) x = (int)(rng() % 100);
    CHECK_EQ(sum_row_major(m), sum_col_major(m));
    bench::print("row-major", bench::time_ms([&] { bench::do_not_optimize(sum_row_major(m)); }));
    bench::print("col-major", bench::time_ms([&] { bench::do_not_optimize(sum_col_major(m)); }));

    const int K = 2'000'000;
    vector<OrderAoS> aos(K);
    OrdersSoA soa;
    soa.id.resize(K), soa.price.resize(K), soa.qty.resize(K), soa.side.resize(K);
    for (int i = 0; i < K; ++i) {
        long long p = 10000 + rng() % 100;
        int q = 1 + rng() % 100;
        char sd = (rng() & 1) ? 'B' : 'S';
        aos[i] = OrderAoS{i, p, q, sd, {}};
        soa.id[i] = i, soa.price[i] = p, soa.qty[i] = q, soa.side[i] = sd;
    }
    CHECK_EQ(notional_aos(aos), notional_soa(soa));
    bench::print("AoS notional", bench::time_ms([&] { bench::do_not_optimize(notional_aos(aos)); }));
    bench::print("SoA notional", bench::time_ms([&] { bench::do_not_optimize(notional_soa(soa)); }));

    vector<int> data(10'000'000);
    for (auto& x : data) x = (int)(rng() % 256);
    vector<int> sorted_data = data;
    sort(sorted_data.begin(), sorted_data.end());
    CHECK_EQ(sum_ge_128(data), sum_ge_128_branchless(data));
    bench::print("branchy, unsorted", bench::time_ms([&] { bench::do_not_optimize(sum_ge_128(data)); }));
    bench::print("branchy, sorted", bench::time_ms([&] { bench::do_not_optimize(sum_ge_128(sorted_data)); }));
    bench::print("branchless, unsorted", bench::time_ms([&] { bench::do_not_optimize(sum_ge_128_branchless(data)); }));
    // Lưu ý: ở -O2 clang có thể tự biến bản "branchy" thành branchless/SIMD -> chênh lệch biến mất.
    // Thử -O1 hoặc xem assembly (godbolt.org) để hiểu chuyện gì xảy ra.

    list<int> lst(data.begin(), data.begin() + 1'000'000);
    vector<int> vec(data.begin(), data.begin() + 1'000'000);
    CHECK_EQ(sum_list(lst), accumulate(vec.begin(), vec.end(), 0LL));
    bench::print("vector sum 1M", bench::time_ms([&] { bench::do_not_optimize(accumulate(vec.begin(), vec.end(), 0LL)); }));
    bench::print("list sum 1M", bench::time_ms([&] { bench::do_not_optimize(sum_list(lst)); }));

    // Tạo 1 chu trình ngẫu nhiên qua mọi phần tử (Sattolo) để chase không bị kẹt vòng nhỏ.
    for (int sz : {1 << 12, 1 << 16, 1 << 20, 1 << 24}) {
        vector<int> perm(sz);
        iota(perm.begin(), perm.end(), 0);
        for (int i = sz - 1; i > 0; --i) swap(perm[i], perm[rng() % i]);
        vector<int> next(sz);
        for (int i = 0; i < sz; ++i) next[perm[i]] = perm[(i + 1) % sz];
        const int steps = 2'000'000;
        double ms = bench::time_ms([&] { bench::do_not_optimize(chase(next, steps)); }, 3);
        printf("  chase working set %8zu KB: %6.2f ns/step\n", sz * sizeof(int) / 1024, ms * 1e6 / steps);
    }

    // TODO 7: GHI NHẬN XÉT (comment) — các con số bạn đo được và GIẢI THÍCH:
    //   - row vs col: ...
    //   - AoS vs SoA: ...
    //   - sorted vs unsorted: ...
    //   - list vs vector: ...
    //   - chase: ns/step tăng thế nào khi working set vượt L1/L2/L3? ...

    return tst::summary();
}
