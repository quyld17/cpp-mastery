// =====================================================================================
// Phase 4 - Bài 01: RAII & smart pointers — "GC" của C++
// Chạy: ./run.sh phase4-modern/01_raii_smart_pointers.cpp
// -------------------------------------------------------------------------------------
// Đọc: learncpp.com chương 22 (Move semantics & smart pointers); Effective Modern C++ Item 18-22
//
// RAII = Resource Acquisition Is Initialization: tài nguyên (memory, file, lock, socket) được
// gắn với lifetime của object trên stack. Destructor giải phóng -> không leak kể cả khi có exception.
//
//   unique_ptr<T>  : sở hữu DUY NHẤT. Không copy được, chỉ move. Chi phí = raw pointer. MẶC ĐỊNH dùng cái này.
//   shared_ptr<T>  : sở hữu chung, đếm tham chiếu (atomic -> có chi phí). Dùng khi thật sự cần.
//   weak_ptr<T>    : quan sát shared_ptr mà không tăng count -> phá vòng tham chiếu.
//   make_unique / make_shared — luôn dùng thay vì `new`.
//   Quy tắc: code C++ hiện đại gần như KHÔNG có `new`/`delete` trần.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// Đếm số object đang sống — dùng để kiểm tra leak.
struct Tracked {
    static inline int alive = 0;
    int id;
    explicit Tracked(int i) : id(i) { ++alive; }
    ~Tracked() { --alive; }
    Tracked(const Tracked&) = delete;
    Tracked& operator=(const Tracked&) = delete;
};

// TODO 1: ScopeGuard — gọi hàm f khi ra khỏi scope (trừ khi đã dismiss()).
//         Đây là pattern RAII tổng quát (giống `defer` của Go, `finally` của Java).
//         Không cho copy.
template <class F>
class ScopeGuard {
public:
    explicit ScopeGuard(F f) : f_(std::move(f)) {}
    // TODO: destructor, dismiss(), xoá copy
private:
    F f_;
    bool active_ = true;
};

// TODO 2: Tạo vector chứa n Tracked bằng unique_ptr (id = 0..n-1).
vector<unique_ptr<Tracked>> make_many(int n) {
    // TODO
    return {};
}

// TODO 3: Chuyển quyền sở hữu: lấy phần tử cuối ra khỏi vector và trả về (vector giảm 1 phần tử).
unique_ptr<Tracked> take_last(vector<unique_ptr<Tracked>>& v) {
    // TODO: std::move
    return nullptr;
}

// TODO 4: Hàm "quan sát" — chỉ đọc, không nhận quyền sở hữu. Signature nên là gì?
//         (Tracked* / const Tracked& — KHÔNG phải unique_ptr by value, cũng không phải const unique_ptr&)
int read_id(const Tracked& t) { return t.id; }

// TODO 5: Linked list sở hữu bằng unique_ptr: không cần destroy() thủ công.
//         Cảnh báo: list rất dài -> destructor đệ quy có thể stack overflow. Viết ~UList() lặp để tránh.
struct UNode {
    int val;
    unique_ptr<UNode> next;
};
class UList {
public:
    void push_front(int v) { /* TODO */ }
    vector<int> to_vec() const { /* TODO */ return {}; }
    // TODO: ~UList() iterative
private:
    unique_ptr<UNode> head_;
};

// TODO 6: shared_ptr + weak_ptr — cây Parent/Child.
//         Parent giữ shared_ptr<Child>, Child giữ ... gì tới Parent để KHÔNG tạo vòng tham chiếu?
//         Sửa kiểu của `parent` cho đúng.
struct Child;
struct Parent {
    static inline int alive = 0;
    vector<shared_ptr<Child>> children;
    Parent() { ++alive; }
    ~Parent() { --alive; }
};
struct Child {
    static inline int alive = 0;
    shared_ptr<Parent> parent;  // TODO: BUG - vòng tham chiếu -> leak. Sửa kiểu.
    Child() { ++alive; }
    ~Child() { --alive; }
    bool parent_alive() const {
        // TODO: sau khi sửa thành weak_ptr, dùng !parent.expired() hoặc parent.lock()
        return parent != nullptr;
    }
};

// TODO 7: unique_ptr với custom deleter — quản lý FILE* của C.
//         Trả về số byte của file (đọc hết). Không được gọi fclose thủ công.
long file_size(const char* path) {
    // TODO: unique_ptr<FILE, decltype(&fclose)> f(fopen(path, "rb"), &fclose);
    return -1;
}

int main() {
    // ScopeGuard
    {
        int counter = 0;
        {
            ScopeGuard g([&] { counter++; });
        }
        CHECK_EQ(counter, 1);
        {
            ScopeGuard g([&] { counter++; });
            // TODO: bỏ comment khi có dismiss()
            // g.dismiss();
        }
        // CHECK_EQ(counter, 1);
        CHECK(!is_copy_constructible_v<ScopeGuard<function<void()>>>);
    }

    // unique_ptr
    {
        auto v = make_many(3);
        CHECK_EQ(Tracked::alive, 3);
        auto last = take_last(v);
        CHECK_EQ(v.size(), size_t(2));
        CHECK(last && last->id == 2);
        if (last) CHECK_EQ(read_id(*last), 2);
        CHECK(sizeof(unique_ptr<Tracked>) == sizeof(Tracked*));  // zero-overhead
    }
    CHECK_EQ(Tracked::alive, 0);

    // UList
    {
        UList l;
        for (int i = 0; i < 3; ++i) l.push_front(i);
        CHECK_EQ(l.to_vec(), vector<int>{2, 1, 0});
        UList big;
        for (int i = 0; i < 1'000'000; ++i) big.push_front(i);  // destructor đệ quy sẽ crash ở đây
    }

    // shared/weak
    {
        weak_ptr<Child> watch;
        {
            auto p = make_shared<Parent>();
            auto c = make_shared<Child>();
            c->parent = p;
            p->children.push_back(c);
            watch = c;
            CHECK(c->parent_alive());
            CHECK_EQ(c.use_count(), 2L);  // c + p->children[0]
        }
        CHECK_EQ(Parent::alive, 0);  // FAIL nếu còn vòng tham chiếu
        CHECK_EQ(Child::alive, 0);
        CHECK(watch.expired());
    }

    // custom deleter
    {
        const char* path = "/tmp/cpp_mastery_test.txt";
        if (FILE* f = fopen(path, "wb")) {
            fputs("hello raii", f);
            fclose(f);
        }
        CHECK_EQ(file_size(path), 10L);
        CHECK_EQ(file_size("/definitely/not/here"), -1L);
    }

    return tst::summary();
}
