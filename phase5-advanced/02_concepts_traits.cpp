// =====================================================================================
// Phase 5 - Bài 02: Type traits & Concepts (C++20)
// Chạy: ./run.sh phase5-advanced/02_concepts_traits.cpp
// -------------------------------------------------------------------------------------
//  Type traits (<type_traits>): is_integral_v, is_same_v, remove_reference_t, decay_t, enable_if_t...
//  Concepts: ràng buộc template bằng tên có nghĩa -> lỗi compile dễ đọc, overload theo ràng buộc.
//     template <class T> concept Number = is_arithmetic_v<T>;
//     template <Number T> T twice(T x);                  // hoặc: auto twice(Number auto x)
//     template <class T> concept HasSize = requires(const T& t) { { t.size() } -> convertible_to<size_t>; };
//  Trước C++20 người ta dùng SFINAE / enable_if — nên đọc hiểu được vì code cũ (và nhiều codebase quant) còn dùng.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1: Tự cài đặt một số type trait (KHÔNG dùng bản của std ở bên trong).
template <class A, class B>
struct my_is_same { static constexpr bool value = false; };
// TODO: partial specialization cho my_is_same<T, T>

template <class T>
struct my_remove_ref { using type = T; };
// TODO: specialization cho T& và T&&

template <class T>
struct my_is_pointer { static constexpr bool value = false; };
// TODO: specialization cho T*

// TODO 2: Định nghĩa các concept:
//   Number      : kiểu số học (is_arithmetic_v)
//   Container   : có begin(), end(), size()
//   Hashable    : std::hash<T>{}(t) hợp lệ và convertible_to<size_t>
//   PriceLike   : có member .price (long long) và .qty (int)    (requires-expression với member)
template <class T>
concept Number = true;  // TODO
template <class T>
concept Container = true;  // TODO
template <class T>
concept Hashable = true;  // TODO
template <class T>
concept PriceLike = true;  // TODO

// TODO 3: average(c) chỉ nhận Container chứa Number. Trả về double.
template <Container C>
double average(const C& c) {
    // TODO
    return 0;
}

// TODO 4: Overload theo concept: describe(x) -> "number" / "container" / "other".
//         Gợi ý: 3 overload; overload "other" là template không ràng buộc.
//         Câu hỏi: tại sao string chọn overload container chứ không phải other?
template <class T>
string describe(const T&) { return "other"; }
// TODO: thêm 2 overload ràng buộc

// TODO 5: VWAP chỉ chấp nhận range các PriceLike.  vwap = Σ(price*qty) / Σqty
template <class R>  // TODO: ràng buộc R chứa phần tử PriceLike
double vwap(const R& fills) {
    // TODO
    return 0;
}

// TODO 6 (đọc hiểu code cũ): viết lại hàm dưới dùng concept thay cho enable_if.
template <class T, typename enable_if<is_integral_v<T>, int>::type = 0>
T gcd_old(T a, T b) {
    while (b) { T t = a % b; a = b; b = t; }
    return a;
}
// TODO: template <integral T> T gcd_new(T a, T b) { ... }

struct Fill { long long price; int qty; };
struct NotFill { double p; };

int main() {
    // Các kiểm tra dưới đây dùng CHECK lúc runtime để file compile được ngay từ đầu.
    // Khi làm xong, hãy đổi chúng thành static_assert(...) — kiểm tra lúc compile mới là "chuẩn".
    CHECK(my_is_same<int, int>::value);
    CHECK(!my_is_same<int, long>::value);
    CHECK(is_same_v<my_remove_ref<int&>::type, int>);
    CHECK(is_same_v<my_remove_ref<int&&>::type, int>);
    CHECK(my_is_pointer<int*>::value);
    CHECK(!my_is_pointer<int>::value);

    CHECK(Number<int> && Number<double>);
    CHECK(!Number<string>);
    CHECK(Container<vector<int>> && Container<string>);
    CHECK(!Container<int>);
    CHECK(Hashable<string> && Hashable<int>);
    CHECK(!Hashable<vector<int>>);
    CHECK(PriceLike<Fill>);
    CHECK(!PriceLike<NotFill>);

    CHECK_NEAR(average(vector<int>{1, 2, 3, 4}), 2.5, 1e-12);
    CHECK_NEAR(average(list<double>{1.0, 2.0}), 1.5, 1e-12);

    CHECK_EQ(describe(3), string("number"));
    CHECK_EQ(describe(vector<int>{}), string("container"));
    CHECK_EQ(describe(string("x")), string("container"));
    CHECK_EQ(describe(Fill{}), string("other"));

    CHECK_NEAR(vwap(vector<Fill>{{100, 10}, {110, 30}}), 107.5, 1e-9);
    // vwap(vector<NotFill>{});   // phải KHÔNG compile, với thông báo lỗi rõ ràng

    CHECK_EQ(gcd_old(12, 18), 6);
    // CHECK_EQ(gcd_new(12, 18), 6);   // TODO: bỏ comment

    return tst::summary();
}
