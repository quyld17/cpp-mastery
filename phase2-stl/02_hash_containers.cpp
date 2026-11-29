// =====================================================================================
// Phase 2 - Bài 02: unordered_map / unordered_set (≈ HashMap / HashSet)
// Chạy: ./run.sh phase2-stl/02_hash_containers.cpp
// -------------------------------------------------------------------------------------
//   unordered_map<string, int> m;
//   m[key]++;                    // operator[] TỰ CHÈN key với giá trị mặc định (0) nếu chưa có!
//   m.count(key) / m.contains(key) (C++20)   // kiểm tra tồn tại, KHÔNG chèn
//   auto it = m.find(key); if (it != m.end()) it->second ...
//   m.insert({k, v}) / m.emplace(k, v) / m.try_emplace(k, args...)  // không ghi đè nếu đã có
//   m.erase(key)
//   for (auto& [k, v] : m) ...   // structured bindings
//   m.reserve(n)                 // tránh rehash
//
// Gotchas:
//  - Không có sẵn hash cho pair<int,int>, vector<int>... -> tự viết hash hoặc encode thành long long.
//  - Trên Codeforces, unordered_map có thể bị anti-hash test -> dùng custom hash (splitmix64).
//    LeetCode thì thường OK.
//  - Thứ tự duyệt không xác định.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1 (LC 1): Two Sum. Trả về {i, j} với i < j.
vector<int> two_sum(const vector<int>& nums, int target) {
    // TODO
    return {};
}

// TODO 2 (LC 49): Group Anagrams. Trả về các nhóm; test sẽ tự sort nên thứ tự không quan trọng.
//         Key: chuỗi đã sort, hoặc encode mảng đếm 26 ký tự.
vector<vector<string>> group_anagrams(const vector<string>& strs) {
    // TODO
    return {};
}

// TODO 3 (LC 128): Longest Consecutive Sequence — O(n) bằng unordered_set.
int longest_consecutive(const vector<int>& nums) {
    // TODO
    return 0;
}

// TODO 4 (LC 560): Subarray Sum Equals K — prefix sum + hashmap.
int subarray_sum(const vector<int>& nums, int k) {
    // TODO
    return 0;
}

// TODO 5: Hash cho pair<int,int>. Viết struct PairHash có operator() const trả về size_t.
//         Sau đó dùng unordered_set<pair<int,int>, PairHash> để đếm số điểm phân biệt.
struct PairHash {
    size_t operator()(const pair<int, int>& p) const {
        // TODO: ví dụ: hash<long long>{}(((long long)p.first << 32) ^ (unsigned)p.second)
        return 0;
    }
};
int count_distinct_points(const vector<pair<int, int>>& pts) {
    // TODO
    return 0;
}

// TODO 6: Kiểm tra key có tồn tại mà KHÔNG làm thay đổi map (const map -> không dùng được operator[]!).
bool has_key(const unordered_map<string, int>& m, const string& key) {
    // TODO
    return false;
}

// TODO 7: Trả về giá trị của key, hoặc def nếu không có. (pattern getOrDefault của Java)
int get_or(const unordered_map<string, int>& m, const string& key, int def) {
    // TODO
    return 0;
}

// TODO 8 (LC 387): First Unique Character — trả về index, -1 nếu không có.
//         Thử dùng array<int, 26> thay hashmap — nhanh hơn nhiều.
int first_uniq_char(const string& s) {
    // TODO
    return -1;
}

// TODO 9 (LC 380): RandomizedSet — insert/remove/getRandom O(1).
//         vector<int> + unordered_map<int, int> (value -> index). Khi remove: swap với phần tử cuối.
class RandomizedSet {
public:
    bool insert(int val) { /* TODO */ return false; }
    bool remove(int val) { /* TODO */ return false; }
    int getRandom() { /* TODO: dùng rng_ */ return 0; }
    int size() const { return (int)vals_.size(); }

private:
    vector<int> vals_;
    unordered_map<int, int> pos_;
    mt19937 rng_{42};  // dùng <random>, KHÔNG dùng rand()
};

int main() {
    CHECK_EQ(two_sum({2, 7, 11, 15}, 9), vector<int>{0, 1});
    CHECK_EQ(two_sum({3, 2, 4}, 6), vector<int>{1, 2});

    auto groups = group_anagrams({"eat", "tea", "tan", "ate", "nat", "bat"});
    for (auto& gr : groups) sort(gr.begin(), gr.end());
    sort(groups.begin(), groups.end());
    CHECK_EQ(groups, vector<vector<string>>{{"ate", "eat", "tea"}, {"bat"}, {"nat", "tan"}});

    CHECK_EQ(longest_consecutive({100, 4, 200, 1, 3, 2}), 4);
    CHECK_EQ(longest_consecutive({}), 0);

    CHECK_EQ(subarray_sum({1, 1, 1}, 2), 2);
    CHECK_EQ(subarray_sum({1, -1, 0}, 0), 3);

    CHECK_EQ(count_distinct_points({{1, 2}, {2, 1}, {1, 2}, {-1, 2}}), 3);

    unordered_map<string, int> m{{"a", 1}};
    CHECK(has_key(m, "a"));
    CHECK(!has_key(m, "b"));
    CHECK_EQ(get_or(m, "a", -1), 1);
    CHECK_EQ(get_or(m, "z", -1), -1);
    CHECK_EQ(m.size(), size_t(1));

    CHECK_EQ(first_uniq_char("leetcode"), 0);
    CHECK_EQ(first_uniq_char("loveleetcode"), 2);
    CHECK_EQ(first_uniq_char("aabb"), -1);

    RandomizedSet rs;
    CHECK(rs.insert(1));
    CHECK(!rs.insert(1));
    CHECK(rs.insert(2));
    CHECK(rs.remove(1));
    CHECK(!rs.remove(1));
    CHECK_EQ(rs.getRandom(), 2);
    CHECK_EQ(rs.size(), 1);

    return tst::summary();
}
