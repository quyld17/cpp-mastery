// =====================================================================================
// Phase 2 - Bài 01: std::vector — container bạn dùng 80% thời gian
// Chạy: ./run.sh phase2-stl/01_vector.cpp
// -------------------------------------------------------------------------------------
// Java ArrayList<Integer>  ->  C++ vector<int>  (lưu int trực tiếp, liên tục trong bộ nhớ, cache-friendly)
//
// Cheat sheet:
//   vector<int> v(n);              // n phần tử = 0
//   vector<int> v(n, -1);          // n phần tử = -1
//   vector<int> v{1, 2, 3};        // initializer list   (CẨN THẬN: v{5} là 1 phần tử 5, v(5) là 5 số 0)
//   vector<vector<int>> g(r, vector<int>(c, 0));
//   v.push_back(x) / v.emplace_back(args...) / v.pop_back() / v.back() / v.front()
//   v.size() (unsigned!) / v.empty() / v.clear() / v.resize(n) / v.reserve(n)
//   v.insert(v.begin() + i, x) / v.erase(v.begin() + i)    // O(n)
//   v[i] (không check bounds) vs v.at(i) (throw out_of_range)
//   v.begin(), v.end(), v.rbegin(), v.rend()
//   Erase-remove idiom: v.erase(remove(v.begin(), v.end(), x), v.end());   // C++20: std::erase(v, x)
//   vector<bool> là specialization đặc biệt (bit-packed) — v[i] không trả về bool&. Tránh khi có thể.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1: Tạo lưới r x c toàn giá trị val.
vector<vector<int>> make_grid(int r, int c, int val) {
    // TODO
    return {};
}

// TODO 2: Xoá mọi phần tử bằng x bằng erase-remove idiom (1 dòng). Sau đó thử std::erase (C++20).
void remove_all(vector<int>& v, int x) {
    // TODO
}

// TODO 3 (LC 189): Rotate array sang phải k bước, in-place.
//         Cách 1: std::rotate. Cách 2: 3 lần std::reverse. Làm cả 2.
void rotate_right(vector<int>& v, int k) {
    // TODO
}

// TODO 4: Flatten lưới 2D thành 1D. Dùng reserve trước để tránh realloc.
//         Câu hỏi: reserve(n) khác resize(n) thế nào? capacity vs size?
vector<int> flatten(const vector<vector<int>>& g) {
    // TODO
    return {};
}

// TODO 5: Transpose ma trận r x c -> c x r.
vector<vector<int>> transpose(const vector<vector<int>>& m) {
    // TODO
    return {};
}

// TODO 6 (LC 54): Spiral order.
vector<int> spiral(const vector<vector<int>>& m) {
    // TODO
    return {};
}

// TODO 7: Đếm số lần vector phải cấp phát lại (capacity thay đổi) khi push_back n phần tử từ rỗng.
//         Quan sát hệ số tăng trưởng (libc++ = 2x, MSVC = 1.5x). Sau đó trả lời: push_back amortized O(1) vì sao?
int count_reallocs(int n) {
    // TODO
    return 0;
}

// TODO 8 (LC 26): Remove Duplicates from Sorted Array — trả về k, k phần tử đầu là unique.
//         Làm 2 cách: tự viết 2 con trỏ, và dùng std::unique.
int remove_dups_sorted(vector<int>& v) {
    // TODO
    return 0;
}

// TODO 9: Sinh tất cả tập con (power set) của nums dùng bitmask. Thứ tự: mask từ 0 tới 2^n - 1,
//         trong mỗi tập con giữ thứ tự gốc.
vector<vector<int>> subsets(const vector<int>& nums) {
    // TODO
    return {};
}

int main() {
    auto g = make_grid(2, 3, 7);
    CHECK_EQ(g, vector<vector<int>>{{7, 7, 7}, {7, 7, 7}});

    vector<int> a{1, 2, 1, 3, 1};
    remove_all(a, 1);
    CHECK_EQ(a, vector<int>{2, 3});

    vector<int> r{1, 2, 3, 4, 5, 6, 7};
    rotate_right(r, 3);
    CHECK_EQ(r, vector<int>{5, 6, 7, 1, 2, 3, 4});
    vector<int> r2{1, 2};
    rotate_right(r2, 5);
    CHECK_EQ(r2, vector<int>{2, 1});

    CHECK_EQ(flatten({{1, 2}, {}, {3}}), vector<int>{1, 2, 3});
    CHECK_EQ(transpose({{1, 2, 3}, {4, 5, 6}}), vector<vector<int>>{{1, 4}, {2, 5}, {3, 6}});
    CHECK_EQ(spiral({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}), vector<int>{1, 2, 3, 6, 9, 8, 7, 4, 5});
    CHECK_EQ(spiral({{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}}),
             vector<int>{1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7});

    int re = count_reallocs(1000);
    CHECK(re >= 8 && re <= 20);
    cout << "reallocs for 1000 push_back: " << re << "\n";

    vector<int> d{0, 0, 1, 1, 1, 2, 2, 3, 3, 4};
    int k = remove_dups_sorted(d);
    CHECK_EQ(k, 5);
    CHECK_EQ(vector<int>(d.begin(), d.begin() + max(k, 0)), vector<int>{0, 1, 2, 3, 4});

    CHECK_EQ(subsets({1, 2, 3}),
             vector<vector<int>>{{}, {1}, {2}, {1, 2}, {3}, {1, 3}, {2, 3}, {1, 2, 3}});

    return tst::summary();
}
