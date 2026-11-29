// =====================================================================================
// Phase 3 - Bài 03: Graph — BFS / DFS / Dijkstra / Topo sort / Union-Find
// Chạy: ./run.sh phase3-leetcode/03_graphs.cpp
// -------------------------------------------------------------------------------------
// Template C++:
//   vector<vector<int>> adj(n);                         // không trọng số
//   vector<vector<pair<int,int>>> adj(n);               // (đỉnh, trọng số)
//   constexpr int DIRS[4][2] = {{0,1},{1,0},{0,-1},{-1,0}};
//   Dijkstra: priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
//             auto [d, u] = pq.top(); pq.pop(); if (d > dist[u]) continue;
//   INF: dùng numeric_limits<long long>::max() / 4 hoặc 1e18 để tránh tràn khi cộng.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

// TODO 1: Union-Find với path compression + union by size. Viết như class tái sử dụng được.
class DSU {
public:
    explicit DSU(int n) {
        // TODO: parent_ iota, size_ = 1
    }
    int find(int x) {
        // TODO
        return x;
    }
    bool unite(int a, int b) {
        // TODO: trả về false nếu đã cùng tập
        return false;
    }
    int components() const { return comps_; }

private:
    vector<int> parent_, size_;
    int comps_ = 0;
};

// TODO 2 (LC 684): Redundant Connection — dùng DSU.
vector<int> find_redundant_connection(const vector<vector<int>>& edges) {
    // TODO
    return {};
}

// TODO 3 (LC 743): Network Delay Time — Dijkstra. Nút đánh số 1..n. -1 nếu không tới được hết.
int network_delay_time(const vector<vector<int>>& times, int n, int k) {
    // TODO
    return -1;
}

// TODO 4 (LC 210): Course Schedule II — Kahn (BFS topo). Trả {} nếu có chu trình.
//         Test kiểm tra tính hợp lệ của thứ tự, nên thứ tự cụ thể không quan trọng.
vector<int> find_order(int n, const vector<vector<int>>& prereq) {
    // TODO
    return {};
}

// TODO 5 (LC 1091): Shortest Path in Binary Matrix — BFS 8 hướng.
int shortest_path_binary_matrix(const vector<vector<int>>& grid) {
    // TODO
    return -1;
}

// TODO 6 (LC 994): Rotting Oranges — multi-source BFS.
int oranges_rotting(vector<vector<int>> grid) {
    // TODO
    return -1;
}

// TODO 7 (LC 787): Cheapest Flights Within K Stops — Bellman-Ford k+1 vòng (copy mảng dist mỗi vòng).
int find_cheapest_price(int n, const vector<vector<int>>& flights, int src, int dst, int k) {
    // TODO
    return -1;
}

// TODO 8 (LC 1584): Min Cost to Connect All Points — Kruskal (sort edges + DSU) hoặc Prim O(n^2).
int min_cost_connect_points(const vector<vector<int>>& points) {
    // TODO
    return 0;
}

bool valid_topo(int n, const vector<vector<int>>& prereq, const vector<int>& order) {
    if ((int)order.size() != n) return false;
    vector<int> pos(n, -1);
    for (int i = 0; i < n; ++i) {
        if (order[i] < 0 || order[i] >= n || pos[order[i]] != -1) return false;
        pos[order[i]] = i;
    }
    for (auto& e : prereq)
        if (pos[e[1]] > pos[e[0]]) return false;
    return true;
}

int main() {
    DSU d(5);
    CHECK(d.unite(0, 1));
    CHECK(d.unite(1, 2));
    CHECK(!d.unite(0, 2));
    CHECK_EQ(d.components(), 3);
    CHECK_EQ(d.find(2), d.find(0));

    CHECK_EQ(find_redundant_connection({{1, 2}, {1, 3}, {2, 3}}), vector<int>{2, 3});
    CHECK_EQ(find_redundant_connection({{1, 2}, {2, 3}, {3, 4}, {1, 4}, {1, 5}}), vector<int>{1, 4});

    CHECK_EQ(network_delay_time({{2, 1, 1}, {2, 3, 1}, {3, 4, 1}}, 4, 2), 2);
    CHECK_EQ(network_delay_time({{1, 2, 1}}, 2, 2), -1);

    vector<vector<int>> pre{{1, 0}, {2, 0}, {3, 1}, {3, 2}};
    CHECK(valid_topo(4, pre, find_order(4, pre)));
    CHECK(find_order(2, {{0, 1}, {1, 0}}).empty());

    CHECK_EQ(shortest_path_binary_matrix({{0, 0, 0}, {1, 1, 0}, {1, 1, 0}}), 4);
    CHECK_EQ(shortest_path_binary_matrix({{1, 0}, {0, 0}}), -1);

    CHECK_EQ(oranges_rotting({{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}), 4);
    CHECK_EQ(oranges_rotting({{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}), -1);
    CHECK_EQ(oranges_rotting({{0, 2}}), 0);

    CHECK_EQ(find_cheapest_price(4, {{0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}}, 0, 3, 1), 700);
    CHECK_EQ(find_cheapest_price(3, {{0, 1, 100}, {1, 2, 100}, {0, 2, 500}}, 0, 2, 0), 500);

    CHECK_EQ(min_cost_connect_points({{0, 0}, {2, 2}, {3, 10}, {5, 2}, {7, 0}}), 20);

    return tst::summary();
}
