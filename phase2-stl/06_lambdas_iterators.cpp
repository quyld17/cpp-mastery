// =====================================================================================
// Phase 2 - Bài 06: Lambda, std::function, iterator, structured bindings
// Chạy: ./run.sh phase2-stl/06_lambdas_iterators.cpp
// -------------------------------------------------------------------------------------
// Lambda: [capture](params) -> ret { body }
//   [=]  capture mọi thứ by value         [&]  capture mọi thứ by reference
//   [x, &y]  x by value, y by reference   [this]  capture con trỏ this
//   [v = std::move(v)]  init capture (C++14)
//   mutable: cho phép sửa bản copy đã capture
//   Generic lambda: [](auto x) { ... }
// Lambda đệ quy (DFS trên LeetCode):
//   function<void(int)> dfs = [&](int u) { ... dfs(v); };          // dễ, chậm hơn chút (type erasure)
//   auto dfs = [&](auto&& self, int u) -> void { ... self(self, v); }; dfs(dfs, 0);   // nhanh
//   C++23: auto dfs = [&](this auto&& self, int u) -> void { ... self(v); };
// Iterator: begin/end, rbegin/rend, next(it, k), prev(it), distance(a, b), advance(it, k)
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1 (LC 200): Number of Islands — dùng lambda đệ quy (kiểu `auto&& self`), không viết hàm phụ.
int num_islands(vector<vector<char>> grid) {
    // TODO
    return 0;
}

// TODO 2: Trả về một lambda "counter": mỗi lần gọi trả về start, start+1, start+2, ...
//         Gợi ý: capture by value + mutable. Kiểu trả về: function<int()> (hoặc auto).
function<int()> make_counter(int start) {
    // TODO
    return [] { return 0; };
}

// TODO 3: compose(f, g)(x) == f(g(x)). Viết bằng template + generic lambda.
template <class F, class G>
auto compose(F f, G g) {
    // TODO
    return [](auto x) { return x; };
}

// TODO 4: Trả về vector các hàm: adders[i](x) == x + i, i = 0..n-1.
//         BẪY: capture [&i] trong vòng lặp -> dangling. Hãy capture đúng.
vector<function<int(int)>> make_adders(int n) {
    // TODO
    return {};
}

// TODO 5: Dùng structured bindings duyệt map, trả về key có value lớn nhất (key nhỏ nhất nếu hoà).
string argmax_key(const map<string, int>& m) {
    // TODO: for (const auto& [k, v] : m) ...
    return "";
}

// TODO 6: Dùng reverse iterator: trả về chuỗi đảo ngược bằng 1 dòng (constructor string(first, last)).
string reversed(const string& s) {
    // TODO
    return "";
}

// TODO 7: Trả về vị trí (index) của phần tử đầu tiên > x trong v dùng find_if + lambda + distance.
//         -1 nếu không có.
int first_greater_idx(const vector<int>& v, int x) {
    // TODO
    return -1;
}

// TODO 8: Viết hàm generic `count_matching(container, pred)` hoạt động với vector, list, set...
template <class Container, class Pred>
int count_matching(const Container& c, Pred pred) {
    // TODO
    return 0;
}

// TODO 9 (LC 207): Course Schedule với std::function DFS 3 màu (0=trắng,1=xám,2=đen).
bool can_finish(int n, const vector<vector<int>>& prereq) {
    // TODO
    return false;
}

int main() {
    CHECK_EQ(num_islands({{'1', '1', '0', '0', '0'},
                          {'1', '1', '0', '0', '0'},
                          {'0', '0', '1', '0', '0'},
                          {'0', '0', '0', '1', '1'}}),
             3);

    auto c = make_counter(10);
    int a = c(), b = c(), d = c();
    CHECK(a == 10 && b == 11 && d == 12);
    auto c2 = make_counter(0);
    CHECK_EQ(c2(), 0);

    auto f = compose([](int x) { return x * 2; }, [](int x) { return x + 3; });
    CHECK_EQ(f(1), 8);

    auto adders = make_adders(3);
    CHECK_EQ(adders.size(), size_t(3));
    if (adders.size() == 3) CHECK_EQ(adders[2](10), 12);

    CHECK_EQ(argmax_key({{"b", 5}, {"a", 5}, {"c", 1}}), string("a"));
    CHECK_EQ(reversed("hello"), string("olleh"));
    CHECK_EQ(first_greater_idx({1, 5, 2, 8}, 4), 1);
    CHECK_EQ(first_greater_idx({1, 2}, 9), -1);

    CHECK_EQ(count_matching(vector<int>{1, 2, 3, 4}, [](int x) { return x % 2 == 0; }), 2);
    CHECK_EQ(count_matching(list<string>{"a", "bb", "cc"}, [](const string& s) { return s.size() == 2; }), 2);
    CHECK_EQ(count_matching(set<int>{-1, 0, 1}, [](int x) { return x >= 0; }), 2);

    CHECK(can_finish(2, {{1, 0}}));
    CHECK(!can_finish(2, {{1, 0}, {0, 1}}));

    return tst::summary();
}
