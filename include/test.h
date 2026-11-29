// Mini test framework cho các bài tập. Không cần cài gì thêm.
//   CHECK(cond)                 - kiểm tra điều kiện đúng
//   CHECK_EQ(actual, expected)  - so sánh bằng, in ra giá trị nếu sai
//   CHECK_NEAR(a, b, eps)       - so sánh số thực
//   return tst::summary();      - cuối main, in kết quả
#pragma once
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

namespace tst {
inline int g_pass = 0, g_fail = 0;

template <class T>
std::string to_str(const T& v) {
    std::ostringstream os;
    os << std::boolalpha;
    if constexpr (requires { os << v; }) {
        os << v;
    } else if constexpr (requires { v.first; v.second; }) {
        os << '(' << to_str(v.first) << ", " << to_str(v.second) << ')';
    } else if constexpr (requires { v.has_value(); *v; }) {
        if (v.has_value()) os << to_str(*v); else os << "nullopt";
    } else if constexpr (requires { std::begin(v); std::end(v); }) {
        os << '[';
        bool first = true;
        for (const auto& x : v) {
            if (!first) os << ", ";
            first = false;
            os << to_str(x);
        }
        os << ']';
    } else {
        os << "<unprintable>";
    }
    return os.str();
}

inline void report(bool ok, const char* expr, const std::string& detail, const char* file, int line) {
    if (ok) { ++g_pass; return; }
    ++g_fail;
    std::cerr << "\033[31m[FAIL]\033[0m " << file << ":" << line << "  " << expr << detail << "\n";
}

// Dùng trong stub chưa thể "trả về tạm" một giá trị hợp lệ (vd. phải trả về T&).
[[noreturn]] inline void todo(const char* what) {
    std::cerr << "\033[33m[TODO]\033[0m chưa implement: " << what << "\n";
    std::exit(2);
}

inline int summary() {
    if (g_fail == 0)
        std::cout << "\033[32m[ALL PASSED]\033[0m " << g_pass << " checks\n";
    else
        std::cout << "\033[31m[FAILED]\033[0m " << g_fail << " / " << (g_pass + g_fail) << " checks failed\n";
    return g_fail == 0 ? 0 : 1;
}
}  // namespace tst

#define CHECK(...) ::tst::report(static_cast<bool>(__VA_ARGS__), #__VA_ARGS__, "", __FILE__, __LINE__)

// expected được viết dạng variadic để cho phép dấu phẩy: CHECK_EQ(f(), std::vector<int>{1, 2, 3});
#define CHECK_EQ(actual, ...)                                                              \
    do {                                                                                   \
        const auto tst_a_ = (actual);  /* copy: tránh dangling nếu actual trả về reference */ \
        const auto tst_b_ = (__VA_ARGS__);                                                 \
        ::tst::report(tst_a_ == tst_b_, #actual " == " #__VA_ARGS__,                       \
                      "\n    got:      " + ::tst::to_str(tst_a_) +                         \
                          "\n    expected: " + ::tst::to_str(tst_b_),                      \
                      __FILE__, __LINE__);                                                 \
    } while (0)

#define CHECK_NEAR(actual, expected, eps)                                                  \
    do {                                                                                   \
        const double tst_a_ = (actual), tst_b_ = (expected);                               \
        ::tst::report(std::fabs(tst_a_ - tst_b_) <= (eps), #actual " ~= " #expected,       \
                      "\n    got:      " + std::to_string(tst_a_) +                        \
                          "\n    expected: " + std::to_string(tst_b_),                     \
                      __FILE__, __LINE__);                                                 \
    } while (0)
