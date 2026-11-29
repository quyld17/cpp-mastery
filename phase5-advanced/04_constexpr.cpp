// =====================================================================================
// Phase 5 - Bài 04: constexpr / consteval — tính toán lúc compile
// Chạy: ./run.sh phase5-advanced/04_constexpr.cpp
// -------------------------------------------------------------------------------------
//  constexpr  : CÓ THỂ chạy lúc compile (nếu đầu vào là hằng). C++20 cho phép vector/string tạm trong constexpr.
//  consteval  : BẮT BUỘC chạy lúc compile.
//  constinit  : biến static được khởi tạo lúc compile (tránh "static initialization order fiasco").
//  static_assert: kiểm tra lúc compile — bài này phần lớn test bằng static_assert!
// Ứng dụng trong trading: bảng tra (lookup table) tính sẵn, hằng số cấu hình, parse format lúc compile.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1
constexpr long long factorial(int n) {
    // TODO
    return 0;
}

// TODO 2: Bảng Fibonacci 0..90 sinh lúc compile.
constexpr array<long long, 91> make_fib_table() {
    array<long long, 91> t{};
    // TODO
    return t;
}
constexpr auto FIB = make_fib_table();

// TODO 3: Sàng Eratosthenes lúc compile: mảng bool is_prime[0..N).
template <size_t N>
constexpr array<bool, N> sieve() {
    array<bool, N> p{};
    // TODO
    return p;
}
constexpr auto PRIMES = sieve<1000>();

// TODO 4: consteval hash chuỗi (FNV-1a 64-bit) — dùng để switch-case trên string!
//         offset basis = 14695981039346656037ULL, prime = 1099511628211ULL
consteval uint64_t fnv1a(string_view s) {
    // TODO
    return 0;
}
// Bản runtime (giống hệt nhưng constexpr) để hash input lúc chạy
constexpr uint64_t fnv1a_rt(string_view s) {
    // TODO
    return 0;
}
// TODO 5: dùng switch với case fnv1a("BUY"): ... để map lệnh -> mã số. "BUY"->1, "SELL"->2, khác->0
int command_code(string_view cmd) {
    switch (fnv1a_rt(cmd)) {
        // TODO: case fnv1a("BUY"): return 1;
        default: return 0;
    }
}

// TODO 6: Lũy thừa 10 dạng bảng compile-time — dùng để scale giá fixed-point nhanh (không gọi pow()).
constexpr array<long long, 19> make_pow10() {
    array<long long, 19> t{};
    // TODO
    return t;
}
constexpr auto POW10 = make_pow10();

// TODO 7: C++20 constexpr với std::vector bên trong: đếm số ước của n lúc compile.
constexpr int count_divisors(int n) {
    // TODO: vector<int> divs; ... return (int)divs.size();
    return 0;
}

int main() {
    // Bỏ comment từng static_assert khi làm xong — nếu sai, chương trình KHÔNG compile được.
    // static_assert(factorial(10) == 3628800);
    // static_assert(FIB[90] == 2880067194370816120LL);
    // static_assert(PRIMES[997] && !PRIMES[999] && !PRIMES[1] && PRIMES[2]);
    // static_assert(fnv1a("") == 14695981039346656037ULL);
    // static_assert(POW10[18] == 1'000'000'000'000'000'000LL);
    // static_assert(count_divisors(36) == 9);

    CHECK_EQ(factorial(20), 2432902008176640000LL);
    CHECK_EQ(FIB[50], 12586269025LL);
    CHECK_EQ(count(PRIMES.begin(), PRIMES.end(), true), 168L);
    CHECK_EQ(fnv1a_rt("a"), 0xaf63dc4c8601ec8cULL);
    CHECK_EQ(command_code("BUY"), 1);
    CHECK_EQ(command_code("SELL"), 2);
    CHECK_EQ(command_code("HOLD"), 0);
    CHECK_EQ(POW10[9], 1000000000LL);
    CHECK_EQ(count_divisors(12), 6);

    return tst::summary();
}
