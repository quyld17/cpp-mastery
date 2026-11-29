// =====================================================================================
// Phase 3 - Bài 05: Design problems — nơi C++ khác Java nhiều nhất
// Chạy: ./run.sh phase3-leetcode/05_design.cpp
// -------------------------------------------------------------------------------------
//  - LRU: list<pair<int,int>> + unordered_map<int, list<pair<int,int>>::iterator>.
//         list::splice(pos, other, it) di chuyển node O(1), iterator vẫn hợp lệ (khác vector!).
//  - Trie: node chứa array<unique_ptr<Node>, 26> (tự giải phóng) hoặc array<int,26> trong pool vector
//          (nhanh hơn, cache tốt hơn — cách hay dùng trong code hiệu năng cao).
//  - Iterator invalidation rules: https://en.cppreference.com/w/cpp/container#Iterator_invalidation
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1 (LC 146): LRU Cache — get/put O(1).
class LRUCache {
public:
    explicit LRUCache(int capacity) : cap_(capacity) {}
    int get(int key) {
        // TODO
        return -1;
    }
    void put(int key, int value) {
        // TODO
    }

private:
    int cap_;
    list<pair<int, int>> items_;  // front = mới dùng nhất
    unordered_map<int, list<pair<int, int>>::iterator> pos_;
};

// TODO 2 (LC 208): Trie — phiên bản unique_ptr (không cần destructor thủ công!).
class Trie {
    struct Node {
        array<unique_ptr<Node>, 26> next{};
        bool end = false;
    };
    Node root_;

public:
    void insert(const string& w) { /* TODO */ }
    bool search(const string& w) const { /* TODO */ return false; }
    bool startsWith(const string& p) const { /* TODO */ return false; }
};

// TODO 3: Trie — phiên bản pool: vector<array<int,26>> children; vector<bool> end; index 0 = root.
//         Không có cấp phát riêng lẻ, dữ liệu liền mạch. Đếm số từ có prefix p.
class TriePool {
public:
    TriePool() { new_node(); }
    void insert(const string& w) { /* TODO: tăng cnt_ ở mỗi node đi qua */ }
    int count_prefix(const string& p) const { /* TODO */ return 0; }

private:
    int new_node() {
        ch_.push_back({});
        ch_.back().fill(-1);
        cnt_.push_back(0);
        return (int)ch_.size() - 1;
    }
    vector<array<int, 26>> ch_;
    vector<int> cnt_;
};

// TODO 4 (LC 155): Min Stack — mỗi phần tử lưu pair(value, min tới hiện tại).
class MinStack {
public:
    void push(int v) { /* TODO */ }
    void pop() { /* TODO */ }
    int top() const { /* TODO */ return 0; }
    int getMin() const { /* TODO */ return 0; }

private:
    vector<pair<int, int>> st_;
};

// TODO 5 (LC 981): Time Based Key-Value Store — unordered_map<string, vector<pair<int,string>>>
//         + upper_bound với comparator/projection.
class TimeMap {
public:
    void set(const string& key, const string& value, int timestamp) { /* TODO */ }
    string get(const string& key, int timestamp) const { /* TODO */ return ""; }

private:
    unordered_map<string, vector<pair<int, string>>> m_;
};

// TODO 6 (LC 460): LFU Cache — khó. unordered_map<key, {value, freq, list iterator}> +
//         unordered_map<freq, list<key>> + minFreq.
class LFUCache {
public:
    explicit LFUCache(int capacity) : cap_(capacity) {}
    int get(int key) { /* TODO */ return -1; }
    void put(int key, int value) { /* TODO */ }

private:
    int cap_;
    // TODO: thêm member
};

int main() {
    LRUCache lru(2);
    lru.put(1, 1);
    lru.put(2, 2);
    CHECK_EQ(lru.get(1), 1);
    lru.put(3, 3);  // evict 2
    CHECK_EQ(lru.get(2), -1);
    lru.put(4, 4);  // evict 1
    CHECK_EQ(lru.get(1), -1);
    CHECK_EQ(lru.get(3), 3);
    CHECK_EQ(lru.get(4), 4);
    lru.put(4, 40);
    CHECK_EQ(lru.get(4), 40);

    Trie t;
    t.insert("apple");
    CHECK(t.search("apple"));
    CHECK(!t.search("app"));
    CHECK(t.startsWith("app"));
    t.insert("app");
    CHECK(t.search("app"));

    TriePool tp;
    for (auto w : {"apple", "app", "apply", "bat"}) tp.insert(w);
    CHECK_EQ(tp.count_prefix("app"), 3);
    CHECK_EQ(tp.count_prefix("b"), 1);
    CHECK_EQ(tp.count_prefix("c"), 0);
    CHECK_EQ(tp.count_prefix(""), 4);

    MinStack ms;
    ms.push(-2), ms.push(0), ms.push(-3);
    CHECK_EQ(ms.getMin(), -3);
    ms.pop();
    CHECK_EQ(ms.top(), 0);
    CHECK_EQ(ms.getMin(), -2);

    TimeMap tm;
    tm.set("foo", "bar", 1);
    CHECK_EQ(tm.get("foo", 1), string("bar"));
    CHECK_EQ(tm.get("foo", 3), string("bar"));
    tm.set("foo", "bar2", 4);
    CHECK_EQ(tm.get("foo", 4), string("bar2"));
    CHECK_EQ(tm.get("foo", 0), string(""));
    CHECK_EQ(tm.get("nope", 5), string(""));

    LFUCache lfu(2);
    lfu.put(1, 1);
    lfu.put(2, 2);
    CHECK_EQ(lfu.get(1), 1);
    lfu.put(3, 3);  // evict 2 (freq thấp nhất)
    CHECK_EQ(lfu.get(2), -1);
    CHECK_EQ(lfu.get(3), 3);
    lfu.put(4, 4);  // 1 và 3 cùng freq 2 -> evict 1 (LRU trong cùng freq)
    CHECK_EQ(lfu.get(1), -1);
    CHECK_EQ(lfu.get(3), 3);
    CHECK_EQ(lfu.get(4), 4);

    return tst::summary();
}
