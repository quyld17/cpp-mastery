// =====================================================================================
// Phase 3 - Bài 01: Linked List — raw pointer theo kiểu LeetCode
// Chạy: ./run.sh phase3-leetcode/01_linked_list.cpp
// -------------------------------------------------------------------------------------
// LeetCode dùng raw pointer `ListNode*` và KHÔNG bắt bạn delete. Ở đây ta dùng helper
// build()/destroy() để ASan không báo lỗi. Thói quen tốt:
//   - Dummy node trên STACK: `ListNode dummy(0); ListNode* tail = &dummy;` -> không cần new/delete.
//   - p->next thay vì p.next; nullptr thay vì null.
//   - Khi xoá node khỏi list mà bạn sở hữu: delete node (LeetCode thì kệ cũng được).
// =====================================================================================
#include <bits/stdc++.h>
#include "test.h"
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* n) : val(x), next(n) {}
};

// ---- helpers (đã viết sẵn) ----
ListNode* build(const vector<int>& v) {
    ListNode dummy;
    ListNode* t = &dummy;
    for (int x : v) t = t->next = new ListNode(x);
    return dummy.next;
}
vector<int> to_vec(ListNode* h) {
    vector<int> out;
    for (; h; h = h->next) out.push_back(h->val);
    return out;
}
void destroy(ListNode* h) {
    while (h) {
        ListNode* n = h->next;
        delete h;
        h = n;
    }
}

class Solution {
public:
    // TODO 1 (LC 206): Reverse Linked List — làm cả iterative và recursive.
    ListNode* reverseList(ListNode* head) {
        // TODO
        return head;
    }

    // TODO 2 (LC 21): Merge Two Sorted Lists — dùng dummy node trên stack.
    ListNode* mergeTwoLists(ListNode* a, ListNode* b) {
        // TODO
        return nullptr;
    }

    // TODO 3 (LC 19): Remove Nth Node From End. NHỚ delete node bị xoá (test chạy với ASan,
    //         nếu bạn không delete thì chỉ leak; nếu delete rồi còn truy cập -> ASan báo).
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        // TODO
        return head;
    }

    // TODO 4 (LC 141): Linked List Cycle — Floyd.
    bool hasCycle(ListNode* head) {
        // TODO
        return false;
    }

    // TODO 5 (LC 143): Reorder List — L0 Ln L1 Ln-1 ...
    void reorderList(ListNode* head) {
        // TODO
    }

    // TODO 6 (LC 2): Add Two Numbers — trả về list MỚI (cấp phát bằng new).
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        // TODO
        return nullptr;
    }

    // TODO 7 (LC 25): Reverse Nodes in k-Group.
    ListNode* reverseKGroup(ListNode* head, int k) {
        // TODO
        return head;
    }
};

int main() {
    Solution s;
    {
        ListNode* h = s.reverseList(build({1, 2, 3, 4, 5}));
        CHECK_EQ(to_vec(h), vector<int>{5, 4, 3, 2, 1});
        destroy(h);
        CHECK(s.reverseList(nullptr) == nullptr);
    }
    {
        ListNode* h = s.mergeTwoLists(build({1, 2, 4}), build({1, 3, 4}));
        CHECK_EQ(to_vec(h), vector<int>{1, 1, 2, 3, 4, 4});
        destroy(h);
    }
    {
        ListNode* h = s.removeNthFromEnd(build({1, 2, 3, 4, 5}), 2);
        CHECK_EQ(to_vec(h), vector<int>{1, 2, 3, 5});
        destroy(h);
        ListNode* one = s.removeNthFromEnd(build({1}), 1);
        CHECK(one == nullptr);
        destroy(one);
    }
    {
        ListNode* h = build({3, 2, 0, -4});
        CHECK(!s.hasCycle(h));
        ListNode* tail = h;
        while (tail->next) tail = tail->next;
        tail->next = h->next;  // tạo cycle
        CHECK(s.hasCycle(h));
        tail->next = nullptr;  // gỡ cycle để destroy được
        destroy(h);
    }
    {
        ListNode* h = build({1, 2, 3, 4, 5});
        s.reorderList(h);
        CHECK_EQ(to_vec(h), vector<int>{1, 5, 2, 4, 3});
        destroy(h);
    }
    {
        ListNode *a = build({9, 9, 9}), *b = build({1});
        ListNode* h = s.addTwoNumbers(a, b);
        CHECK_EQ(to_vec(h), vector<int>{0, 0, 0, 1});
        destroy(a), destroy(b), destroy(h);
    }
    {
        ListNode* h = s.reverseKGroup(build({1, 2, 3, 4, 5}), 2);
        CHECK_EQ(to_vec(h), vector<int>{2, 1, 4, 3, 5});
        destroy(h);
    }
    return tst::summary();
}
