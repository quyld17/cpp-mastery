// =====================================================================================
// Phase 1 - Bài 05: struct / class / operator overloading / inheritance cơ bản
// Chạy: ./run.sh phase1-basics/05_classes.cpp
// -------------------------------------------------------------------------------------
// Đọc trước: learncpp.com chương 13-15 (classes), 21 (operator overloading), 24-25 (inheritance)
//
// KHÁC JAVA:
//  - struct vs class: chỉ khác default access (struct = public, class = private).
//  - Object có thể nằm trên STACK: `Point p{1, 2};` (không cần new). Ra khỏi scope -> destructor chạy.
//  - Constructor dùng member initializer list: Foo(int x) : x_(x) {}
//  - Hàm thành viên không sửa object -> đánh dấu `const`: int size() const;
//  - Method KHÔNG virtual theo mặc định (Java thì mọi method đều virtual).
//  - Class có virtual function -> destructor PHẢI virtual.
//  - Operator overloading: ==, <, +, <<, [] ... ; C++20 có `<=>` (spaceship) + `= default`.
//  - Không có `interface`: dùng abstract class (có pure virtual `= 0`).
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// ---------------- TODO 1: Point ----------------
// - Có x, y kiểu int, public.
// - So sánh == và < (theo x rồi y): dùng `auto operator<=>(const Point&) const = default;`
//   (C++20 tự sinh cả ==, !=, <, <=, >, >=). Thử xoá nó đi để thấy sort/set báo lỗi.
// - operator<< để in "(x, y)".
struct Point {
    int x = 0, y = 0;
    // TODO: thêm operator<=>
    auto operator<=>(const Point&) const = default;
};
// TODO: operator<< (free function)
// ostream& operator<<(ostream& os, const Point& p) { ... }

// ---------------- TODO 2: Fraction ----------------
// Phân số luôn ở dạng tối giản, mẫu dương. Fraction(2, -4) -> -1/2.
// Mẫu = 0 -> throw invalid_argument.
// Hỗ trợ: +, *, ==, to_string() trả về "-1/2" (hoặc "3" nếu mẫu = 1).
class Fraction {
public:
    Fraction(long long num, long long den = 1) {
        // TODO: dùng member initializer list hoặc gán, rồi normalize (std::gcd ở <numeric>)
    }
    long long num() const { return num_; }
    long long den() const { return den_; }

    Fraction operator+(const Fraction& o) const {
        // TODO
        return *this;
    }
    Fraction operator*(const Fraction& o) const {
        // TODO
        return *this;
    }
    bool operator==(const Fraction& o) const {
        // TODO
        return false;
    }
    string to_string() const {
        // TODO
        return "";
    }

private:
    long long num_ = 0, den_ = 1;
};

// ---------------- TODO 3: BankAccount ----------------
// - explicit constructor (tại sao explicit? thử bỏ đi và viết `BankAccount b = "x";`?)
// - Không cho copy (= delete) — một tài khoản không nên bị nhân bản.
// - static live_count(): số account đang tồn tại (tăng ở ctor, giảm ở dtor).
// - withdraw trả false nếu không đủ tiền.
class BankAccount {
public:
    explicit BankAccount(string owner, long long balance = 0) {
        // TODO
    }
    ~BankAccount() {
        // TODO
    }
    // TODO: xoá copy constructor & copy assignment

    void deposit(long long amount) { /* TODO */ }
    bool withdraw(long long amount) { /* TODO */ return false; }
    long long balance() const { return balance_; }
    const string& owner() const { return owner_; }
    static int live_count() { return live_; }

private:
    string owner_;
    long long balance_ = 0;
    static inline int live_ = 0;  // C++17 inline static: không cần định nghĩa ngoài class
};

// ---------------- TODO 4: Shape hierarchy ----------------
// - Shape: abstract, có `virtual double area() const = 0;`, `virtual string name() const = 0;`
//   và virtual destructor.
// - Circle(r), Rect(w, h): override (nhớ từ khoá `override`).
// - total_area: tính tổng diện tích qua con trỏ base (dynamic dispatch).
struct Shape {
    // TODO
    virtual ~Shape() = default;
};
struct Circle : Shape {
    double r;
    explicit Circle(double r_) : r(r_) {}
    // TODO
};
struct Rect : Shape {
    double w, h;
    Rect(double w_, double h_) : w(w_), h(h_) {}
    // TODO
};

double total_area(const vector<unique_ptr<Shape>>& shapes) {
    // TODO: for (const auto& s : shapes) ... s->area()
    return 0;
}

int main() {
    // Point
    vector<Point> pts{{3, 1}, {1, 2}, {1, 1}};
    // TODO: bỏ comment khi đã có operator<=> và operator<<
    sort(pts.begin(), pts.end());
    CHECK((pts[0] == Point{1, 1}));
    CHECK((pts[2] == Point{3, 1}));
    ostringstream os; os << pts[1];
    CHECK_EQ(os.str(), string("(1, 2)"));
    set<Point> ps(pts.begin(), pts.end());
    CHECK_EQ(ps.size(), size_t(3));

    // Fraction
    CHECK_EQ(Fraction(2, -4).to_string(), string("-1/2"));
    CHECK_EQ(Fraction(6, 3).to_string(), string("2"));
    CHECK((Fraction(1, 2) + Fraction(1, 3) == Fraction(5, 6)));
    CHECK((Fraction(2, 3) * Fraction(3, 4) == Fraction(1, 2)));
    CHECK((Fraction(1, 2) + 1 == Fraction(3, 2)));  // int -> Fraction ngầm định (implicit conversion)
    bool threw = false;
    try { Fraction bad(1, 0); } catch (const invalid_argument&) { threw = true; }
    CHECK(threw);

    // BankAccount
    {
        BankAccount a("alice", 100);
        BankAccount b("bob");
        CHECK_EQ(BankAccount::live_count(), 2);
        a.deposit(50);
        CHECK(a.withdraw(120));
        CHECK(!a.withdraw(1000));
        CHECK_EQ(a.balance(), 30LL);
        CHECK(!is_copy_constructible_v<BankAccount>);
        CHECK(!(is_convertible_v<string, BankAccount>));
    }
    CHECK_EQ(BankAccount::live_count(), 0);  // ra khỏi scope -> destructor chạy (RAII)

    // Shapes
    vector<unique_ptr<Shape>> shapes;
    shapes.push_back(make_unique<Circle>(1.0));
    shapes.push_back(make_unique<Rect>(2.0, 3.0));
    CHECK_NEAR(total_area(shapes), M_PI + 6.0, 1e-9);
    CHECK(is_abstract_v<Shape>);
    CHECK(has_virtual_destructor_v<Shape>);

    return tst::summary();
}
