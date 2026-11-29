// =====================================================================================
// Phase 5 - Bài 06 (CAPSTONE): Vector<T> generic — placement new, raw memory, exception safety
// Chạy: ./run.sh phase5-advanced/06_implement_vector.cpp
// -------------------------------------------------------------------------------------
// Khác IntVec (phase 4): T bất kỳ, có thể không có default ctor, có thể throw.
//  - Cấp phát bộ nhớ THÔ (chưa xây object): ::operator new(n * sizeof(T)) hoặc std::allocator<T>.
//  - Xây object tại chỗ: placement new  `new (ptr) T(args...)`  hoặc std::construct_at (C++20).
//  - Huỷ object không giải phóng bộ nhớ: p->~T()  hoặc std::destroy_at.
//  - Giải phóng bộ nhớ thô: ::operator delete(ptr).
//  - Khi grow: dùng std::move_if_noexcept để giữ strong exception guarantee.
//  - Helper hữu ích: uninitialized_move, uninitialized_copy, destroy (trong <memory>).
// Test dùng Tracked đếm ctor/dtor -> phát hiện mọi leak hoặc double-destroy.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

struct Tracked {
    static inline int alive = 0, copies = 0;
    string s;
    explicit Tracked(string x) : s(std::move(x)) { ++alive; }  // KHÔNG có default ctor
    Tracked(const Tracked& o) : s(o.s) { ++alive; ++copies; }
    Tracked(Tracked&& o) noexcept : s(std::move(o.s)) { ++alive; }
    Tracked& operator=(const Tracked& o) { s = o.s; ++copies; return *this; }
    Tracked& operator=(Tracked&& o) noexcept { s = std::move(o.s); return *this; }
    ~Tracked() { --alive; }
};

template <class T>
class Vector {
public:
    Vector() = default;
    ~Vector() {
        // TODO: destroy tất cả phần tử, rồi giải phóng bộ nhớ thô
    }
    Vector(const Vector& o) {
        // TODO
    }
    Vector(Vector&& o) noexcept {
        // TODO
    }
    Vector& operator=(Vector o) noexcept {
        swap(o);
        return *this;
    }
    void swap(Vector& o) noexcept {
        std::swap(data_, o.data_);
        std::swap(size_, o.size_);
        std::swap(cap_, o.cap_);
    }

    void reserve(size_t n) {
        // TODO: nếu n > cap_: cấp phát thô mới, move_if_noexcept các phần tử sang, destroy cũ, free cũ
    }

    template <class... Args>
    T& emplace_back(Args&&... args) {
        // TODO: nếu đầy -> reserve(max(1, 2*cap_)); construct_at(data_ + size_, forward...)
        //       CẨN THẬN: emplace_back(v[0]) khi cần realloc — args tham chiếu vào bộ nhớ cũ!
        //       Hãy xây phần tử mới vào bộ nhớ MỚI trước khi move/destroy phần tử cũ.
        tst::todo("Vector::emplace_back");  // TODO: xoá dòng này
    }
    void push_back(const T& x) { emplace_back(x); }
    void push_back(T&& x) { emplace_back(std::move(x)); }
    void pop_back() {
        // TODO
    }
    void clear() {
        // TODO
    }

    T& operator[](size_t i) { return data_[i]; }
    const T& operator[](size_t i) const { return data_[i]; }
    size_t size() const { return size_; }
    size_t capacity() const { return cap_; }
    T* begin() { return data_; }
    T* end() { return data_ + size_; }

private:
    T* data_ = nullptr;
    size_t size_ = 0, cap_ = 0;
};

int main() {
    {
        Vector<Tracked> v;
        for (int i = 0; i < 100; ++i) v.emplace_back(to_string(i));
        CHECK_EQ(v.size(), size_t(100));
        CHECK_EQ(Tracked::alive, 100);
        CHECK_EQ(Tracked::copies, 0);  // move noexcept -> không copy khi grow
        if (v.size() == 100) CHECK_EQ(v[99].s, string("99"));

        v.pop_back();
        CHECK_EQ(Tracked::alive, 99);

        Vector<Tracked> w = v;  // copy
        CHECK_EQ(Tracked::alive, 198);
        Vector<Tracked> z = std::move(w);
        CHECK_EQ(Tracked::alive, 198);
        CHECK_EQ(w.size(), size_t(0));

        v.clear();
        CHECK_EQ(Tracked::alive, 99);
        CHECK(v.capacity() >= 99);
    }
    CHECK_EQ(Tracked::alive, 0);

    {
        // emplace_back tham chiếu vào chính nó khi realloc
        Vector<string> v;
        v.emplace_back("hello world, this string is long enough to avoid SSO");
        for (int i = 0; i < 10; ++i) v.push_back(v[0]);
        CHECK_EQ(v.size(), size_t(11));
        if (v.size() == 11) CHECK_EQ(v[10], v[0]);
    }

    {
        Vector<int> vi;
        for (int i = 0; i < 10; ++i) vi.push_back(i);
        int s = 0;
        for (int x : vi) s += x;
        CHECK_EQ(s, 45);
    }

    return tst::summary();
}
