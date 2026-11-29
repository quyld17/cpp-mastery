// =====================================================================================
// Phase 2 - Bài 04: stack / queue / deque / priority_queue
// Chạy: ./run.sh phase2-stl/04_stack_queue_heap.cpp
// -------------------------------------------------------------------------------------
//   stack<int> st;  st.push(x); st.top(); st.pop();      // pop() trả về void! lấy top() trước.
//   queue<int> q;   q.push(x);  q.front(); q.pop();
//   deque<int> dq;  push_front/push_back/pop_front/pop_back/front/back, có [] O(1)
//
//   priority_queue<int> pq;                               // MAX-heap (ngược Java PriorityQueue là min-heap!)
//   priority_queue<int, vector<int>, greater<int>> minpq; // MIN-heap
//   Comparator tuỳ chỉnh (lambda):
//     auto cmp = [](const T& a, const T& b) { return a.x > b.x; };   // "a ưu tiên THẤP hơn b" nếu true
//     priority_queue<T, vector<T>, decltype(cmp)> pq(cmp);
//   Mẹo: dùng pair/tuple: priority_queue<pair<int,int>> sắp theo first rồi second.
//   Mẹo: push số âm để biến max-heap thành min-heap.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1 (LC 20): Valid Parentheses.
bool is_valid(const string& s) {
    // TODO
    return false;
}

// TODO 2 (LC 739): Daily Temperatures — monotonic stack.
vector<int> daily_temperatures(const vector<int>& t) {
    // TODO
    return {};
}

// TODO 3 (LC 347): Top K Frequent — min-heap kích thước k với pair<int,int>(freq, value).
//         Trả về kết quả sắp theo tần suất GIẢM dần (test đảm bảo không có tie).
vector<int> top_k_frequent(const vector<int>& nums, int k) {
    // TODO
    return {};
}

// TODO 4 (LC 973): K Closest Points — dùng priority_queue với LAMBDA comparator (không dùng pair).
//         Trả về theo khoảng cách tăng dần.
vector<vector<int>> k_closest(const vector<vector<int>>& points, int k) {
    // TODO
    return {};
}

// TODO 5: Merge k mảng đã sort bằng min-heap chứa tuple<int, int, int> (value, which array, index).
vector<int> merge_k_sorted(const vector<vector<int>>& arrs) {
    // TODO
    return {};
}

// TODO 6 (LC 239): Sliding Window Maximum — deque lưu index, giảm dần theo giá trị.
vector<int> max_sliding_window(const vector<int>& nums, int k) {
    // TODO
    return {};
}

// TODO 7 (LC 703): Kth Largest Element in a Stream.
class KthLargest {
public:
    KthLargest(int k, const vector<int>& nums) {
        // TODO
    }
    int add(int val) {
        // TODO
        return 0;
    }

private:
    // TODO: thêm member
};

// TODO 8 (LC 150): Evaluate Reverse Polish Notation. Chia lấy phần nguyên về 0 (như C++ /).
int eval_rpn(const vector<string>& tokens) {
    // TODO
    return 0;
}

// TODO 9 (LC 621): Task Scheduler — dùng priority_queue + queue cooldown (hoặc công thức).
int least_interval(const vector<char>& tasks, int n) {
    // TODO
    return 0;
}

int main() {
    CHECK(is_valid("()[]{}"));
    CHECK(is_valid("{[()]}"));
    CHECK(!is_valid("(]"));
    CHECK(!is_valid("(("));
    CHECK(!is_valid("]"));

    CHECK_EQ(daily_temperatures({73, 74, 75, 71, 69, 72, 76, 73}), vector<int>{1, 1, 4, 2, 1, 1, 0, 0});

    CHECK_EQ(top_k_frequent({1, 1, 1, 2, 2, 3}, 2), vector<int>{1, 2});
    CHECK_EQ(top_k_frequent({4, 4, 4, 4, 5, 5, 5, 6, 6, 7}, 3), vector<int>{4, 5, 6});

    CHECK_EQ(k_closest({{3, 3}, {5, -1}, {-2, 4}}, 2), vector<vector<int>>{{3, 3}, {-2, 4}});

    CHECK_EQ(merge_k_sorted({{1, 4, 5}, {1, 3, 4}, {2, 6}, {}}), vector<int>{1, 1, 2, 3, 4, 4, 5, 6});

    CHECK_EQ(max_sliding_window({1, 3, -1, -3, 5, 3, 6, 7}, 3), vector<int>{3, 3, 5, 5, 6, 7});

    KthLargest kl(3, {4, 5, 8, 2});
    CHECK_EQ(kl.add(3), 4);
    CHECK_EQ(kl.add(5), 5);
    CHECK_EQ(kl.add(10), 5);
    CHECK_EQ(kl.add(9), 8);
    CHECK_EQ(kl.add(4), 8);

    CHECK_EQ(eval_rpn({"2", "1", "+", "3", "*"}), 9);
    CHECK_EQ(eval_rpn({"4", "13", "5", "/", "+"}), 6);
    CHECK_EQ(eval_rpn({"10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"}), 22);

    CHECK_EQ(least_interval({'A', 'A', 'A', 'B', 'B', 'B'}, 2), 8);
    CHECK_EQ(least_interval({'A', 'C', 'A', 'B', 'D', 'B'}, 1), 6);

    return tst::summary();
}
