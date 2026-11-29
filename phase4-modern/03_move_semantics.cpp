// =====================================================================================
// Phase 4 - Bài 03: Move semantics — đếm từng lần copy
// Chạy: ./run.sh phase4-modern/03_move_semantics.cpp
// -------------------------------------------------------------------------------------
// Đọc: Effective Modern C++ Item 23-30, "C++ Move Semantics - The Complete Guide" (Josuttis)
//
//  - lvalue: có tên, có địa chỉ. rvalue: giá trị tạm (kết quả hàm, literal, std::move(x)).
//  - std::move KHÔNG di chuyển gì — chỉ cast sang T&&, cho phép chọn overload move.
//  - Sau khi move, object nguồn ở trạng thái "valid but unspecified".
//  - RVO / NRVO: `return local;` -> compiler xây trực tiếp vào chỗ caller, KHÔNG copy/move.
//    ĐỪNG viết `return std::move(local);` — nó chặn NRVO.
//  - vector chỉ dùng move khi realloc nếu move ctor là noexcept (strong exception guarantee).
//  - emplace_back(args...) xây tại chỗ; push_back(T{...}) xây tạm rồi move.
//
// Mỗi TODO dưới đây yêu cầu SỐ LẦN COPY = 0 (và số move tối thiểu). Tracker đếm giùm bạn.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

struct Tracker {
    static inline int copies = 0, moves = 0;
    static void reset() { copies = moves = 0; }
    string payload;
    Tracker() = default;
    explicit Tracker(string s) : payload(std::move(s)) {}
    Tracker(const Tracker& o) : payload(o.payload) { ++copies; }
    Tracker& operator=(const Tracker& o) { payload = o.payload; ++copies; return *this; }
    // TODO 1: move ctor đang thiếu `noexcept` -> vector sẽ COPY khi realloc. Thêm noexcept cho cả 2.
    Tracker(Tracker&& o) : payload(std::move(o.payload)) { ++moves; }
    Tracker& operator=(Tracker&& o) { payload = std::move(o.payload); ++moves; return *this; }
};

// TODO 2: Hàm "sink" — lưu t vào vector. Sửa sao cho khi caller truyền rvalue thì 0 copy.
//         Gợi ý: nhận by value rồi std::move vào push_back.
void store(vector<Tracker>& v, Tracker t) {
    v.push_back(t);  // TODO: sửa
}

// TODO 3: Factory — sửa để 0 copy, 0 move (NRVO). Hiện đang viết sai.
Tracker make_tracker(const string& s) {
    Tracker t(s);
    return std::move(t);  // TODO: sửa
}

// TODO 4: Setter cho class. Viết sao cho cả lvalue & rvalue đều hiệu quả (pass by value + move).
class Order {
public:
    void set_tag(const Tracker& t) { tag_ = t; }  // TODO: sửa signature + body
    const Tracker& tag() const { return tag_; }

private:
    Tracker tag_;
};

// TODO 5: Trả về phần tử lớn nhất theo payload.size() và XOÁ nó khỏi vector, 0 copy.
Tracker extract_longest(vector<Tracker>& v) {
    // TODO: tìm iterator, std::move(*it) ra biến local, erase, return local
    return Tracker{};
}

// TODO 6: Ghép 2 vector: kết quả chứa a rồi b. a và b là rvalue -> phải 0 copy.
vector<Tracker> concat(vector<Tracker>&& a, vector<Tracker>&& b) {
    // TODO: gợi ý: move a vào result, rồi insert(make_move_iterator(...)) cho b
    return {};
}

// TODO 7 (QUIZ, ghi đáp án bằng comment): Sau đoạn sau, s1 và s2 chứa gì?
//   string s1 = "hello";
//   string s2 = std::move(s1);
//   const string s3 = "world";
//   string s4 = std::move(s3);   // move hay copy? Vì sao?

int main() {
    // 1. noexcept & realloc
    {
        vector<Tracker> v;
        v.emplace_back("a");
        Tracker::reset();
        for (int i = 0; i < 100; ++i) v.emplace_back("x");
        CHECK_EQ(Tracker::copies, 0);
    }
    // 2. sink
    {
        vector<Tracker> v;
        v.reserve(10);
        Tracker::reset();
        store(v, Tracker("tmp"));
        CHECK_EQ(Tracker::copies, 0);
        Tracker named("named");
        Tracker::reset();
        store(v, named);  // lvalue -> đúng 1 copy (không tránh được) + 1 move
        CHECK_EQ(Tracker::copies, 1);
        CHECK_EQ(Tracker::moves, 1);
    }
    // 3. NRVO
    {
        Tracker::reset();
        Tracker t = make_tracker("nrvo");
        CHECK_EQ(Tracker::copies, 0);
        CHECK_EQ(Tracker::moves, 0);
        CHECK_EQ(t.payload, string("nrvo"));
    }
    // 4. setter
    {
        Order o;
        Tracker::reset();
        o.set_tag(Tracker("rv"));
        CHECK_EQ(Tracker::copies, 0);
        CHECK_EQ(o.tag().payload, string("rv"));
    }
    // 5. extract
    {
        vector<Tracker> v;
        v.reserve(3);
        v.emplace_back("a"), v.emplace_back("abcd"), v.emplace_back("ab");
        Tracker::reset();
        Tracker t = extract_longest(v);
        CHECK_EQ(t.payload, string("abcd"));
        CHECK_EQ(v.size(), size_t(2));
        CHECK_EQ(Tracker::copies, 0);
    }
    // 6. concat
    {
        vector<Tracker> a, b;
        a.emplace_back("1"), a.emplace_back("2");
        b.emplace_back("3");
        Tracker::reset();
        auto c = concat(std::move(a), std::move(b));
        CHECK_EQ(c.size(), size_t(3));
        if (c.size() == 3) CHECK_EQ(c[2].payload, string("3"));
        CHECK_EQ(Tracker::copies, 0);
    }
    return tst::summary();
}
