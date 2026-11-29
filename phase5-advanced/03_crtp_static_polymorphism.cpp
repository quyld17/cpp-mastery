// =====================================================================================
// Phase 5 - Bài 03: CRTP — static polymorphism (rất phổ biến trong code low-latency)
// Chạy: ./run.sh -O phase5-advanced/03_crtp_static_polymorphism.cpp   (-O để benchmark có nghĩa)
// -------------------------------------------------------------------------------------
// CRTP = Curiously Recurring Template Pattern:
//     template <class Derived> struct Base { void run() { static_cast<Derived*>(this)->impl(); } };
//     struct Impl : Base<Impl> { void impl(); };
// -> "polymorphism" giải quyết lúc COMPILE: không vtable, inline được, không indirect call.
// Trade-off: không có container dị thể (vector<Base*>) — mỗi Derived là một Base<...> khác kiểu.
// Ở các HFT, strategy/handler hay được viết theo kiểu này (hoặc dùng template thuần).
// =====================================================================================
#include <bits/stdc++.h>
#include "bench.h"
#include "test.h"
using namespace std;

// ---------- Phần 1: Strategy dùng virtual ----------
struct VStrategy {
    virtual ~VStrategy() = default;
    virtual long long on_tick(long long price) = 0;
};
struct VMomentum : VStrategy {
    long long last = 0, pnl = 0;
    long long on_tick(long long price) override {
        if (price > last) pnl += price - last;
        last = price;
        return pnl;
    }
};

// ---------- TODO 1: cùng strategy nhưng bằng CRTP ----------
template <class Derived>
struct StrategyBase {
    long long tick(long long price) {
        // TODO: gọi Derived::on_tick_impl qua static_cast
        return 0;
    }
    // TODO 2: thêm hàm run_all(const vector<long long>& prices) gọi tick cho từng giá, trả về kết quả cuối.
};
struct CMomentum : StrategyBase<CMomentum> {
    long long last = 0, pnl = 0;
    long long on_tick_impl(long long price) {
        // TODO: giống VMomentum
        return 0;
    }
};

// ---------- TODO 3: CRTP mixin — tự sinh các toán tử so sánh từ operator< ----------
//   Derived chỉ cần định nghĩa `bool less(const Derived&) const`; mixin cung cấp <, >, <=, >=, ==, !=.
//   (C++20 có <=>, nhưng pattern này vẫn phổ biến trong code cũ — và là câu hỏi phỏng vấn.)
template <class D>
struct Comparable {
    // TODO: friend bool operator<(const D& a, const D& b) { return a.less(b); } ... và các toán tử khác
};
struct Version : Comparable<Version> {
    int major, minor;
    Version(int a, int b) : major(a), minor(b) {}
    bool less(const Version& o) const { return tie(major, minor) < tie(o.major, o.minor); }
};

// ---------- TODO 4: CRTP instance counter ----------
//   Mỗi class kế thừa InstanceCounter<X> có bộ đếm RIÊNG (vì mỗi X tạo ra một Base khác nhau).
template <class D>
struct InstanceCounter {
    static inline int alive = 0;
    // TODO: ctor, copy ctor tăng; dtor giảm
};
struct Foo : InstanceCounter<Foo> {};
struct Bar : InstanceCounter<Bar> {};

int main() {
    vector<long long> prices(5'000'000);
    mt19937_64 rng(1);
    for (auto& p : prices) p = 10000 + (long long)(rng() % 200);

    VMomentum vm;
    VStrategy* vs = &vm;
    long long vres = 0;
    for (auto p : prices) vres = vs->on_tick(p);

    CMomentum cm;
    long long cres = 0;
    for (auto p : prices) cres = cm.tick(p);
    CHECK_EQ(cres, vres);

    // Benchmark (chạy với -O). Lưu ý: compiler có thể devirtualize nếu thấy kiểu cụ thể;
    // để công bằng ta gọi qua pointer lấy từ vector<unique_ptr<VStrategy>>.
    vector<unique_ptr<VStrategy>> strategies;
    strategies.push_back(make_unique<VMomentum>());
    bench::print("virtual", bench::time_ms([&] {
        for (auto p : prices) bench::do_not_optimize(strategies[0]->on_tick(p));
    }));
    CMomentum cm2;
    bench::print("CRTP", bench::time_ms([&] {
        for (auto p : prices) bench::do_not_optimize(cm2.tick(p));
    }));
    // TODO: ghi nhận xét vào đây — chênh lệch bao nhiêu? Vì sao không nhiều như bạn nghĩ (branch predictor đoán đúng indirect call)?

    // Comparable
    // TODO: bỏ comment khi xong TODO 3
    // CHECK(Version(1, 2) < Version(1, 3));
    // CHECK(Version(2, 0) > Version(1, 9));
    // CHECK(Version(1, 1) == Version(1, 1));
    // CHECK(Version(1, 1) <= Version(1, 1));
    // CHECK(Version(1, 0) != Version(0, 1));

    {
        Foo a, b;
        Bar c;
        Foo d = a;
        CHECK_EQ(InstanceCounter<Foo>::alive, 3);
        CHECK_EQ(InstanceCounter<Bar>::alive, 1);
    }
    CHECK_EQ(InstanceCounter<Foo>::alive, 0);

    return tst::summary();
}
