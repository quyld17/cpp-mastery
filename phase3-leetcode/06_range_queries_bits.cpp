// =====================================================================================
// Phase 3 - Bài 06: Fenwick Tree, Segment Tree, Bit manipulation
// Chạy: ./run.sh phase3-leetcode/06_range_queries_bits.cpp
// -------------------------------------------------------------------------------------
// Viết dưới dạng class template tái sử dụng được — luyện template nhẹ trước phase 5.
// Bit tricks: x & -x (lowbit), x & (x-1) (xoá bit thấp nhất), __builtin_ctz/clz/popcount,
//             C++20 <bit>: std::popcount, std::countr_zero, std::bit_width, std::has_single_bit
//             1LL << k (KHÔNG phải 1 << k khi k >= 31!)
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1: Fenwick (BIT) 1-indexed bên trong, API 0-indexed bên ngoài.
template <class T>
class Fenwick {
public:
    explicit Fenwick(int n) : n_(n), t_(n + 1, T{}) {}
    void add(int i, T delta) { /* TODO */ }
    T prefix(int i) const { /* TODO: tổng [0, i] */ return T{}; }
    T range(int l, int r) const { /* TODO: tổng [l, r] */ return T{}; }

private:
    int n_;
    vector<T> t_;
};

// TODO 2: Segment tree tổng quát: nhận phép kết hợp (monoid) qua template.
//         SegTree<int, MinOp> st(v); st.update(i, x); st.query(l, r) (đóng [l, r]).
//         Gợi ý: iterative segment tree (size 2n) — ngắn và nhanh.
struct MinOp {
    static int identity() { return INT_MAX; }
    static int combine(int a, int b) { return min(a, b); }
};
struct SumOp {
    static long long identity() { return 0; }
    static long long combine(long long a, long long b) { return a + b; }
};
template <class T, class Op>
class SegTree {
public:
    explicit SegTree(const vector<T>& v) : n_((int)v.size()), t_(2 * v.size(), Op::identity()) {
        // TODO: build
    }
    void update(int i, T value) { /* TODO */ }
    T query(int l, int r) const { /* TODO */ return Op::identity(); }

private:
    int n_;
    vector<T> t_;
};

// TODO 3 (LC 315): Count of Smaller Numbers After Self — dùng Fenwick + coordinate compression.
vector<int> count_smaller(const vector<int>& nums) {
    // TODO
    return {};
}

// TODO 4 (LC 136/137): Single Number II — mọi số xuất hiện 3 lần trừ 1 số. Dùng bit counting.
int single_number_ii(const vector<int>& nums) {
    // TODO
    return 0;
}

// TODO 5 (LC 190): Reverse Bits (uint32_t).
uint32_t reverse_bits(uint32_t n) {
    // TODO
    return 0;
}

// TODO 6: Liệt kê mọi submask của mask (kể cả 0) theo thứ tự giảm: for (s = mask; ; s = (s-1) & mask)
vector<int> submasks(int mask) {
    // TODO
    return {};
}

// TODO 7 (LC 201): Bitwise AND of Numbers Range.
int range_bitwise_and(int left, int right) {
    // TODO
    return 0;
}

int main() {
    Fenwick<long long> fw(5);
    for (int i = 0; i < 5; ++i) fw.add(i, i + 1);  // [1,2,3,4,5]
    CHECK_EQ(fw.prefix(2), 6LL);
    CHECK_EQ(fw.range(1, 3), 9LL);
    fw.add(2, 10);
    CHECK_EQ(fw.range(0, 4), 25LL);

    SegTree<int, MinOp> mn({5, 2, 8, 1, 9});
    CHECK_EQ(mn.query(0, 2), 2);
    CHECK_EQ(mn.query(2, 4), 1);
    mn.update(3, 10);
    CHECK_EQ(mn.query(2, 4), 8);

    SegTree<long long, SumOp> sm({1, 3, 5});
    CHECK_EQ(sm.query(0, 2), 9LL);
    sm.update(1, 2);
    CHECK_EQ(sm.query(0, 2), 8LL);

    CHECK_EQ(count_smaller({5, 2, 6, 1}), vector<int>{2, 1, 1, 0});
    CHECK_EQ(count_smaller({-1, -1}), vector<int>{0, 0});

    CHECK_EQ(single_number_ii({0, 1, 0, 1, 0, 1, 99}), 99);
    CHECK_EQ(single_number_ii({-2, -2, 1, 1, 4, 1, 4, 4, -4, -2}), -4);

    CHECK_EQ(reverse_bits(0b00000010100101000001111010011100u), 964176192u);

    CHECK_EQ(submasks(0b101), vector<int>{5, 4, 1, 0});

    CHECK_EQ(range_bitwise_and(5, 7), 4);
    CHECK_EQ(range_bitwise_and(1, 2147483647), 0);

    return tst::summary();
}
