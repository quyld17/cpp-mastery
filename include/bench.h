// Helper đo thời gian cho các bài benchmark (phase 6, 7). Luôn chạy với ./run.sh -O
#pragma once
#include <chrono>
#include <cstdio>

namespace bench {
// Ngăn compiler xoá code "vô dụng" khi tối ưu hoá.
template <class T>
inline void do_not_optimize(T const& value) {
    asm volatile("" : : "r"(&value) : "memory");
}
inline void clobber() { asm volatile("" : : : "memory"); }

// Trả về thời gian (ms) trung bình của f() qua `reps` lần chạy.
template <class F>
double time_ms(F&& f, int reps = 5) {
    using clk = std::chrono::steady_clock;
    f();  // warm-up
    auto t0 = clk::now();
    for (int i = 0; i < reps; ++i) f();
    auto t1 = clk::now();
    return std::chrono::duration<double, std::milli>(t1 - t0).count() / reps;
}

inline void print(const char* name, double ms) { std::printf("  %-40s %10.3f ms\n", name, ms); }
}  // namespace bench
