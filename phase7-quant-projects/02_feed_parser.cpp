// =====================================================================================
// Phase 7 - Project 02: Binary market-data feed parser (kiểu NASDAQ ITCH) + CSV parser nhanh
// Chạy: ./run.sh phase7-quant-projects/02_feed_parser.cpp
//       ./run.sh -O phase7-quant-projects/02_feed_parser.cpp
// -------------------------------------------------------------------------------------
// Giao thức giả lập (BIG-ENDIAN như ITCH thật), các message nối liền nhau trong buffer:
//   Header (3 byte):  u16 length (tổng độ dài message, kể cả header) | u8 type
//   'A' AddOrder  (32 byte): header | u64 order_id | u8 side ('B'/'S') | u32 qty | i64 price (đơn vị 1e-4) | char[8] symbol (pad ' ')
//   'X' Cancel    (11 byte): header | u64 order_id
//   'E' Execute   (15 byte): header | u64 order_id | u32 qty
//   Type khác: BỎ QUA (dùng length để nhảy qua) — để tương thích khi sàn thêm message mới.
//
// Kiến thức:
//  - KHÔNG dùng `*reinterpret_cast<const uint64_t*>(p)`: vi phạm strict aliasing + có thể unaligned -> UB.
//    Dùng std::memcpy vào biến rồi đổi byte order (compiler tối ưu memcpy 8 byte thành 1 lệnh load).
//  - Đổi endian: __builtin_bswap16/32/64, hoặc std::byteswap (C++23), hoặc dịch bit thủ công.
//  - Handler là TEMPLATE parameter (không virtual) -> compiler inline toàn bộ callback.
//  - string_view symbol trỏ thẳng vào buffer -> zero-copy (nhưng chỉ sống khi buffer còn sống!).
//  - Streaming: buffer có thể kết thúc giữa chừng một message -> dừng lại, trả về số byte đã xử lý.
// =====================================================================================
#include <bits/stdc++.h>
#include "bench.h"
#include "test.h"
using namespace std;

struct AddOrder {
    uint64_t id;
    char side;
    uint32_t qty;
    int64_t price;
    string_view symbol;  // đã bỏ khoảng trắng cuối
};
struct CancelOrder { uint64_t id; };
struct ExecuteOrder { uint64_t id; uint32_t qty; };

// TODO 1: đọc số nguyên big-endian kiểu T (uint16_t/uint32_t/uint64_t/int64_t) tại p.
template <class T>
T read_be(const uint8_t* p) {
    // TODO: memcpy + bswap (nhớ: máy của bạn là little-endian; có thể kiểm tra bằng std::endian::native)
    (void)p;
    return T{};
}

// TODO 2: parse các message HOÀN CHỈNH trong [buf, buf+len), gọi h.on_add / h.on_cancel / h.on_execute.
//         Trả về số byte đã tiêu thụ (message dở dang ở cuối KHÔNG được tiêu thụ).
//         length < 3 -> dữ liệu hỏng: throw runtime_error.
template <class Handler>
size_t parse(const uint8_t* buf, size_t len, Handler& h) {
    // TODO
    (void)buf, (void)len, (void)h;
    return 0;
}

// ---------- Encoder (đã viết sẵn, dùng cho test) ----------
struct Encoder {
    vector<uint8_t> buf;
    template <class T>
    void be(T v) {
        for (int i = sizeof(T) - 1; i >= 0; --i) buf.push_back(uint8_t((uint64_t)v >> (8 * i)));
    }
    void header(uint16_t len, char type) { be<uint16_t>(len), buf.push_back((uint8_t)type); }
    void add(uint64_t id, char side, uint32_t qty, int64_t price, string sym) {
        header(32, 'A'), be(id), buf.push_back((uint8_t)side), be(qty), be(price);
        sym.resize(8, ' ');
        buf.insert(buf.end(), sym.begin(), sym.end());
    }
    void cancel(uint64_t id) { header(11, 'X'), be(id); }
    void execute(uint64_t id, uint32_t qty) { header(15, 'E'), be(id), be(qty); }
    void unknown(uint16_t len) { header(len, 'Z'), buf.insert(buf.end(), len - 3, 0xAB); }
};

struct Recorder {
    vector<string> log;
    void on_add(const AddOrder& a) {
        log.push_back("A " + to_string(a.id) + " " + a.side + " " + to_string(a.qty) + " " + to_string(a.price) + " " + string(a.symbol));
    }
    void on_cancel(const CancelOrder& c) { log.push_back("X " + to_string(c.id)); }
    void on_execute(const ExecuteOrder& e) { log.push_back("E " + to_string(e.id) + " " + to_string(e.qty)); }
};

// ---------- Phần CSV ----------
// Định dạng: "ts,symbol,price,qty\n", price có tối đa 4 chữ số thập phân -> fixed-point 1e-4.
struct Tick {
    int64_t ts;
    string_view symbol;
    int64_t price_e4;
    int32_t qty;
};

// Phiên bản chậm (đã viết sẵn) để so sánh.
vector<Tick> parse_csv_slow(const string& data, vector<string>& storage) {
    vector<Tick> out;
    istringstream in(data);
    string line;
    storage.clear();
    storage.reserve(data.size() / 10);
    while (getline(in, line)) {
        istringstream ls(line);
        string ts, sym, px, q;
        getline(ls, ts, ','), getline(ls, sym, ','), getline(ls, px, ','), getline(ls, q, ',');
        storage.push_back(sym);
        out.push_back({stoll(ts), storage.back(), llround(stod(px) * 10000), stoi(q)});
    }
    return out;
}

// TODO 3: Phiên bản nhanh: duyệt string_view một lần, from_chars, KHÔNG cấp phát string,
//         KHÔNG dùng double cho giá. reserve trước vector kết quả.
vector<Tick> parse_csv_fast(string_view data) {
    // TODO
    (void)data;
    return {};
}

int main() {
    // read_be
    const uint8_t b[] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
    CHECK_EQ(read_be<uint16_t>(b), uint16_t(0x0102));
    CHECK_EQ(read_be<uint32_t>(b), 0x01020304u);
    CHECK_EQ(read_be<uint64_t>(b), 0x0102030405060708ull);
    const uint8_t neg[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFE};
    CHECK_EQ(read_be<int64_t>(neg), int64_t(-2));

    // parse
    Encoder e;
    e.add(1, 'B', 100, 1234500, "AAPL");
    e.unknown(20);
    e.cancel(1);
    e.execute(7, 50);
    e.add(2, 'S', 5, -10000, "ESZ6");
    vector<string> expected{"A 1 B 100 1234500 AAPL", "X 1", "E 7 50", "A 2 S 5 -10000 ESZ6"};
    {
        Recorder r;
        CHECK_EQ(parse(e.buf.data(), e.buf.size(), r), e.buf.size());
        CHECK_EQ(r.log, expected);
    }
    // Streaming: cắt buffer ở mọi vị trí, nối phần dư với phần còn lại
    bool all_ok = true;
    for (size_t cut = 0; cut <= e.buf.size(); ++cut) {
        Recorder r;
        size_t used = parse(e.buf.data(), cut, r);
        vector<uint8_t> rest(e.buf.begin() + used, e.buf.end());
        size_t used2 = parse(rest.data(), rest.size(), r);
        if (used2 != rest.size() || r.log != expected) { all_ok = false; break; }
    }
    CHECK(all_ok);
    {
        Encoder bad;
        bad.header(2, 'A');
        Recorder r;
        bool threw = false;
        try { parse(bad.buf.data(), bad.buf.size(), r); } catch (const runtime_error&) { threw = true; }
        CHECK(threw);
    }

    // CSV
    string csv = "1000,AAPL,189.5,100\n1001,MSFT,410.1234,5\n1002,ESZ6,5000,1\n";
    auto ticks = parse_csv_fast(csv);
    CHECK_EQ(ticks.size(), size_t(3));
    if (ticks.size() == 3) {
        CHECK(ticks[0].ts == 1000 && ticks[0].symbol == "AAPL" && ticks[0].price_e4 == 1895000 && ticks[0].qty == 100);
        CHECK(ticks[1].price_e4 == 4101234 && ticks[1].symbol == "MSFT");
        CHECK(ticks[2].price_e4 == 50000000);
    }

    // Benchmark
    string big;
    mt19937 rng(1);
    const char* syms[] = {"AAPL", "MSFT", "NVDA", "ESZ6"};
    for (int i = 0; i < 500000; ++i)
        big += to_string(1700000000000LL + i) + "," + syms[rng() % 4] + "," + to_string(100 + rng() % 400) + "." +
               to_string(rng() % 10000) + "," + to_string(1 + rng() % 1000) + "\n";
    vector<string> storage;
    bench::print("CSV slow (istringstream/stod)", bench::time_ms([&] { bench::do_not_optimize(parse_csv_slow(big, storage)); }, 2));
    bench::print("CSV fast (string_view/from_chars)", bench::time_ms([&] { bench::do_not_optimize(parse_csv_fast(big)); }, 2));

    Encoder be;
    for (int i = 0; i < 1'000'000; ++i) {
        if (i % 3 == 0) be.add(i, 'B', 100, 1000000 + i, "AAPL");
        else if (i % 3 == 1) be.execute(i, 10);
        else be.cancel(i);
    }
    struct Count { size_t n = 0; void on_add(const AddOrder&) { ++n; } void on_cancel(const CancelOrder&) { ++n; } void on_execute(const ExecuteOrder&) { ++n; } } cnt;
    double ms = bench::time_ms([&] { parse(be.buf.data(), be.buf.size(), cnt); }, 3);
    printf("  binary: %.2f ns/msg, %.2f GB/s\n", ms * 1e6 / 1'000'000, be.buf.size() / (ms * 1e6));

    return tst::summary();
}
