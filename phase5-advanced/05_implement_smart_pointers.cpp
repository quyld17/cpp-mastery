// =====================================================================================
// Phase 5 - Bài 05: Tự cài đặt unique_ptr và shared_ptr — câu phỏng vấn kinh điển
// Chạy: ./run.sh phase5-advanced/05_implement_smart_pointers.cpp
//       ./run.sh -T phase5-advanced/05_implement_smart_pointers.cpp   (kiểm tra data race của refcount)
// -------------------------------------------------------------------------------------
// UniquePtr<T>: move-only, release(), reset(), get(), operator*, operator->, explicit operator bool.
// SharedPtr<T>: control block chứa refcount ATOMIC; copy tăng, destructor giảm, về 0 thì delete.
//   Câu hỏi follow-up phỏng vấn:
//    - Tại sao make_shared hiệu quả hơn shared_ptr(new T)? (1 lần cấp phát cho cả object + control block)
//    - memory_order nào cho increment/decrement? (relaxed cho ++, acq_rel cho --)
//    - shared_ptr có thread-safe không? (refcount có; bản thân object trỏ tới thì không)
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

struct Tracked {
    static inline atomic<int> alive{0};
    int v;
    explicit Tracked(int x = 0) : v(x) { ++alive; }
    ~Tracked() { --alive; }
};

template <class T>
class UniquePtr {
public:
    UniquePtr() = default;
    explicit UniquePtr(T* p) : p_(p) {}
    ~UniquePtr() { /* TODO */ }

    // TODO: xoá copy, viết move ctor/assign (noexcept)

    T* get() const { return p_; }
    T& operator*() const { return *p_; }
    T* operator->() const { return p_; }
    explicit operator bool() const { return p_ != nullptr; }
    T* release() { /* TODO */ return nullptr; }
    void reset(T* p = nullptr) { /* TODO: cẩn thận reset(get()) */ }

private:
    T* p_ = nullptr;
};

template <class T, class... Args>
UniquePtr<T> make_unique_ptr(Args&&... args) {
    return UniquePtr<T>(new T(std::forward<Args>(args)...));
}

template <class T>
class SharedPtr {
    struct Control {
        atomic<long> count{1};
    };

public:
    SharedPtr() = default;
    explicit SharedPtr(T* p) : p_(p), ctrl_(p ? new Control : nullptr) {}
    ~SharedPtr() { release(); }

    SharedPtr(const SharedPtr& o) {
        // TODO
    }
    SharedPtr& operator=(const SharedPtr& o) {
        // TODO (tự gán?)
        return *this;
    }
    SharedPtr(SharedPtr&& o) noexcept {
        // TODO
    }
    SharedPtr& operator=(SharedPtr&& o) noexcept {
        // TODO
        return *this;
    }

    long use_count() const { return ctrl_ ? ctrl_->count.load() : 0; }
    T* get() const { return p_; }
    T& operator*() const { return *p_; }
    T* operator->() const { return p_; }

private:
    void release() {
        // TODO: giảm count; nếu về 0 thì delete p_ và ctrl_
    }
    T* p_ = nullptr;
    Control* ctrl_ = nullptr;
};

int main() {
    {
        auto a = make_unique_ptr<Tracked>(5);
        CHECK(a && a->v == 5);
        UniquePtr<Tracked> b = std::move(a);
        CHECK(!a);
        CHECK(b && (*b).v == 5);
        b.reset(new Tracked(6));
        CHECK_EQ(Tracked::alive.load(), 1);
        Tracked* raw = b.release();
        CHECK(!b);
        delete raw;
        CHECK(!is_copy_constructible_v<UniquePtr<int>>);
        CHECK(is_nothrow_move_constructible_v<UniquePtr<int>>);
    }
    CHECK_EQ(Tracked::alive.load(), 0);

    {
        SharedPtr<Tracked> s1(new Tracked(1));
        CHECK_EQ(s1.use_count(), 1L);
        {
            SharedPtr<Tracked> s2 = s1;
            CHECK_EQ(s1.use_count(), 2L);
            SharedPtr<Tracked> s3;
            s3 = s2;
            CHECK_EQ(s1.use_count(), 3L);
            s3 = s3;
            CHECK_EQ(s1.use_count(), 3L);
            SharedPtr<Tracked> s4 = std::move(s3);
            CHECK_EQ(s1.use_count(), 3L);
            CHECK(s3.get() == nullptr);
        }
        CHECK_EQ(s1.use_count(), 1L);
        CHECK_EQ(Tracked::alive.load(), 1);
    }
    CHECK_EQ(Tracked::alive.load(), 0);

    // Đa luồng: nhiều thread copy/destroy cùng lúc. Chạy với -T để TSan kiểm tra.
    {
        SharedPtr<Tracked> root(new Tracked(42));
        vector<thread> ts;
        for (int t = 0; t < 4; ++t)
            ts.emplace_back([root] {
                for (int i = 0; i < 10000; ++i) {
                    SharedPtr<Tracked> local = root;
                    (void)local->v;
                }
            });
        for (auto& t : ts) t.join();
        CHECK_EQ(root.use_count(), 1L);
    }
    CHECK_EQ(Tracked::alive.load(), 0);

    return tst::summary();
}
