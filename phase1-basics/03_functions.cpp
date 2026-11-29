// =====================================================================================
// Phase 1 - Bài 03: Hàm — overload, default args, function pointer, static, multi-return
// Chạy: ./run.sh phase1-basics/03_functions.cpp
// -------------------------------------------------------------------------------------
// Đọc trước: learncpp.com chương 2, 7 (scope, static, namespace), 11 (function overloading)
//
//  - Hàm tự do (free function) không cần nằm trong class như Java.
//  - Hàm phải được KHAI BÁO trước khi dùng (forward declaration / header).
//  - Header (.h) chứa khai báo, source (.cpp) chứa định nghĩa. One Definition Rule (ODR).
//  - Trả về nhiều giá trị: pair / tuple / struct + structured bindings: auto [a, b] = f();
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
#include "charconv"
using namespace std;

// TODO 1: 3 overload của describe:
//   describe(5)              -> "int:5"
//   describe(2.5)            -> "double:2.5"     (gợi ý: ostringstream, không dùng to_string)
//   describe(string("hi"))   -> "string:hi"
// QUIZ: describe("hi") gọi overload nào? Nếu thêm overload describe(bool) thì sao? (thử và ghi lại)
string describe(int x) { 
    ostringstream oss;
    oss << "int:" << x;
    return oss.str(); 
}
string describe(double x) {
    ostringstream oss;
    oss << "double:" << x;
    return oss.str(); 
}
string describe(const string& s) {
    ostringstream oss;
    oss << "string:" << s;
    return oss.str(); 
}

// TODO 2: Default arguments. repeat("ab") == "abab"; repeat("ab", 3, "-") == "ab-ab-ab"
string repeat(const string& s, int times = 2, const string& sep = "") {
    // TODO
    ostringstream oss;
    for (int i = 0; i < times; i++) {
        oss << s;
        if (i != times -1) {
            oss << sep;
        }
    }
    return oss.str();
}

// TODO 3: Function pointer. Áp dụng f lên x đúng n lần: apply_n(f, x, 3) == f(f(f(x)))
int apply_n(int (*f)(int), int x, int n) {
    // TODO
    for (int i = 0; i < n; i++) {
        x = f(x);
    }
    return x;
}
int dbl(int x) { return 2 * x; }
int inc(int x) { return x + 1; }

// TODO 4: Biến static local: mỗi lần gọi trả về 1, 2, 3, ...
int next_id() {
    // TODO
    static int id = 1;
    return id++;
}

// TODO 5: Trả về {min, max} của vector khác rỗng. Test sẽ dùng structured bindings.
pair<int, int> min_max(const vector<int>& v) {
    // TODO
    pair<int, int> result = {INT_MAX, INT_MIN};
    for (const int& num : v) {
        result.first = min(result.first, num);
        result.second = max(result.second, num);
    }
    return result;
}

// TODO 6: Trả về tuple {thương, dư, a có chia hết cho b không}
tuple<int, int, bool> div_info(int a, int b) {
    // TODO
    tuple<int, int, bool> result;
    get<0>(result) = a / b;
    get<1>(result) = a % b;
    get<2>(result) = a % b == 0;
    return result;
}

// TODO 7: Out-parameter. Parse s thành int, ghi vào out, trả về true nếu TOÀN BỘ s là số hợp lệ.
//         "42" -> true, "-7" -> true, "12a" -> false, "" -> false, "99999999999" -> false (tràn int).
//         Gợi ý: std::from_chars (nhanh, không exception) — tra cppreference. Hoặc stoi + kiểm tra pos + try/catch.
bool try_parse(const string& s, int& out) {
    // TODO
    auto result = from_chars(
        s.data(),
        s.data() + s.size(),
        out
    );

    if (result.ec != errc{} || result.ptr != s.data() + s.size()) {
        return false;
    }
    return true;
}

// TODO 8: Namespace. Hoàn thiện 2 hàm trong namespace geo.
namespace geo {
double dist(double x1, double y1, double x2, double y2) {
    // TODO: dùng std::hypot hoặc sqrt
    return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}
long long manhattan(int x1, int y1, int x2, int y2) {
    // TODO: cẩn thận overflow khi x1 - x2 với giá trị cực trị
    return abs((long long) x1 - x2) + abs((long long) y1 - y2);
}
}  // namespace geo

// TODO 9: Đệ quy + memo. memo được truyền bằng reference. fib(0)=0, fib(1)=1.
long long fib(int n, vector<long long>& memo) {
    // TODO
    // if (n == 0 || n == 1) return n;
    memo[0] = 0;
    memo[1] = 1;
    for (int i = 2; i <= n; i++) {
        memo[i] = memo[i - 1] + memo[i - 2];
    }
    return memo[n];
}

int main() {
    CHECK_EQ(describe(5), string("int:5"));
    CHECK_EQ(describe(2.5), string("double:2.5"));
    CHECK_EQ(describe(string("hi")), string("string:hi"));

    CHECK_EQ(repeat("ab"), string("abab"));
    CHECK_EQ(repeat("ab", 3, "-"), string("ab-ab-ab"));
    CHECK_EQ(repeat("x", 0), string(""));

    CHECK_EQ(apply_n(dbl, 1, 10), 1024);
    CHECK_EQ(apply_n(inc, 5, 0), 5);

    int a = next_id(), b = next_id(), c = next_id();
    CHECK(a == 1 && b == 2 && c == 3);

    auto [mn, mx] = min_max({3, -1, 8, 2});
    CHECK_EQ(mn, -1);
    CHECK_EQ(mx, 8);

    auto [q, r, divisible] = div_info(17, 5);
    CHECK(q == 3 && r == 2 && !divisible);

    int out = 0;
    CHECK(try_parse("42", out) && out == 42);
    CHECK(try_parse("-7", out) && out == -7);
    CHECK(!try_parse("12a", out));
    CHECK(!try_parse("", out));
    CHECK(!try_parse("99999999999", out));

    CHECK_NEAR(geo::dist(0, 0, 3, 4), 5.0, 1e-9);
    CHECK_EQ(geo::manhattan(INT_MIN, 0, INT_MAX, 0), 4294967295LL);

    vector<long long> memo(91, -1);
    CHECK_EQ(fib(90, memo), 2880067194370816120LL);

    return tst::summary();
}
