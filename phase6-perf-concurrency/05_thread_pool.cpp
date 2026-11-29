// =====================================================================================
// Phase 6 - Bài 05: Thread pool với submit() trả về future
// Chạy: ./run.sh -T phase6-perf-concurrency/05_thread_pool.cpp
// -------------------------------------------------------------------------------------
//  - N worker thread chờ trên một queue các task (function<void()>).
//  - submit(f, args...) -> future<R>: bọc vào packaged_task<R()>, lưu shared_ptr để copy được vào function<void()>.
//  - Destructor: báo dừng, notify_all, join tất cả (xử lý hết task còn lại trước khi dừng).
//  - Kiến thức dùng: variadic + perfect forwarding (phase 5), mutex + cv (bài 02), invoke_result_t.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

class ThreadPool {
public:
    explicit ThreadPool(size_t n) {
        // TODO: tạo n worker; mỗi worker: loop { lấy task (chờ cv nếu rỗng & chưa stop); nếu stop & rỗng thì thoát; chạy task }
    }
    ~ThreadPool() {
        // TODO
    }
    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    template <class F, class... Args>
    auto submit(F&& f, Args&&... args) -> future<invoke_result_t<F, Args...>> {
        using R = invoke_result_t<F, Args...>;
        // TODO:
        // auto task = make_shared<packaged_task<R()>>(
        //     [f = std::forward<F>(f), ...args = std::forward<Args>(args)]() mutable { return std::invoke(f, args...); });
        // auto fut = task->get_future();
        // { lock_guard lk(m_); tasks_.emplace([task] { (*task)(); }); }
        // cv_.notify_one();
        // return fut;
        tst::todo("ThreadPool::submit");  // TODO: xoá dòng này
    }

private:
    vector<thread> workers_;
    queue<function<void()>> tasks_;
    mutex m_;
    condition_variable cv_;
    bool stop_ = false;
};

int main() {
    {
        ThreadPool pool(4);
        auto f1 = pool.submit([](int a, int b) { return a + b; }, 2, 3);
        auto f2 = pool.submit([] { return string("hello"); });
        CHECK_EQ(f1.get(), 5);
        CHECK_EQ(f2.get(), string("hello"));

        vector<future<long long>> fs;
        for (int i = 1; i <= 100; ++i)
            fs.push_back(pool.submit([i] { return 1LL * i * i; }));
        long long total = 0;
        for (auto& f : fs) total += f.get();
        CHECK_EQ(total, 338350LL);

        // exception được truyền qua future
        auto fe = pool.submit([]() -> int { throw runtime_error("boom"); });
        bool caught = false;
        try { fe.get(); } catch (const runtime_error& e) { caught = string(e.what()) == "boom"; }
        CHECK(caught);
    }
    {
        // Destructor phải chạy hết task còn trong queue
        atomic<int> done{0};
        {
            ThreadPool pool(2);
            for (int i = 0; i < 50; ++i)
                pool.submit([&] { this_thread::sleep_for(chrono::microseconds(100)); ++done; });
        }
        CHECK_EQ(done.load(), 50);
    }
    return tst::summary();
}
