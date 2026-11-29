// =====================================================================================
// Phase 6 - Bài 03: std::atomic, memory ordering, spinlock, false sharing
// Chạy: ./run.sh -T phase6-perf-concurrency/03_atomics_memory_order.cpp   (đúng đắn)
//       ./run.sh -O phase6-perf-concurrency/03_atomics_memory_order.cpp   (benchmark false sharing)
// -------------------------------------------------------------------------------------
// Đọc: C++ Concurrency in Action chương 5; Herb Sutter "atomic<> Weapons" (talk 2 phần) — XEM KỸ.
//      Jeff Preshing blog: preshing.com (Acquire and Release Semantics, Memory Barriers Are Like Source Control)
//
//  memory_order_relaxed : chỉ đảm bảo tính nguyên tử, không đồng bộ thứ tự. (counter thống kê)
//  memory_order_release (store) + memory_order_acquire (load):
//        mọi ghi TRƯỚC store-release sẽ được nhìn thấy bởi thread đọc SAU load-acquire cùng biến.
//        -> pattern "publish dữ liệu": ghi data, rồi flag.store(true, release); bên kia: while(!flag.load(acquire)); đọc data.
//  memory_order_seq_cst : mặc định, mạnh nhất, đắt nhất (trên x86 store seq_cst = xchg).
//  compare_exchange_weak/strong: CAS, nền tảng của lock-free.
//  False sharing: 2 thread ghi 2 biến KHÁC NHAU nằm cùng cache line -> line bị "ping-pong" giữa các core.
//        Sửa: alignas(std::hardware_destructive_interference_size) hoặc alignas(64/128).
// =====================================================================================
#include <bits/stdc++.h>
#include "bench.h"
#include "test.h"
using namespace std;

// TODO 1: Đếm bằng atomic<long long> với fetch_add(relaxed). Vì sao relaxed là đủ ở đây?
long long atomic_count(int n_threads, int per_thread) {
    atomic<long long> c{0};
    // TODO
    return c.load();
}

// TODO 2: SpinLock dùng atomic<bool> + exchange(acquire) / store(release).
//         Cải tiến: "test-and-test-and-set" — spin bằng load(relaxed) trước khi exchange để giảm traffic cache.
//         Thêm lock()/unlock() để dùng được với lock_guard<SpinLock>.
class SpinLock {
public:
    void lock() { /* TODO */ }
    void unlock() { /* TODO */ }
    bool try_lock() { /* TODO */ return false; }

private:
    atomic<bool> locked_{false};
};

// TODO 3: Publish pattern. Producer ghi payload rồi set ready (release).
//         Consumer spin trên ready (acquire) rồi đọc payload. Viết đúng memory order.
struct Published {
    int payload[4] = {};      // dữ liệu thường (không atomic)
    atomic<bool> ready{false};
};
void producer(Published& p) {
    // TODO: p.payload[i] = i + 1 ...; p.ready.store(true, ???);
}
int consumer(Published& p) {
    // TODO: while (!p.ready.load(???)) {}  return tổng payload
    (void)p;
    return 0;
}

// TODO 4: CAS loop — atomic max: cập nhật target = max(target, value) một cách lock-free.
void atomic_max(atomic<int>& target, int value) {
    // TODO: int cur = target.load(); while (cur < value && !target.compare_exchange_weak(cur, value)) {}
}

// TODO 5: False sharing. Hai struct dưới đây: một bị false sharing, một không. Sửa Padded.
struct Unpadded {
    atomic<long long> a{0};
    atomic<long long> b{0};
};
struct Padded {
    atomic<long long> a{0};  // TODO: alignas(128)  (Apple M-series dùng line 128B; x86 là 64B)
    atomic<long long> b{0};  // TODO: alignas(128)
};
template <class S>
double bench_two_counters(S& s) {
    return bench::time_ms([&] {
        thread t1([&] { for (int i = 0; i < 20'000'000; ++i) s.a.fetch_add(1, memory_order_relaxed); });
        thread t2([&] { for (int i = 0; i < 20'000'000; ++i) s.b.fetch_add(1, memory_order_relaxed); });
        t1.join(), t2.join();
    }, 1);
}

int main() {
    CHECK_EQ(atomic_count(8, 100000), 800000LL);

    SpinLock sl;
    long long shared = 0;
    {
        vector<thread> ts;
        for (int i = 0; i < 4; ++i)
            ts.emplace_back([&] {
                for (int k = 0; k < 20000; ++k) {
                    lock_guard<SpinLock> g(sl);
                    ++shared;
                }
            });
        for (auto& t : ts) t.join();
    }
    CHECK_EQ(shared, 80000LL);

    for (int rep = 0; rep < 100; ++rep) {
        Published p;
        int got = 0;
        thread c([&] { got = consumer(p); });
        thread pr([&] { producer(p); });
        pr.join(), c.join();
        if (got != 10) { CHECK_EQ(got, 10); break; }
    }

    atomic<int> mx{INT_MIN};
    {
        vector<thread> ts;
        for (int t = 0; t < 4; ++t)
            ts.emplace_back([&, t] { for (int i = 0; i < 10000; ++i) atomic_max(mx, t * 10000 + i); });
        for (auto& t : ts) t.join();
    }
    CHECK_EQ(mx.load(), 39999);

    CHECK(alignof(Padded) >= 64);
    Unpadded u;
    Padded pd;
    bench::print("false sharing (unpadded)", bench_two_counters(u));
    bench::print("padded", bench_two_counters(pd));
    // TODO: ghi nhận xét — chênh bao nhiêu lần?

    return tst::summary();
}
