// =====================================================================================
// Phase 4 - Bài 04: Templates cơ bản (≈ Generics của Java, nhưng mạnh hơn nhiều)
// Chạy: ./run.sh phase4-modern/04_templates.cpp
// -------------------------------------------------------------------------------------
// Khác Java generics:
//  - Java: type erasure, chỉ dùng với object. C++: sinh code RIÊNG cho từng kiểu (monomorphization)
//    -> không boxing, inline được, nhanh như viết tay. Đổi lại: code bloat, lỗi compile dài.
//  - Template có thể nhận GIÁ TRỊ (non-type param): template<int N>, template<size_t Cap>.
//  - Specialization: viết bản riêng cho một kiểu cụ thể.
//  - Template phải nằm trong HEADER (compiler cần thấy định nghĩa khi instantiate).
//  - if constexpr: rẽ nhánh lúc compile.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1: Function template my_max(a, b) trả về const T&.
//         QUIZ: my_max(1, 2.5) có compile không? Vì sao? Sửa thế nào? (2 cách: explicit <double>, hoặc 2 type param)
//         QUIZ 2: `const int& m = my_max(3, 7); cout << m;` -> dangling reference! Vì sao?
//                 (std::max cũng có bẫy y hệt. Chạy thử với ASan: "stack-use-after-scope".)
template <class T>
const T& my_max(const T& a, const T& b) {
    // TODO
    return a;
}

// TODO 2: Class template Stack<T> dựa trên vector. push, pop, top, empty, size.
template <class T>
class Stack {
public:
    void push(const T& x) { /* TODO */ }
    void push(T&& x) { /* TODO: std::move */ }
    void pop() { /* TODO */ }
    T& top() { tst::todo("Stack::top"); }  // TODO: thay bằng implementation
    bool empty() const { return data_.empty(); }
    size_t size() const { return data_.size(); }

private:
    vector<T> data_;
};

// TODO 3: Non-type template parameter: ring buffer dung lượng cố định N trên stack (std::array).
//         push ghi đè phần tử cũ nhất khi đầy. Đây là cấu trúc rất hay dùng trong trading (lưu N tick gần nhất).
template <class T, size_t N>
class RingBuffer {
public:
    void push(const T& x) { /* TODO */ }
    size_t size() const { return count_; }
    // i = 0 là phần tử CŨ NHẤT còn lại
    const T& operator[](size_t i) const { /* TODO */ return buf_[0]; }
    static constexpr size_t capacity() { return N; }

private:
    array<T, N> buf_{};
    size_t head_ = 0, count_ = 0;
};

// TODO 4: Template specialization: TypeName<T>::get() trả về "int", "double", "string", còn lại "unknown".
template <class T>
struct TypeName {
    static string get() { return "unknown"; }
};
// TODO: viết các specialization: template <> struct TypeName<int> { ... };

// TODO 5: if constexpr — to_str_any(x): số -> to_string, string -> chính nó, container -> "[a,b,c]" (đệ quy).
//         Gợi ý: is_arithmetic_v<T>, is_same_v<T, string>, requires { x.begin(); }
template <class T>
string to_str_any(const T& x) {
    // TODO
    return "";
}

// TODO 6: Template với nhiều kiểu & auto return: dot product của 2 container bất kỳ (vector<int>, array<double,N>...)
template <class A, class B>
auto dot(const A& a, const B& b) {
    // TODO: kiểu trả về = decltype(a[0] * b[0])
    return 0;
}

// TODO 7: Template template? Không — đơn giản hơn: viết `Matrix<T, R, C>` với operator* trả về Matrix<T, R, K>.
//         Kích thước kiểm tra lúc COMPILE: nhân sai kích thước sẽ không compile.
template <class T, size_t R, size_t C>
struct Matrix {
    array<array<T, C>, R> a{};
    T& operator()(size_t i, size_t j) { return a[i][j]; }
    const T& operator()(size_t i, size_t j) const { return a[i][j]; }
};
template <class T, size_t R, size_t C, size_t K>
Matrix<T, R, K> operator*(const Matrix<T, R, C>& x, const Matrix<T, C, K>& y) {
    Matrix<T, R, K> z;
    // TODO
    return z;
}

int main() {
    CHECK_EQ(my_max(3, 7), 7);
    CHECK_EQ(my_max(string("abc"), string("abd")), string("abd"));

    Stack<string> st;
    st.push("a");
    string b = "b";
    st.push(b);
    CHECK_EQ(st.size(), size_t(2));
    CHECK_EQ(st.top(), string("b"));
    st.pop();
    CHECK_EQ(st.top(), string("a"));

    RingBuffer<int, 3> rb;
    for (int i = 1; i <= 5; ++i) rb.push(i);  // giữ 3,4,5
    CHECK_EQ(rb.size(), size_t(3));
    CHECK_EQ(rb[0], 3);
    CHECK_EQ(rb[2], 5);
    static_assert(RingBuffer<int, 3>::capacity() == 3);

    CHECK_EQ(TypeName<int>::get(), string("int"));
    CHECK_EQ(TypeName<double>::get(), string("double"));
    CHECK_EQ(TypeName<string>::get(), string("string"));
    CHECK_EQ(TypeName<char>::get(), string("unknown"));

    CHECK_EQ(to_str_any(42), string("42"));
    CHECK_EQ(to_str_any(string("hi")), string("hi"));
    CHECK_EQ(to_str_any(vector<int>{1, 2, 3}), string("[1,2,3]"));
    CHECK_EQ(to_str_any(vector<vector<int>>{{1}, {2, 3}}), string("[[1],[2,3]]"));

    CHECK_EQ(dot(vector<int>{1, 2, 3}, vector<int>{4, 5, 6}), 32);
    CHECK_NEAR(dot(array<double, 2>{0.5, 1.5}, array<double, 2>{2, 2}), 4.0, 1e-12);

    Matrix<int, 2, 3> m1;
    Matrix<int, 3, 2> m2;
    int k = 1;
    for (size_t i = 0; i < 2; ++i)
        for (size_t j = 0; j < 3; ++j) m1(i, j) = k, m2(j, i) = k, ++k;
    auto m3 = m1 * m2;  // 2x2
    CHECK_EQ(m3(0, 0), 14);
    CHECK_EQ(m3(1, 1), 77);
    // auto bad = m1 * m1;  // phải KHÔNG compile — thử bỏ comment

    return tst::summary();
}
