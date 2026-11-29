// =====================================================================================
// Phase 2 - Bài 03: map / set / multiset (≈ TreeMap / TreeSet) — Red-black tree, O(log n)
// Chạy: ./run.sh phase2-stl/03_ordered_containers.cpp
// -------------------------------------------------------------------------------------
// Java TreeMap                   -> C++
//   ceilingKey(x)  (>= x)        -> s.lower_bound(x)
//   higherKey(x)   (>  x)        -> s.upper_bound(x)
//   floorKey(x)    (<= x)        -> auto it = s.upper_bound(x); if (it != s.begin()) --it ...
//   lowerKey(x)    (<  x)        -> auto it = s.lower_bound(x); if (it != s.begin()) --it ...
//   firstKey / lastKey           -> *s.begin() / *s.rbegin()   (hoặc *prev(s.end()))
//   pollFirst                    -> s.erase(s.begin())
//
// QUAN TRỌNG: dùng s.lower_bound(x) (member, O(log n)), KHÔNG dùng std::lower_bound(s.begin(), s.end(), x)
//             (O(n) vì iterator của set không random-access).
// multiset: cho phép trùng. ms.erase(x) xoá TẤT CẢ x; ms.erase(ms.find(x)) chỉ xoá 1.
// Không có TreeMap với "order statistics" sẵn — tham khảo __gnu_pbds (chỉ GCC) cho kth element.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1: floor & ceiling trên set. Trả về nullopt nếu không có.
optional<int> floor_of(const set<int>& s, int x) {
    // TODO
    return nullopt;
}
optional<int> ceil_of(const set<int>& s, int x) {
    // TODO
    return nullopt;
}

// TODO 2: Đếm tần suất từ, trả về theo thứ tự alphabet (map tự sort theo key).
vector<pair<string, int>> word_freq(const string& text) {
    // TODO
    return {};
}

// TODO 3 (LC 729): My Calendar I — book(start, end) [start, end) không chồng lấn thì nhận.
//         Dùng map<int,int> start->end, tìm booking ngay sau và ngay trước bằng lower_bound.
class MyCalendar {
public:
    bool book(int start, int end) {
        // TODO
        return false;
    }

private:
    map<int, int> cal_;
};

// TODO 4 (LC 220): Contains Duplicate III — tồn tại i != j, |i-j| <= indexDiff, |a[i]-a[j]| <= valueDiff?
//         Cửa sổ trượt dùng set<long long> + lower_bound.
bool contains_nearby_almost_dup(const vector<int>& nums, int indexDiff, int valueDiff) {
    // TODO
    return false;
}

// TODO 5 (LC 480): Sliding Window Median — dùng multiset và 1 iterator "mid". (Khó — có thể làm
//         bằng 2 multiset lo/hi cũng được.) Trả về median dạng double.
vector<double> median_sliding_window(const vector<int>& nums, int k) {
    // TODO
    return {};
}

// TODO 6 (LC 846): Hand of Straights — chia bài thành các nhóm groupSize lá liên tiếp.
//         map<int,int> đếm, luôn lấy lá nhỏ nhất (begin()).
bool is_n_straight_hand(const vector<int>& hand, int groupSize) {
    // TODO
    return false;
}

// TODO 7: map với comparator tuỳ chỉnh: map sắp xếp key GIẢM dần (greater<int>).
//         Trả về các key theo thứ tự duyệt.
vector<int> keys_desc(const vector<int>& keys) {
    // TODO: map<int, int, greater<int>> m; ...
    return {};
}

int main() {
    set<int> s{1, 4, 9};
    CHECK_EQ(floor_of(s, 5), optional<int>(4));
    CHECK_EQ(floor_of(s, 4), optional<int>(4));
    CHECK_EQ(floor_of(s, 0), optional<int>());
    CHECK_EQ(ceil_of(s, 5), optional<int>(9));
    CHECK_EQ(ceil_of(s, 10), optional<int>());

    CHECK_EQ(word_freq("b a c a b a"),
             vector<pair<string, int>>{{"a", 3}, {"b", 2}, {"c", 1}});

    MyCalendar cal;
    CHECK(cal.book(10, 20));
    CHECK(!cal.book(15, 25));
    CHECK(cal.book(20, 30));
    CHECK(!cal.book(5, 11));
    CHECK(cal.book(5, 10));

    CHECK(contains_nearby_almost_dup({1, 2, 3, 1}, 3, 0));
    CHECK(!contains_nearby_almost_dup({1, 5, 9, 1, 5, 9}, 2, 3));
    CHECK(contains_nearby_almost_dup({INT_MIN, INT_MAX}, 1, INT_MAX) == false);

    CHECK_EQ(median_sliding_window({1, 3, -1, -3, 5, 3, 6, 7}, 3),
             vector<double>{1, -1, -1, 3, 5, 6});
    CHECK_EQ(median_sliding_window({1, 2, 3, 4}, 2), vector<double>{1.5, 2.5, 3.5});
    CHECK_EQ(median_sliding_window({INT_MAX, INT_MAX}, 2), vector<double>{2147483647.0});

    CHECK(is_n_straight_hand({1, 2, 3, 6, 2, 3, 4, 7, 8}, 3));
    CHECK(!is_n_straight_hand({1, 2, 3, 4, 5}, 4));

    CHECK_EQ(keys_desc({3, 1, 2, 3}), vector<int>{3, 2, 1});

    return tst::summary();
}
