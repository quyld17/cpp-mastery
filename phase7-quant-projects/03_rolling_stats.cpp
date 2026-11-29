// =====================================================================================
// Phase 7 - Project 03: Streaming statistics — signal building blocks
// Chạy: ./run.sh phase7-quant-projects/03_rolling_stats.cpp
// -------------------------------------------------------------------------------------
// Mọi chiến lược trading đều cần các phép thống kê "online" O(1) mỗi tick, không cấp phát:
//  - RollingWindow<N>: mean / variance trên N giá trị gần nhất (ring buffer cố định, std::array).
//    Cảnh báo: công thức sum & sumsq bị "catastrophic cancellation" khi giá lớn & variance nhỏ
//    -> thử với giá ~1e9 để thấy; dùng cách cập nhật kiểu Welford cho cửa sổ trượt.
//  - EMA (exponential moving average).
//  - Welford: mean/variance cho toàn bộ stream, ổn định số học.
//  - RollingMax<N>: max trên cửa sổ trượt O(1) amortized (monotonic deque cài trên mảng cố định).
//  - RollingVWAP<N>: VWAP N trade gần nhất.
// Mục tiêu C++: template theo N, không cấp phát heap (static_assert / chỉ dùng std::array), noexcept, constexpr nếu được.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

template <size_t N>
class RollingWindow {
public:
    void push(double x) noexcept { /* TODO */ }
    size_t size() const noexcept { /* TODO */ return 0; }
    double mean() const noexcept { /* TODO */ return 0; }
    double variance() const noexcept { /* TODO: population variance */ return 0; }

private:
    array<double, N> buf_{};
    // TODO
};

class EMA {
public:
    explicit EMA(double alpha) : alpha_(alpha) {}
    // Giá trị đầu tiên khởi tạo EMA = x; sau đó ema = alpha * x + (1 - alpha) * ema
    double update(double x) noexcept { /* TODO */ return 0; }
    double value() const noexcept { return v_; }

private:
    double alpha_, v_ = 0;
    bool init_ = false;
};

class Welford {
public:
    void push(double x) noexcept { /* TODO */ }
    size_t count() const noexcept { return n_; }
    double mean() const noexcept { return mean_; }
    double variance() const noexcept { /* TODO: population */ return 0; }
    double sample_variance() const noexcept { /* TODO */ return 0; }

private:
    size_t n_ = 0;
    double mean_ = 0, m2_ = 0;
};

template <class T, size_t N>
class RollingMax {
public:
    void push(T x) noexcept { /* TODO: monotonic deque trên ring buffer; lưu (index, value) */ }
    T max() const noexcept { /* TODO */ return T{}; }

private:
    // TODO
};

template <size_t N>
class RollingVWAP {
public:
    void on_trade(int64_t price, int64_t qty) noexcept { /* TODO */ }
    double vwap() const noexcept { /* TODO */ return 0; }

private:
    // TODO
};

int main() {
    RollingWindow<3> rw;
    rw.push(1), rw.push(2), rw.push(3);
    CHECK_NEAR(rw.mean(), 2.0, 1e-12);
    rw.push(4);
    CHECK_EQ(rw.size(), size_t(3));
    CHECK_NEAR(rw.mean(), 3.0, 1e-12);
    CHECK_NEAR(rw.variance(), 2.0 / 3.0, 1e-12);

    // Ổn định số học: giá lớn, dao động nhỏ
    RollingWindow<4> big;
    for (double x : {1e9 + 4, 1e9 + 7, 1e9 + 13, 1e9 + 16, 1e9 + 4, 1e9 + 7, 1e9 + 13, 1e9 + 16})
        big.push(x);
    CHECK_NEAR(big.variance(), 22.5, 1e-6);  // var của {4,7,13,16}

    EMA ema(0.5);
    CHECK_NEAR(ema.update(10), 10.0, 1e-12);
    CHECK_NEAR(ema.update(20), 15.0, 1e-12);
    CHECK_NEAR(ema.update(30), 22.5, 1e-12);

    Welford w;
    for (double x : {2, 4, 4, 4, 5, 5, 7, 9}) w.push(x);
    CHECK_NEAR(w.mean(), 5.0, 1e-12);
    CHECK_NEAR(w.variance(), 4.0, 1e-12);
    CHECK_NEAR(w.sample_variance(), 32.0 / 7.0, 1e-12);

    RollingMax<int, 3> rm;
    vector<int> got;
    for (int x : {1, 3, -1, -3, 5, 3, 6, 7}) rm.push(x), got.push_back(rm.max());
    CHECK_EQ(got, vector<int>{1, 3, 3, 3, 5, 5, 6, 7});

    RollingVWAP<2> vw;
    vw.on_trade(100, 10);
    CHECK_NEAR(vw.vwap(), 100.0, 1e-12);
    vw.on_trade(110, 30);
    CHECK_NEAR(vw.vwap(), 107.5, 1e-12);
    vw.on_trade(120, 10);
    CHECK_NEAR(vw.vwap(), 112.5, 1e-12);

    static_assert(sizeof(RollingWindow<1000>) < 1000 * sizeof(double) + 128, "không cấp phát thêm ngoài array");

    return tst::summary();
}
