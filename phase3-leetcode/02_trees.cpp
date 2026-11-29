// =====================================================================================
// Phase 3 - Bài 02: Binary Tree
// Chạy: ./run.sh phase3-leetcode/02_trees.cpp
// -------------------------------------------------------------------------------------
// Pattern C++ cần nhớ:
//   - BFS: queue<TreeNode*> q; while (!q.empty()) { int sz = q.size(); for (...) { auto* n = q.front(); q.pop(); ... } }
//   - Trả về nhiều giá trị từ DFS: pair / struct / array<int,2>.
//   - Bounds cho BST: dùng long long hoặc optional / pointer, vì node có thể bằng INT_MIN/INT_MAX.
//   - Serialize: ostringstream / string += ; Deserialize: istringstream >> token.
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---- helpers: build từ level-order kiểu LeetCode, nullopt = null ----
TreeNode* build(const vector<optional<int>>& v) {
    if (v.empty() || !v[0]) return nullptr;
    TreeNode* root = new TreeNode(*v[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* n = q.front();
        q.pop();
        if (i < v.size() && v[i]) q.push(n->left = new TreeNode(*v[i]));
        ++i;
        if (i < v.size() && v[i]) q.push(n->right = new TreeNode(*v[i]));
        ++i;
    }
    return root;
}
void destroy(TreeNode* r) {
    if (!r) return;
    destroy(r->left), destroy(r->right);
    delete r;
}
TreeNode* find(TreeNode* r, int val) {
    if (!r || r->val == val) return r;
    if (auto* x = find(r->left, val)) return x;
    return find(r->right, val);
}
constexpr auto N = nullopt;

class Solution {
public:
    // TODO 1 (LC 104): Max Depth — 1 dòng đệ quy.
    int maxDepth(TreeNode* root) {
        // TODO
        return 0;
    }

    // TODO 2 (LC 102): Level Order Traversal — BFS.
    vector<vector<int>> levelOrder(TreeNode* root) {
        // TODO
        return {};
    }

    // TODO 3 (LC 98): Validate BST — cẩn thận node = INT_MIN / INT_MAX.
    bool isValidBST(TreeNode* root) {
        // TODO
        return false;
    }

    // TODO 4 (LC 236): Lowest Common Ancestor.
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        // TODO
        return nullptr;
    }

    // TODO 5 (LC 124): Binary Tree Maximum Path Sum — dùng lambda đệ quy capture biến best.
    int maxPathSum(TreeNode* root) {
        // TODO
        return 0;
    }

    // TODO 6 (LC 94): Inorder Traversal — ITERATIVE dùng stack<TreeNode*>.
    vector<int> inorderTraversal(TreeNode* root) {
        // TODO
        return {};
    }

    // TODO 7 (LC 105): Build Tree from Preorder & Inorder — unordered_map value->index.
    TreeNode* buildTree(const vector<int>& preorder, const vector<int>& inorder) {
        // TODO
        return nullptr;
    }
};

// TODO 8 (LC 297): Serialize / Deserialize. Định dạng tuỳ bạn, ví dụ preorder "1 2 # # 3 4 # # 5 # #".
class Codec {
public:
    string serialize(TreeNode* root) {
        // TODO: dùng ostringstream
        return "";
    }
    TreeNode* deserialize(const string& data) {
        // TODO: dùng istringstream
        return nullptr;
    }
};

int main() {
    Solution s;
    TreeNode* t = build({3, 9, 20, N, N, 15, 7});
    CHECK_EQ(s.maxDepth(t), 3);
    CHECK_EQ(s.levelOrder(t), vector<vector<int>>{{3}, {9, 20}, {15, 7}});
    CHECK_EQ(s.inorderTraversal(t), vector<int>{9, 3, 15, 20, 7});
    destroy(t);

    TreeNode* b1 = build({2, 1, 3});
    TreeNode* b2 = build({5, 1, 4, N, N, 3, 6});
    TreeNode* b3 = build({INT_MAX});
    TreeNode* b4 = build({INT_MIN, N, INT_MAX});
    CHECK(s.isValidBST(b1));
    CHECK(!s.isValidBST(b2));
    CHECK(s.isValidBST(b3));
    CHECK(s.isValidBST(b4));
    destroy(b1), destroy(b2), destroy(b3), destroy(b4);

    TreeNode* l = build({3, 5, 1, 6, 2, 0, 8, N, N, 7, 4});
    TreeNode* lca = s.lowestCommonAncestor(l, find(l, 5), find(l, 4));
    CHECK(lca && lca->val == 5);
    lca = s.lowestCommonAncestor(l, find(l, 5), find(l, 1));
    CHECK(lca && lca->val == 3);
    destroy(l);

    TreeNode* m = build({-10, 9, 20, N, N, 15, 7});
    CHECK_EQ(s.maxPathSum(m), 42);
    destroy(m);
    TreeNode* neg = build({-3});
    CHECK_EQ(s.maxPathSum(neg), -3);
    destroy(neg);

    TreeNode* bt = s.buildTree({3, 9, 20, 15, 7}, {9, 3, 15, 20, 7});
    CHECK_EQ(s.levelOrder(bt), vector<vector<int>>{{3}, {9, 20}, {15, 7}});
    destroy(bt);

    Codec codec;
    TreeNode* orig = build({1, 2, 3, N, N, 4, 5, -6});
    TreeNode* copy = codec.deserialize(codec.serialize(orig));
    CHECK_EQ(s.levelOrder(copy), vector<vector<int>>{{1}, {2, 3}, {4, 5}, {-6}});
    CHECK(codec.deserialize(codec.serialize(nullptr)) == nullptr);
    destroy(orig), destroy(copy);

    return tst::summary();
}
