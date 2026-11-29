// =====================================================================================
// Phase 4 - Bài 06: OOP bên trong — vtable, slicing, virtual destructor, memory layout
// Chạy: ./run.sh phase4-modern/06_oop_internals.cpp
// -------------------------------------------------------------------------------------
// Câu hỏi phỏng vấn quant dev cực hay gặp:
//  - "Virtual function hoạt động thế nào? Chi phí?" -> vptr trong object (8 byte), vtable per class,
//    gọi gián tiếp (không inline được, có thể branch mispredict, cache miss).
//  - "Tại sao destructor phải virtual?" -> delete qua base pointer sẽ không gọi destructor derived.
//  - "Object slicing là gì?"
//  - "sizeof(struct) bằng bao nhiêu?" -> alignment & padding.
//  - "Có thể gọi virtual function trong constructor không?" -> được, nhưng không dispatch xuống derived.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// ---------- Phần 1: virtual destructor ----------
struct Base {
    static inline int derived_destroyed = 0;
    ~Base() {}  // TODO: thiếu gì?
    virtual int f() const { return 1; }
};
struct Derived : Base {
    vector<int> big = vector<int>(1000);
    ~Derived() { ++derived_destroyed; }
    int f() const override { return 2; }
};

// ---------- Phần 2: object slicing ----------
// TODO: hàm này "cắt" Derived thành Base -> luôn trả về 1. Sửa signature để dispatch đúng.
int call_f(Base b) { return b.f(); }

// ---------- Phần 3: memory layout ----------
// TODO: KHÔNG chạy code, đoán sizeof mỗi struct (trên arm64/x86-64), điền vào GUESS_*, rồi chạy kiểm tra.
//       Sau đó sắp xếp lại field của Bad thành Good để giảm kích thước.
struct Bad {
    char a;
    double b;
    char c;
    int d;
};
struct Good {
    // TODO: cùng các field như Bad nhưng thứ tự tốt hơn
    char a;
    double b;
    char c;
    int d;
};
struct Empty {};
struct WithVirtual {
    int x;
    virtual ~WithVirtual() = default;
};
struct alignas(64) CacheLine {  // tránh false sharing (phase 6)
    int counter;
};
constexpr size_t GUESS_BAD = 0;          // TODO
constexpr size_t GUESS_GOOD = 0;         // TODO
constexpr size_t GUESS_EMPTY = 0;        // TODO
constexpr size_t GUESS_WITHVIRTUAL = 0;  // TODO
constexpr size_t GUESS_CACHELINE = 0;    // TODO

// ---------- Phần 4: virtual trong constructor ----------
struct A {
    string log;
    A() { log += who(); }
    virtual string who() const { return "A"; }
    virtual ~A() = default;
};
struct B : A {
    B() { log += who(); }
    string who() const override { return "B"; }
};
constexpr const char* GUESS_LOG = "";  // TODO: B().log bằng gì?

// ---------- Phần 5: final & devirtualization ----------
// TODO: đánh dấu class Fast là `final` — compiler có thể gọi trực tiếp (devirtualize) khi biết kiểu tĩnh là Fast.
struct Iface {
    virtual ~Iface() = default;
    virtual int value() const = 0;
};
struct Fast : Iface {
    int value() const override { return 42; }
};

int main() {
    {
        Base* p = new Derived;
        delete p;
        CHECK_EQ(Base::derived_destroyed, 1);  // FAIL (và ASan báo lỗi) khi destructor không virtual
    }
    {
        Derived d;
        CHECK_EQ(call_f(d), 2);
    }
    {
        CHECK_EQ(sizeof(Bad), GUESS_BAD);
        CHECK_EQ(sizeof(Good), GUESS_GOOD);
        CHECK(sizeof(Good) < sizeof(Bad));
        CHECK_EQ(sizeof(Empty), GUESS_EMPTY);
        CHECK_EQ(sizeof(WithVirtual), GUESS_WITHVIRTUAL);
        CHECK_EQ(sizeof(CacheLine), GUESS_CACHELINE);
    }
    {
        B b;
        CHECK_EQ(b.log, string(GUESS_LOG));
    }
    {
        CHECK(is_final_v<Fast>);
        Fast f;
        CHECK_EQ(f.value(), 42);
    }
    return tst::summary();
}
