// =====================================================================================
// Phase 3 - Bài 04: Dynamic Programming kiểu C++
// Chạy: ./run.sh phase3-leetcode/04_dp.cpp
// -------------------------------------------------------------------------------------
//   vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));   // 2D
//   vector<int> memo(n, -1);                                 // memo
//   memset(arr, 0x3f, sizeof arr) -> mỗi int = 0x3f3f3f3f (~1e9) — INF kinh điển cho mảng C
//   bitset<N> — DP tập con/tổng nhanh gấp ~64 lần (subset sum: bs |= bs << x)
//   Mảng lớn cố định: đặt static/global (stack chỉ ~8MB).
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1 (LC 322): Coin Change — bottom-up.
int coin_change(const vector<int>& coins, int amount) {
    // TODO
    return -1;
}

// TODO 2 (LC 300): LIS O(n log n) — mảng tails + lower_bound.
int length_of_lis(const vector<int>& nums) {
    // TODO
    return 0;
}

// TODO 3 (LC 1143): LCS — 2D vector, sau đó tối ưu còn 1D (2 hàng).
int lcs(const string& a, const string& b) {
    // TODO
    return 0;
}

// TODO 4 (LC 72): Edit Distance.
int min_distance(const string& a, const string& b) {
    // TODO
    return 0;
}

// TODO 5 (LC 416): Partition Equal Subset Sum — dùng bitset<10001>. (sum(nums)/2 <= 10000)
bool can_partition(const vector<int>& nums) {
    // TODO
    return false;
}

// TODO 6 (LC 198): House Robber — top-down memo bằng lambda đệ quy + vector<int> memo(n, -1).
int rob(const vector<int>& nums) {
    // TODO
    return 0;
}

// TODO 7 (LC 312): Burst Balloons — interval DP.
int max_coins(vector<int> nums) {
    // TODO
    return 0;
}

// TODO 8 (LC 121/122/309): Best time to buy & sell stock with cooldown — state machine DP.
//         (Bài toán "quant-flavored" kinh điển, hay gặp ở vòng OA của các công ty trading.)
int max_profit_cooldown(const vector<int>& prices) {
    // TODO
    return 0;
}

// TODO 9 (LC 188): Best time to buy & sell stock IV — tối đa k giao dịch.
int max_profit_k(int k, const vector<int>& prices) {
    // TODO
    return 0;
}

// TODO 10 (LC 1349-like, bitmask DP): Travelling Salesman nhỏ — chi phí chu trình ngắn nhất qua mọi
//         đỉnh bắt đầu & kết thúc ở 0. n <= 15. dp[mask][v].
int tsp(const vector<vector<int>>& dist) {
    // TODO
    return 0;
}

int main() {
    CHECK_EQ(coin_change({1, 2, 5}, 11), 3);
    CHECK_EQ(coin_change({2}, 3), -1);
    CHECK_EQ(coin_change({1}, 0), 0);

    CHECK_EQ(length_of_lis({10, 9, 2, 5, 3, 7, 101, 18}), 4);
    CHECK_EQ(length_of_lis({7, 7, 7}), 1);

    CHECK_EQ(lcs("abcde", "ace"), 3);
    CHECK_EQ(lcs("abc", "def"), 0);

    CHECK_EQ(min_distance("horse", "ros"), 3);
    CHECK_EQ(min_distance("intention", "execution"), 5);

    CHECK(can_partition({1, 5, 11, 5}));
    CHECK(!can_partition({1, 2, 3, 5}));

    CHECK_EQ(rob({2, 7, 9, 3, 1}), 12);
    CHECK_EQ(rob({}), 0);

    CHECK_EQ(max_coins({3, 1, 5, 8}), 167);

    CHECK_EQ(max_profit_cooldown({1, 2, 3, 0, 2}), 3);
    CHECK_EQ(max_profit_k(2, {3, 2, 6, 5, 0, 3}), 7);
    CHECK_EQ(max_profit_k(2, {2, 4, 1}), 2);

    CHECK_EQ(tsp({{0, 10, 15, 20}, {10, 0, 35, 25}, {15, 35, 0, 30}, {20, 25, 30, 0}}), 80);

    return tst::summary();
}
