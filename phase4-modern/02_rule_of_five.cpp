// =====================================================================================
// Phase 4 - Bài 02: Rule of 0 / 3 / 5 — tự viết một "vector" quản lý bộ nhớ
// Chạy: ./run.sh phase4-modern/02_rule_of_five.cpp
// -------------------------------------------------------------------------------------
// Nếu class tự quản lý tài nguyên (raw pointer, file handle...), bạn phải viết đủ 5 hàm:
//   ~T()                        destructor
//   T(const T&)                 copy constructor      -> deep copy
//   T& operator=(const T&)      copy assignment       -> copy-and-swap idiom (exception-safe, tự gán an toàn)
//   T(T&&) noexcept             move constructor      -> "ăn cắp" pointer, để nguồn ở trạng thái rỗng hợp lệ
//   T& operator=(T&&) noexcept  move assignment
// Rule of 0: tốt nhất là KHÔNG tự quản lý — dùng vector/unique_ptr làm member, compiler tự sinh đúng cả 5.
//
// Câu hỏi phỏng vấn kinh điển: "Implement a vector / string class". Làm bài này cho thật kỹ.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

class IntVec {
public:
    IntVec() = default;
    explicit IntVec(size_t n, int val = 0) {
        // TODO: cấp phát n phần tử, gán val
    }
    IntVec(initializer_list<int> il) {
        // TODO
    }

    // ---- Rule of 5 ----
    ~IntVec() {
        // TODO
    }
    IntVec(const IntVec& o) {
        // TODO: deep copy
    }
    IntVec& operator=(IntVec o) {  // nhận BY VALUE -> copy-and-swap, dùng chung cho cả copy & move assign
        // TODO: swap(*this, o); return *this;
        return *this;
    }
    IntVec(IntVec&& o) noexcept {
        // TODO: lấy pointer của o, đặt o về rỗng
    }
    // (move assignment đã được operator=(IntVec) ở trên lo — giải thích tại sao bằng comment)

    friend void swap(IntVec& a, IntVec& b) noexcept {
        // TODO: swap từng member
    }

    // ---- API ----
    void push_back(int x) {
        // TODO: nếu đầy -> grow (capacity * 2, tối thiểu 1)
    }
    void pop_back() { /* TODO */ }
    int& operator[](size_t i) { return data_[i]; }
    const int& operator[](size_t i) const { return data_[i]; }
    int& at(size_t i) {
        // TODO: throw out_of_range nếu i >= size
        return data_[i];
    }
    size_t size() const { return size_; }
    size_t capacity() const { return cap_; }
    bool empty() const { return size_ == 0; }
    int* begin() { return data_; }  // pointer chính là iterator hợp lệ -> range-for chạy được!
    int* end() { return data_ + size_; }
    const int* begin() const { return data_; }
    const int* end() const { return data_ + size_; }

    bool operator==(const IntVec& o) const {
        // TODO
        return false;
    }

private:
    void grow(size_t new_cap) {
        // TODO: cấp phát mới, copy, delete[] cũ
    }
    int* data_ = nullptr;
    size_t size_ = 0, cap_ = 0;
};

// Rule of 0: class này KHÔNG cần viết hàm đặc biệt nào. Giải thích bằng comment tại sao.
struct Portfolio {
    string name;
    vector<double> weights;
    unique_ptr<int> secret;  // => Portfolio không copy được nhưng move được
};

int main() {
    IntVec a{1, 2, 3};
    CHECK_EQ(a.size(), size_t(3));
    if (a.size() != 3) tst::todo("IntVec(initializer_list) / grow / push_back");
    a.push_back(4);
    CHECK_EQ(a[3], 4);

    IntVec b = a;  // copy ctor
    b[0] = 100;
    CHECK_EQ(a[0], 1);  // deep copy: a không bị ảnh hưởng

    IntVec c;
    c = a;  // copy assign
    CHECK((c == a));
    c = c;  // tự gán phải an toàn
    CHECK((c == a));

    IntVec d = std::move(a);  // move ctor
    CHECK_EQ(d.size(), size_t(4));
    CHECK(a.empty());          // moved-from: rỗng hợp lệ
    CHECK(a.begin() == nullptr);

    IntVec e;
    e = std::move(d);  // move assign
    CHECK_EQ(e.size(), size_t(4));

    int sum = 0;
    for (int x : e) sum += x;
    CHECK_EQ(sum, 10);

    IntVec f(5, 7);
    CHECK_EQ(f.size(), size_t(5));
    CHECK_EQ(f[4], 7);
    bool threw = false;
    try { f.at(5); } catch (const out_of_range&) { threw = true; }
    CHECK(threw);

    IntVec g;
    for (int i = 0; i < 1000; ++i) g.push_back(i);
    CHECK_EQ(g.size(), size_t(1000));
    CHECK(g.capacity() >= 1000);
    for (int i = 0; i < 500; ++i) g.pop_back();
    CHECK_EQ(g[499], 499);

    CHECK(is_nothrow_move_constructible_v<IntVec>);
    CHECK(!is_copy_constructible_v<Portfolio>);
    CHECK(is_nothrow_move_constructible_v<Portfolio>);

    return tst::summary();
}
