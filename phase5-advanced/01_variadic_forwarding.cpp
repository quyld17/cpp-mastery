// =====================================================================================
// Phase 5 - Bài 01: Variadic templates, fold expressions, perfect forwarding
// Chạy: ./run.sh phase5-advanced/01_variadic_forwarding.cpp
// -------------------------------------------------------------------------------------
//   template <class... Args> void f(Args&&... args);   // Args&& ở đây là FORWARDING reference (universal ref)
//   sizeof...(Args)                                    // số tham số
//   (args + ...)          // fold expression (C++17)
//   (f(args), ...)        // gọi f cho từng arg, theo thứ tự (comma fold)
//   std::forward<Args>(args)...    // giữ nguyên lvalue/rvalue-ness khi chuyển tiếp
//
// Reference collapsing: T& & -> T&, T& && -> T&, T&& & -> T&, T&& && -> T&&
// Đọc: Effective Modern C++ Item 24-28.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

struct Tracker {
    static inline int copies = 0, moves = 0;
    static void reset() { copies = moves = 0; }
    int v = 0;
    Tracker(int x = 0) : v(x) {}
    Tracker(const Tracker& o) : v(o.v) { ++copies; }
    Tracker(Tracker&& o) noexcept : v(o.v) { ++moves; }
};

// TODO 1: sum(1, 2, 3.5) == 6.5 — dùng fold expression.
template <class... Ts>
auto sum(Ts... xs) {
    // TODO
    return 0;
}

// TODO 2: count_args(...) trả về số tham số — dùng sizeof...
template <class... Ts>
constexpr size_t count_args(const Ts&...) {
    // TODO
    return 0;
}

// TODO 3: join_all(", ", 1, "a", 2.5) == "1, a, 2.5" — dùng ostringstream + comma fold.
template <class... Ts>
string join_all(const string& sep, const Ts&... xs) {
    // TODO
    return "";
}

// TODO 4: all_equal(a, b, c, ...) — true nếu tất cả bằng nhau. (fold với &&)
template <class T, class... Ts>
bool all_equal(const T& first, const Ts&... rest) {
    // TODO
    return false;
}

// TODO 5: my_make_unique<T>(args...) — perfect forwarding vào constructor của T.
//         Test: truyền rvalue Tracker -> phải được MOVE (0 copy); lvalue -> COPY.
template <class T, class... Args>
unique_ptr<T> my_make_unique(Args&&... args) {
    // TODO: return unique_ptr<T>(new T(std::forward<Args>(args)...));
    return nullptr;
}

// TODO 6: Wrapper đo/ghi log quanh một hàm bất kỳ: call_logged(log, f, args...) gọi f(args...) với
//         perfect forwarding, push tên "call" vào log, và trả về kết quả của f (kể cả khi f trả về reference!).
//         Gợi ý: decltype(auto), std::invoke.
template <class F, class... Args>
decltype(auto) call_logged(vector<string>& log, F&& f, Args&&... args) {
    log.push_back("call");
    // TODO
    return 0;
}

// TODO 7: Tuple iteration: in mọi phần tử của tuple thành chuỗi "(a, b, c)". Dùng std::apply + fold.
template <class... Ts>
string tuple_to_string(const tuple<Ts...>& t) {
    // TODO
    return "";
}

int& pick_first(vector<int>& v) { return v[0]; }

int main() {
    CHECK_NEAR(sum(1, 2, 3.5), 6.5, 1e-12);
    CHECK_EQ(sum(1, 2, 3), 6);

    static_assert(count_args() == 0 || true);  // sửa thành static_assert(count_args(1, "x", 2.0) == 3);
    CHECK_EQ(count_args(1, "x", 2.0), size_t(3));

    CHECK_EQ(join_all(", ", 1, "a", 2.5), string("1, a, 2.5"));
    CHECK_EQ(join_all("-", 7), string("7"));

    CHECK(all_equal(3, 3, 3));
    CHECK(!all_equal(3, 3, 4));
    CHECK(all_equal(string("x")));

    Tracker::reset();
    auto p1 = my_make_unique<Tracker>(Tracker(5));
    CHECK(p1 && p1->v == 5);
    CHECK_EQ(Tracker::copies, 0);
    Tracker named(7);
    Tracker::reset();
    auto p2 = my_make_unique<Tracker>(named);
    CHECK_EQ(Tracker::copies, 1);
    auto p3 = my_make_unique<vector<int>>(3, 9);
    CHECK(p3 && *p3 == vector<int>{9, 9, 9});

    vector<string> log;
    CHECK_EQ(call_logged(log, [](int a, int b) { return a * b; }, 6, 7), 42);
    vector<int> v{1, 2, 3};
    // TODO: bỏ comment 2 dòng dưới khi call_logged đã trả về đúng kiểu (int& cho pick_first)
    // call_logged(log, pick_first, v) = 100;
    // CHECK_EQ(v[0], 100);
    call_logged(log, pick_first, v);
    CHECK_EQ(log.size(), size_t(2));

    CHECK_EQ(tuple_to_string(make_tuple(1, string("hi"), 2.5)), string("(1, hi, 2.5)"));

    return tst::summary();
}
