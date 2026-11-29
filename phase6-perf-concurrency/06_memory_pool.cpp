// =====================================================================================
// Phase 6 - Bài 06: Object pool / free list — tránh malloc trên hot path
// Chạy: ./run.sh phase6-perf-concurrency/06_memory_pool.cpp       (đúng đắn + ASan)
//       ./run.sh -O phase6-perf-concurrency/06_memory_pool.cpp    (benchmark)
// -------------------------------------------------------------------------------------
// Trong trading system, hot path (nhận market data -> quyết định -> gửi lệnh) KHÔNG được gọi malloc/new:
// malloc có thể lock, syscall, page fault -> latency spike. Giải pháp: cấp phát trước (pre-allocate) một
// pool cố định và tái sử dụng.
//
// ObjectPool<T, N>:
//  - Một mảng thô chứa N slot (alignas(T) std::byte storage[N * sizeof(T)]).
//  - Free list: slot rảnh chứa chỉ số/pointer tới slot rảnh tiếp theo (dùng chính vùng nhớ của slot — "intrusive").
//  - create(args...) -> T*: lấy slot đầu free list, placement new. nullptr nếu hết.
//  - destroy(T*): gọi ~T(), trả slot về đầu free list. O(1).
// =====================================================================================
#include <bits/stdc++.h>
#include "bench.h"
#include "test.h"
using namespace std;

template <class T, size_t N>
class ObjectPool {
    union Slot {
        Slot* next;
        alignas(T) std::byte storage[sizeof(T)];
    };

public:
    ObjectPool() {
        // TODO: nối tất cả slot thành free list: slots_[i].next = &slots_[i+1], cuối = nullptr; free_ = &slots_[0]
    }
    ~ObjectPool() {
        // Giả định: người dùng đã destroy hết object. (Nâng cao: assert(in_use_ == 0) trong debug.)
    }
    ObjectPool(const ObjectPool&) = delete;
    ObjectPool& operator=(const ObjectPool&) = delete;

    template <class... Args>
    T* create(Args&&... args) {
        // TODO
        return nullptr;
    }
    void destroy(T* p) {
        // TODO: p->~T(); reinterpret_cast<Slot*>(p)->next = free_; free_ = ...
    }
    size_t in_use() const { return in_use_; }
    static constexpr size_t capacity() { return N; }

private:
    array<Slot, N> slots_;
    Slot* free_ = nullptr;
    size_t in_use_ = 0;
};

struct Order {
    static inline int alive = 0;
    long long id, price;
    int qty;
    char side;
    Order(long long i, long long p, int q, char s) : id(i), price(p), qty(q), side(s) { ++alive; }
    ~Order() { --alive; }
};

int main() {
    {
        static ObjectPool<Order, 4> pool;
        Order* a = pool.create(1, 100, 10, 'B');
        Order* b = pool.create(2, 101, 20, 'S');
        CHECK(a && b && a != b);
        if (a && b) CHECK(a->id == 1 && b->qty == 20);
        CHECK_EQ(pool.in_use(), size_t(2));
        CHECK_EQ(Order::alive, 2);
        Order* c = pool.create(3, 1, 1, 'B');
        Order* d = pool.create(4, 1, 1, 'B');
        CHECK(pool.create(5, 1, 1, 'B') == nullptr);  // hết chỗ
        pool.destroy(b);
        CHECK_EQ(Order::alive, 3);
        Order* e = pool.create(6, 1, 1, 'S');
        CHECK(e == b);  // tái sử dụng slot vừa trả (LIFO -> cache còn nóng)
        for (Order* p : {a, c, d, e})
            if (p) pool.destroy(p);
        CHECK_EQ(pool.in_use(), size_t(0));
        CHECK_EQ(Order::alive, 0);
        CHECK(reinterpret_cast<uintptr_t>(a) % alignof(Order) == 0);
    }

    // Benchmark: churn 1M lần create/destroy với ~1000 object sống cùng lúc.
    {
        constexpr int LIVE = 1000, OPS = 2'000'000;
        static ObjectPool<Order, LIVE> pool;
        vector<Order*> live(LIVE, nullptr);
        mt19937 rng(7);
        vector<int> idx(OPS);
        for (auto& i : idx) i = rng() % LIVE;

        bench::print("new/delete", bench::time_ms([&] {
            for (int i : idx) {
                delete live[i];
                live[i] = new Order(i, 100, 1, 'B');
            }
            for (auto& p : live) delete p, p = nullptr;
        }, 3));
        bench::print("ObjectPool", bench::time_ms([&] {
            for (int i : idx) {
                if (live[i]) pool.destroy(live[i]);
                live[i] = pool.create(i, 100, 1, 'B');
            }
            for (auto& p : live) if (p) pool.destroy(p), p = nullptr;
        }, 3));
        // TODO: ghi nhận xét. Ngoài throughput trung bình, điều quan trọng hơn với trading là TAIL latency (p99.9) —
        //       bài phase7/03 sẽ đo cái đó.
    }
    return tst::summary();
}
