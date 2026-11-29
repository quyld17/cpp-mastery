// =====================================================================================
// Phase 6 - Bài 02: std::thread, mutex, condition_variable, future
// Chạy: ./run.sh -T phase6-perf-concurrency/02_threads_sync.cpp     (ThreadSanitizer)
// -------------------------------------------------------------------------------------
// Đọc: "C++ Concurrency in Action" (Anthony Williams) — chương 2, 3, 4. Sách gối đầu cho quant dev.
//
//   thread t(f, args...); t.join();          // PHẢI join hoặc detach trước khi thread bị huỷ (không thì terminate)
//   jthread (C++20): tự join khi huỷ + hỗ trợ stop_token
//   mutex m; { lock_guard lk(m); ... }       // RAII lock
//   unique_lock lk(m); cv.wait(lk, [&]{ return ready; });   // LUÔN dùng predicate (spurious wakeup)
//   scoped_lock lk(m1, m2);                  // khoá nhiều mutex không deadlock
//   async / future / promise / packaged_task
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1: Tính tổng song song với n_threads thread, mỗi thread xử lý 1 đoạn, ghi kết quả vào partial[t]
//         (không cần mutex vì mỗi thread ghi ô riêng). Sau đó cộng partial.
long long parallel_sum(const vector<int>& v, int n_threads) {
    // TODO
    return 0;
}

// TODO 2: Counter có data race — sửa bằng mutex. (Chạy -T để thấy TSan báo trước khi sửa.)
class Counter {
public:
    void inc() { ++value_; }  // TODO: bảo vệ bằng mutex
    long long get() const { return value_; }  // TODO

private:
    long long value_ = 0;
    // TODO: mutable mutex m_;  (mutable vì get() là const)
};

// TODO 3: BlockingQueue<T> không giới hạn: push() / pop() (chặn tới khi có phần tử) / close().
//         Sau close(): pop() trả về nullopt khi queue rỗng (để consumer thoát vòng lặp).
template <class T>
class BlockingQueue {
public:
    void push(T x) {
        // TODO: lock, push, notify_one
    }
    optional<T> pop() {
        // TODO: unique_lock + cv.wait với predicate (có phần tử || đã đóng)
        return nullopt;
    }
    void close() {
        // TODO: đặt closed_ = true, notify_all
    }

private:
    mutex m_;
    condition_variable cv_;
    deque<T> q_;
    bool closed_ = false;
};

// TODO 4: Chuyển tiền giữa 2 tài khoản — mỗi tài khoản có mutex riêng.
//         Viết transfer không deadlock khi 2 thread chuyển ngược chiều nhau cùng lúc (dùng scoped_lock).
struct Account {
    mutex m;
    long long balance = 0;
};
void transfer(Account& from, Account& to, long long amount) {
    // TODO
}

// TODO 5: Dùng std::async chạy f trên từng phần tử song song, trả về kết quả theo thứ tự.
vector<long long> parallel_map(const vector<int>& in, long long (*f)(int)) {
    // TODO: vector<future<long long>> fs; ... fs.push_back(async(launch::async, f, x)); ... get()
    return {};
}
long long slow_square(int x) {
    this_thread::sleep_for(chrono::milliseconds(10));
    return 1LL * x * x;
}

// TODO 6: Ping-pong: 2 thread in luân phiên "ping"/"pong" n lần vào log, dùng 1 mutex + 1 condition_variable.
vector<string> ping_pong(int n) {
    vector<string> log;
    // TODO
    return log;
}

int main() {
    vector<int> v(10'000'000);
    iota(v.begin(), v.end(), 0);
    long long expected = accumulate(v.begin(), v.end(), 0LL);
    CHECK_EQ(parallel_sum(v, 1), expected);
    CHECK_EQ(parallel_sum(v, 4), expected);
    CHECK_EQ(parallel_sum(v, 7), expected);

    Counter c;
    {
        vector<thread> ts;
        for (int i = 0; i < 8; ++i)
            ts.emplace_back([&] { for (int k = 0; k < 10000; ++k) c.inc(); });
        for (auto& t : ts) t.join();
    }
    CHECK_EQ(c.get(), 80000LL);

    BlockingQueue<int> q;
    long long consumed = 0;
    thread consumer([&] {
        while (auto x = q.pop()) consumed += *x;
    });
    vector<thread> producers;
    for (int p = 0; p < 3; ++p)
        producers.emplace_back([&] { for (int i = 1; i <= 1000; ++i) q.push(i); });
    for (auto& t : producers) t.join();
    q.close();
    consumer.join();
    CHECK_EQ(consumed, 3LL * 500500);

    Account a, b;
    a.balance = b.balance = 1'000'000;
    thread t1([&] { for (int i = 0; i < 10000; ++i) transfer(a, b, 1); });
    thread t2([&] { for (int i = 0; i < 10000; ++i) transfer(b, a, 1); });
    t1.join(), t2.join();
    CHECK_EQ(a.balance + b.balance, 2'000'000LL);
    CHECK_EQ(a.balance, 1'000'000LL);

    auto t0 = chrono::steady_clock::now();
    auto res = parallel_map({1, 2, 3, 4, 5, 6, 7, 8}, slow_square);
    auto ms = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - t0).count();
    CHECK_EQ(res, vector<long long>{1, 4, 9, 16, 25, 36, 49, 64});
    CHECK(ms < 60);  // chạy song song: ~10ms chứ không phải 80ms

    auto log = ping_pong(5);
    CHECK_EQ(log.size(), size_t(10));
    bool alt = true;
    for (size_t i = 0; i < log.size(); ++i) alt &= log[i] == (i % 2 == 0 ? "ping" : "pong");
    CHECK(alt);

    return tst::summary();
}
