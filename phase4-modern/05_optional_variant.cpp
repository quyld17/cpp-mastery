// =====================================================================================
// Phase 4 - Bài 05: optional / variant / string_view / from_chars — vocabulary types C++17
// Chạy: ./run.sh phase4-modern/05_optional_variant.cpp
// -------------------------------------------------------------------------------------
//  optional<T>   : có thể có hoặc không có giá trị (thay cho trả về -1 / null). Không cấp phát heap.
//  variant<A,B,C>: tagged union type-safe (thay cho class hierarchy + virtual khi tập kiểu ĐÓNG).
//                  std::visit + "overloaded" pattern.
//  string_view   : view không sở hữu -> nhanh, nhưng KHÔNG được trỏ vào string tạm đã chết.
//  from_chars / to_chars: parse/format số nhanh nhất trong STL, không locale, không exception.
//                  (Rất hay dùng khi parse market data.)
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1: parse_int bằng from_chars; nullopt nếu không hợp lệ hoặc còn thừa ký tự.
optional<int> parse_int(string_view s) {
    // TODO
    return nullopt;
}

// TODO 2: Parse giá "123.45" thành số nguyên đơn vị 1/100 (12345) — KHÔNG dùng double
//         (giá tiền trong trading thường được biểu diễn bằng fixed-point integer để tránh sai số).
//         Hỗ trợ "123", "123.4" (=12340), "0.05" (=5). Sai định dạng hoặc > 2 chữ số thập phân -> nullopt.
optional<long long> parse_price_cents(string_view s) {
    // TODO
    return nullopt;
}

// TODO 3: Tách string_view theo delim, trả về vector<string_view> (không copy chuỗi).
vector<string_view> split_sv(string_view s, char delim) {
    // TODO
    return {};
}

// TODO 4: Variant — các loại message từ sàn.
struct NewOrder { long long id; char side; int qty; long long price; };
struct Cancel { long long id; };
struct Trade { long long buy_id, sell_id; int qty; long long price; };
using Message = variant<NewOrder, Cancel, Trade>;

// helper "overloaded" — thuộc lòng pattern này
template <class... Ts>
struct overloaded : Ts... { using Ts::operator()...; };

// Trả về mô tả ngắn: "N:<id>", "C:<id>", "T:<qty>@<price>"
string describe(const Message& m) {
    // TODO: return visit(overloaded{ [](const NewOrder& o) {...}, [](const Cancel& c) {...}, ... }, m);
    return "";
}

// Tổng khối lượng giao dịch trong một chuỗi message (chỉ tính Trade). Dùng holds_alternative / get_if.
long long total_traded_qty(const vector<Message>& msgs) {
    // TODO
    return 0;
}

// TODO 5: Parse một dòng CSV thành Message: "N,1,B,100,10050" / "C,1" / "T,1,2,50,10050".
//         Lỗi -> nullopt. Dùng split_sv + parse_int (viết thêm parse_ll nếu cần).
optional<Message> parse_message(string_view line) {
    // TODO
    return nullopt;
}

// TODO 6 (bug hunt): hàm dưới trả về string_view trỏ vào string tạm -> dangling. Sửa kiểu trả về.
string_view make_greeting(const string& name) {
    string s = "hi " + name;
    return s;  // TODO: sửa
}

int main() {
    CHECK_EQ(parse_int("123"), optional<int>(123));
    CHECK_EQ(parse_int("-5"), optional<int>(-5));
    CHECK_EQ(parse_int("12x"), optional<int>());
    CHECK_EQ(parse_int(""), optional<int>());

    CHECK_EQ(parse_price_cents("123.45"), optional<long long>(12345));
    CHECK_EQ(parse_price_cents("123"), optional<long long>(12300));
    CHECK_EQ(parse_price_cents("123.4"), optional<long long>(12340));
    CHECK_EQ(parse_price_cents("0.05"), optional<long long>(5));
    CHECK_EQ(parse_price_cents("1.234"), optional<long long>());
    CHECK_EQ(parse_price_cents("abc"), optional<long long>());

    auto parts = split_sv("a,bb,,c", ',');
    CHECK_EQ(parts.size(), size_t(4));
    if (parts.size() == 4) CHECK(parts[1] == "bb" && parts[2].empty());

    vector<Message> msgs{NewOrder{1, 'B', 100, 10050}, Cancel{1}, Trade{2, 3, 40, 10049}, Trade{4, 5, 10, 10051}};
    CHECK_EQ(describe(msgs[0]), string("N:1"));
    CHECK_EQ(describe(msgs[1]), string("C:1"));
    CHECK_EQ(describe(msgs[2]), string("T:40@10049"));
    CHECK_EQ(total_traded_qty(msgs), 50LL);

    auto m1 = parse_message("N,7,S,25,9999");
    CHECK(m1.has_value() && holds_alternative<NewOrder>(*m1));
    if (m1 && holds_alternative<NewOrder>(*m1)) {
        auto& o = get<NewOrder>(*m1);
        CHECK(o.id == 7 && o.side == 'S' && o.qty == 25 && o.price == 9999);
    }
    CHECK(parse_message("C,9").has_value());
    CHECK(!parse_message("X,1").has_value());
    CHECK(!parse_message("N,1,B").has_value());

    // Tên dài để string nằm trên heap (vượt Small String Optimization) -> ASan bắt được lỗi dangling.
    CHECK_EQ(string(make_greeting("bob the builder from a land far far away")),
             string("hi bob the builder from a land far far away"));

    return tst::summary();
}
