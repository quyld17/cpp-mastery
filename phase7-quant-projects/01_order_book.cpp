// =====================================================================================
// Phase 7 - Project 01: Limit Order Book + Matching Engine
// Chạy: ./run.sh phase7-quant-projects/01_order_book.cpp        (đúng đắn)
//       ./run.sh -O phase7-quant-projects/01_order_book.cpp     (benchmark)
// -------------------------------------------------------------------------------------
// Đây là bài "phải làm" cho quant dev / HFT. Hầu như công ty nào cũng hỏi biến thể của nó.
//
// Quy tắc khớp lệnh (price-time priority):
//  - Lệnh MUA khớp với lệnh BÁN có giá thấp nhất trước; cùng giá thì lệnh đến trước khớp trước (FIFO).
//  - Lệnh limit mua giá P khớp được với ask <= P. Giá khớp = giá của lệnh ĐANG NẰM TRÊN SỔ (maker).
//  - Phần chưa khớp của lệnh limit nằm lại trên sổ. Market order: khớp hết có thể, phần dư bị huỷ.
//  - modify_qty: GIẢM qty -> giữ nguyên vị trí ưu tiên. TĂNG qty -> mất ưu tiên (xuống cuối hàng đợi giá đó).
//    new_qty <= 0 -> tương đương cancel.
//  - id trùng với lệnh đang sống -> bỏ qua lệnh mới, trả về {}.
//
// BƯỚC 1 (đúng đắn): cài đặt đơn giản, ví dụ:
//     map<int64_t, list<Order>, greater<>> bids;  map<int64_t, list<Order>> asks;
//     unordered_map<uint64_t, {side, price, list<Order>::iterator}> index;   // cancel O(log n) / O(1)
//   Có sẵn NaiveBook (O(n), chắc chắn đúng) để fuzz test so sánh.
// BƯỚC 2 (hiệu năng) — sau khi pass, tối ưu và đo lại:
//   - Giá là số nguyên tick trong một dải hẹp -> mảng các level đánh index theo giá thay cho map.
//   - Intrusive doubly-linked list + ObjectPool (phase 6) cho Order -> không malloc trên hot path.
//   - Theo dõi best bid/ask bằng biến, chỉ quét khi level tốt nhất rỗng.
//   - vector<Trade>& out truyền vào thay vì trả về vector mới mỗi lần.
// Đọc thêm: "How to Build a Fast Limit Order Book" (WK Selph, blog), CppCon 2017 Carl Cook.
// =====================================================================================
#include <bits/stdc++.h>
#include "bench.h"
#include "test.h"
using namespace std;

enum class Side : uint8_t { Buy, Sell };

struct Trade {
    uint64_t taker_id, maker_id;
    int64_t price;
    int32_t qty;
    bool operator==(const Trade&) const = default;
};
ostream& operator<<(ostream& os, const Trade& t) {
    return os << "{taker=" << t.taker_id << " maker=" << t.maker_id << " " << t.qty << "@" << t.price << "}";
}

// ===================== TODO: OrderBook của bạn =====================
class OrderBook {
public:
    vector<Trade> add_limit(uint64_t id, Side side, int64_t price, int32_t qty) {
        // TODO
        return {};
    }
    vector<Trade> add_market(uint64_t id, Side side, int32_t qty) {
        // TODO
        return {};
    }
    bool cancel(uint64_t id) {
        // TODO
        return false;
    }
    bool modify_qty(uint64_t id, int32_t new_qty) {
        // TODO
        return false;
    }
    optional<int64_t> best_bid() const { /* TODO */ return nullopt; }
    optional<int64_t> best_ask() const { /* TODO */ return nullopt; }
    int64_t volume_at(Side side, int64_t price) const { /* TODO */ return 0; }
    // Top `levels` mức giá tốt nhất của một phía: (price, tổng qty)
    vector<pair<int64_t, int64_t>> depth(Side side, int levels) const { /* TODO */ return {}; }
    size_t order_count() const { /* TODO */ return 0; }

private:
    // TODO
};

// ===================== NaiveBook: tham chiếu O(n), ĐỪNG sửa =====================
class NaiveBook {
    struct O { uint64_t id; Side side; int64_t price; int32_t qty; uint64_t seq; };
    vector<O> os_;
    uint64_t seq_ = 0;

    int best_idx(Side side) const {
        int best = -1;
        for (int i = 0; i < (int)os_.size(); ++i) {
            if (os_[i].side != side) continue;
            if (best == -1) { best = i; continue; }
            const O &a = os_[i], &b = os_[best];
            bool better = side == Side::Buy ? (a.price > b.price || (a.price == b.price && a.seq < b.seq))
                                            : (a.price < b.price || (a.price == b.price && a.seq < b.seq));
            if (better) best = i;
        }
        return best;
    }
    vector<Trade> match(uint64_t id, Side side, int32_t& qty, optional<int64_t> limit) {
        vector<Trade> out;
        Side other = side == Side::Buy ? Side::Sell : Side::Buy;
        while (qty > 0) {
            int i = best_idx(other);
            if (i < 0) break;
            O& m = os_[i];
            if (limit && (side == Side::Buy ? m.price > *limit : m.price < *limit)) break;
            int32_t q = min(qty, m.qty);
            out.push_back({id, m.id, m.price, q});
            qty -= q, m.qty -= q;
            if (m.qty == 0) os_.erase(os_.begin() + i);
        }
        return out;
    }
    int find(uint64_t id) const {
        for (int i = 0; i < (int)os_.size(); ++i)
            if (os_[i].id == id) return i;
        return -1;
    }

public:
    vector<Trade> add_limit(uint64_t id, Side side, int64_t price, int32_t qty) {
        if (find(id) >= 0 || qty <= 0) return {};
        auto t = match(id, side, qty, price);
        if (qty > 0) os_.push_back({id, side, price, qty, seq_++});
        return t;
    }
    vector<Trade> add_market(uint64_t id, Side side, int32_t qty) {
        if (find(id) >= 0 || qty <= 0) return {};
        return match(id, side, qty, nullopt);
    }
    bool cancel(uint64_t id) {
        int i = find(id);
        if (i < 0) return false;
        os_.erase(os_.begin() + i);
        return true;
    }
    bool modify_qty(uint64_t id, int32_t new_qty) {
        int i = find(id);
        if (i < 0) return false;
        if (new_qty <= 0) return cancel(id);
        if (new_qty > os_[i].qty) os_[i].seq = seq_++;
        os_[i].qty = new_qty;
        return true;
    }
    optional<int64_t> best_bid() const { int i = best_idx(Side::Buy); return i < 0 ? nullopt : optional(os_[i].price); }
    optional<int64_t> best_ask() const { int i = best_idx(Side::Sell); return i < 0 ? nullopt : optional(os_[i].price); }
    int64_t volume_at(Side side, int64_t price) const {
        int64_t v = 0;
        for (auto& o : os_) if (o.side == side && o.price == price) v += o.qty;
        return v;
    }
    vector<pair<int64_t, int64_t>> depth(Side side, int levels) const {
        map<int64_t, int64_t> agg;
        for (auto& o : os_) if (o.side == side) agg[o.price] += o.qty;
        vector<pair<int64_t, int64_t>> out(agg.begin(), agg.end());
        if (side == Side::Buy) reverse(out.begin(), out.end());
        if ((int)out.size() > levels) out.resize(levels);
        return out;
    }
    size_t order_count() const { return os_.size(); }
};

// ===================== Tests =====================
using TV = vector<Trade>;
using DV = vector<pair<int64_t, int64_t>>;

template <class Book>
void scenario() {
    Book b;
    CHECK(b.add_limit(1, Side::Buy, 100, 10).empty());
    CHECK(b.add_limit(2, Side::Buy, 101, 5).empty());
    CHECK(b.add_limit(3, Side::Sell, 103, 7).empty());
    CHECK(b.add_limit(4, Side::Sell, 104, 3).empty());
    CHECK_EQ(b.best_bid(), optional<int64_t>(101));
    CHECK_EQ(b.best_ask(), optional<int64_t>(103));
    CHECK_EQ(b.order_count(), size_t(4));
    CHECK_EQ(b.depth(Side::Buy, 5), DV{{101, 5}, {100, 10}});
    CHECK_EQ(b.depth(Side::Sell, 1), DV{{103, 7}});

    // Lệnh bán limit 100 cắt qua 2 mức giá mua
    CHECK_EQ(b.add_limit(5, Side::Sell, 100, 12), TV{{5, 2, 101, 5}, {5, 1, 100, 7}});
    CHECK_EQ(b.volume_at(Side::Buy, 100), 3);
    CHECK_EQ(b.best_bid(), optional<int64_t>(100));
    CHECK_EQ(b.order_count(), size_t(3));

    // Market buy
    CHECK_EQ(b.add_market(6, Side::Buy, 8), TV{{6, 3, 103, 7}, {6, 4, 104, 1}});
    CHECK_EQ(b.best_ask(), optional<int64_t>(104));
    CHECK_EQ(b.volume_at(Side::Sell, 104), 2);

    CHECK(b.cancel(4));
    CHECK(!b.cancel(4));
    CHECK_EQ(b.best_ask(), optional<int64_t>());
    CHECK_EQ(b.order_count(), size_t(1));

    // Time priority trong cùng mức giá
    CHECK(b.add_limit(7, Side::Buy, 100, 4).empty());
    CHECK_EQ(b.volume_at(Side::Buy, 100), 7);
    CHECK_EQ(b.add_limit(8, Side::Sell, 99, 5), TV{{8, 1, 100, 3}, {8, 7, 100, 2}});
    CHECK_EQ(b.volume_at(Side::Buy, 100), 2);

    CHECK(b.add_limit(9, Side::Sell, 102, 5).empty());
    CHECK_EQ(b.add_limit(10, Side::Buy, 102, 2), TV{{10, 9, 102, 2}});
    CHECK_EQ(b.volume_at(Side::Sell, 102), 3);

    // modify: giảm giữ ưu tiên, tăng mất ưu tiên
    CHECK(b.modify_qty(7, 1));
    CHECK_EQ(b.volume_at(Side::Buy, 100), 1);
    CHECK(b.add_limit(11, Side::Buy, 100, 5).empty());
    CHECK(b.modify_qty(7, 10));  // 7 xuống sau 11
    CHECK_EQ(b.add_market(12, Side::Sell, 6), TV{{12, 11, 100, 5}, {12, 7, 100, 1}});
    CHECK_EQ(b.volume_at(Side::Buy, 100), 9);

    // Market lớn hơn thanh khoản: phần dư bị huỷ
    CHECK_EQ(b.add_market(13, Side::Buy, 100), TV{{13, 9, 102, 3}});
    CHECK_EQ(b.best_ask(), optional<int64_t>());
    CHECK(!b.modify_qty(999, 5));
    CHECK(b.modify_qty(7, 0));  // = cancel
    CHECK_EQ(b.order_count(), size_t(0));

    // id trùng
    CHECK(b.add_limit(20, Side::Buy, 50, 1).empty());
    CHECK(b.add_limit(20, Side::Sell, 50, 1).empty());
    CHECK_EQ(b.order_count(), size_t(1));
}

// Fuzz: so sánh với NaiveBook trên luồng lệnh ngẫu nhiên.
void fuzz(int ops, unsigned seed) {
    OrderBook mine;
    NaiveBook ref;
    mt19937 rng(seed);
    vector<uint64_t> ids;
    uint64_t next_id = 1;
    for (int i = 0; i < ops; ++i) {
        int r = rng() % 100;
        Side side = (rng() & 1) ? Side::Buy : Side::Sell;
        int64_t price = 95 + rng() % 11;
        int32_t qty = 1 + rng() % 20;
        if (r < 60) {
            uint64_t id = next_id++;
            ids.push_back(id);
            if (mine.add_limit(id, side, price, qty) != ref.add_limit(id, side, price, qty)) {
                CHECK(!"fuzz: add_limit trades mismatch");
                return;
            }
        } else if (r < 70) {
            uint64_t id = next_id++;
            if (mine.add_market(id, side, qty) != ref.add_market(id, side, qty)) {
                CHECK(!"fuzz: add_market trades mismatch");
                return;
            }
        } else if (r < 90 && !ids.empty()) {
            uint64_t id = ids[rng() % ids.size()];
            if (mine.cancel(id) != ref.cancel(id)) { CHECK(!"fuzz: cancel mismatch"); return; }
        } else if (!ids.empty()) {
            uint64_t id = ids[rng() % ids.size()];
            int32_t q = (int32_t)(rng() % 25);
            if (mine.modify_qty(id, q) != ref.modify_qty(id, q)) { CHECK(!"fuzz: modify mismatch"); return; }
        }
        if (mine.best_bid() != ref.best_bid() || mine.best_ask() != ref.best_ask() ||
            mine.order_count() != ref.order_count() || mine.depth(Side::Buy, 3) != ref.depth(Side::Buy, 3) ||
            mine.depth(Side::Sell, 3) != ref.depth(Side::Sell, 3)) {
            CHECK(!"fuzz: book state mismatch");
            printf("  mismatch at op %d (seed %u)\n", i, seed);
            return;
        }
    }
    CHECK(true);
}

void benchmark() {
    struct Op { int type; uint64_t id; Side side; int64_t price; int32_t qty; };
    mt19937 rng(42);
    vector<Op> ops;
    vector<uint64_t> live;
    uint64_t nid = 1;
    for (int i = 0; i < 2'000'000; ++i) {
        int r = rng() % 100;
        Side s = (rng() & 1) ? Side::Buy : Side::Sell;
        // Giá dao động quanh 10000, lệnh mua thường thấp hơn bán -> phần lớn nằm lại trên sổ (giống thực tế)
        int64_t p = 10000 + (s == Side::Buy ? -1 : 1) * (int64_t)(rng() % 50) + ((rng() % 20 == 0) ? (s == Side::Buy ? 30 : -30) : 0);
        if (r < 55) ops.push_back({0, nid, s, p, (int32_t)(1 + rng() % 100)}), live.push_back(nid++);
        else if (r < 60) ops.push_back({1, nid++, s, 0, (int32_t)(1 + rng() % 100)});
        else if (!live.empty()) {
            size_t k = rng() % live.size();
            ops.push_back({2, live[k], s, 0, 0});
            swap(live[k], live.back()), live.pop_back();
        }
    }
    OrderBook book;
    auto t0 = chrono::steady_clock::now();
    size_t trades = 0;
    for (auto& o : ops) {
        if (o.type == 0) trades += book.add_limit(o.id, o.side, o.price, o.qty).size();
        else if (o.type == 1) trades += book.add_market(o.id, o.side, o.qty).size();
        else book.cancel(o.id);
    }
    double ns = chrono::duration<double, nano>(chrono::steady_clock::now() - t0).count();
    printf("  %zu ops, %zu trades, %.1f ns/op (mục tiêu sau tối ưu: < 100 ns/op với -O)\n", ops.size(), trades, ns / ops.size());
}

int main() {
    puts("-- NaiveBook (tham chiếu, phải pass sẵn) --");
    scenario<NaiveBook>();
    int ref_fail = tst::g_fail;
    puts("-- OrderBook của bạn --");
    scenario<OrderBook>();
    if (tst::g_fail == ref_fail) {
        for (unsigned seed = 1; seed <= 20; ++seed) fuzz(3000, seed);
        if (tst::g_fail == ref_fail) benchmark();
    }
    return tst::summary();
}
