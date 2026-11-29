// =====================================================================================
// Phase 2 - Bài 05: <algorithm> & <numeric> — đừng tự viết lại những thứ STL đã có
// Chạy: ./run.sh phase2-stl/05_algorithms.cpp
// -------------------------------------------------------------------------------------
// Phải thuộc lòng:
//   sort(b, e) / sort(b, e, cmp) / stable_sort / ranges::sort(v)  (C++20)
//   lower_bound (>= x) / upper_bound (> x) / equal_range / binary_search    (trên range đã sort)
//   min_element / max_element / minmax_element  -> trả về ITERATOR
//   accumulate(b, e, init)  — kiểu kết quả = kiểu của init! accumulate(v, 0) với tổng lớn -> tràn. Dùng 0LL.
//   partial_sum / adjacent_difference / iota / inner_product
//   reverse / rotate / unique / remove / remove_if / fill / count / count_if / find / find_if
//   all_of / any_of / none_of / transform / for_each
//   next_permutation / prev_permutation
//   nth_element (O(n) trung bình) / partial_sort
//   __builtin_popcount / std::popcount (C++20 <bit>), gcd / lcm
// Comparator phải là "strict weak ordering": dùng <, KHÔNG dùng <=.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1 (LC 1636): Sort tăng theo tần suất; cùng tần suất thì sort GIẢM theo giá trị.
vector<int> freq_sort(vector<int> nums) {
    // TODO
    return nums;
}

// TODO 2 (LC 56): Merge Intervals.
vector<vector<int>> merge_intervals(vector<vector<int>> iv) {
    // TODO
    return {};
}

// TODO 3 (LC 35): Search Insert Position — 1 dòng với lower_bound.
int search_insert(const vector<int>& nums, int target) {
    // TODO
    return 0;
}

// TODO 4: Đếm số phần tử trong [lo, hi] của mảng đã sort — dùng lower_bound + upper_bound.
int count_in_range(const vector<int>& sorted, int lo, int hi) {
    // TODO
    return 0;
}

// TODO 5: Sinh tất cả hoán vị theo thứ tự từ điển dùng next_permutation.
vector<string> all_perms(string s) {
    // TODO
    return {};
}

// TODO 6 (LC 215): Kth Largest — dùng nth_element.
int kth_largest(vector<int> nums, int k) {
    // TODO
    return 0;
}

// TODO 7: argsort — trả về mảng chỉ số sao cho v[idx[0]] <= v[idx[1]] <= ...; stable (giữ thứ tự gốc khi bằng).
//         Dùng iota + stable_sort với lambda capture v.
vector<int> argsort(const vector<int>& v) {
    // TODO
    return {};
}

// TODO 8: Tổng bình phương dùng transform_reduce hoặc inner_product. Trả về long long.
long long sum_squares(const vector<int>& v) {
    // TODO
    return 0;
}

// TODO 9: Kiểm tra: tất cả là số dương? có số chẵn nào không? (all_of / any_of) — trả về pair.
pair<bool, bool> all_pos_any_even(const vector<int>& v) {
    // TODO
    return {};
}

// TODO 10 (LC 179): Largest Number — sort chuỗi với comparator a + b > b + a.
string largest_number(const vector<int>& nums) {
    // TODO
    return "";
}

// TODO 11: Đếm số bit 1 của từng số từ 0..n (LC 338) dùng std::popcount (cần unsigned).
vector<int> count_bits(int n) {
    // TODO
    return {};
}

// TODO 12: Dùng std::ranges (C++20): trả về các số chẵn của v, bình phương, đã sort giảm.
//          Gợi ý: views::filter, views::transform, rồi copy vào vector, ranges::sort(out, greater{}).
vector<int> even_squares_desc(const vector<int>& v) {
    // TODO
    return {};
}

int main() {
    CHECK_EQ(freq_sort({1, 1, 2, 2, 2, 3}), vector<int>{3, 1, 1, 2, 2, 2});
    CHECK_EQ(freq_sort({2, 3, 1, 3, 2}), vector<int>{1, 3, 3, 2, 2});

    CHECK_EQ(merge_intervals({{1, 3}, {8, 10}, {2, 6}, {15, 18}}),
             vector<vector<int>>{{1, 6}, {8, 10}, {15, 18}});
    CHECK_EQ(merge_intervals({{1, 4}, {4, 5}}), vector<vector<int>>{{1, 5}});

    CHECK_EQ(search_insert({1, 3, 5, 6}, 5), 2);
    CHECK_EQ(search_insert({1, 3, 5, 6}, 2), 1);
    CHECK_EQ(search_insert({1, 3, 5, 6}, 7), 4);

    CHECK_EQ(count_in_range({1, 2, 2, 3, 5, 8}, 2, 5), 4);
    CHECK_EQ(count_in_range({1, 2, 3}, 4, 9), 0);

    CHECK_EQ(all_perms("bca"), vector<string>{"abc", "acb", "bac", "bca", "cab", "cba"});
    CHECK_EQ(all_perms("aab"), vector<string>{"aab", "aba", "baa"});

    CHECK_EQ(kth_largest({3, 2, 1, 5, 6, 4}, 2), 5);
    CHECK_EQ(kth_largest({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4), 4);

    CHECK_EQ(argsort({30, 10, 20, 10}), vector<int>{1, 3, 2, 0});

    CHECK_EQ(sum_squares({100000, 100000}), 20000000000LL);

    CHECK_EQ(all_pos_any_even({1, 3, 5}), pair<bool, bool>{true, false});
    CHECK_EQ(all_pos_any_even({1, -2}), pair<bool, bool>{false, true});

    CHECK_EQ(largest_number({3, 30, 34, 5, 9}), string("9534330"));
    CHECK_EQ(largest_number({0, 0}), string("0"));

    CHECK_EQ(count_bits(5), vector<int>{0, 1, 1, 2, 1, 2});

    CHECK_EQ(even_squares_desc({1, 2, 3, 4, 5, 6}), vector<int>{36, 16, 4});

    return tst::summary();
}
