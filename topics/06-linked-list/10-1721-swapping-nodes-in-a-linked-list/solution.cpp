/*
 * 1721. Swapping Nodes in a Linked List  |  Medium  |  Linked List
 * Link: https://leetcode.com/problems/swapping-nodes-in-a-linked-list/
 *
 * Problem: Swap the values of the k-th node from the start and the k-th node
 *          from the end (1-indexed).
 *
 * Examples:
 *   [1,2,3,4,5], k=2               -> [1,4,3,2,5]
 *   [7,9,6,6,7,8,3,0,9,5], k=5     -> [7,9,6,6,8,7,3,0,9,5]
 *   [1], k=1                       -> [1]
 *   [1,2], k=1                     -> [2,1]
 *   [1,2,3], k=2                   -> [1,2,3]
 *
 * Approaches:
 *   1. Count length, then walk twice   O(n) time, O(1) space
 *   2. One pass with a gap pointer ⭐  O(n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x = 0, ListNode* n = nullptr) : val(x), next(n) {}
};

// ---------- Approach 1: Count Length, Then Walk Twice ----------
ListNode* swapNodesTwoPass(ListNode* head, int k) {
    int n = 0;
    for (ListNode* p = head; p; p = p->next) n++;
    ListNode *a = head, *b = head;
    for (int i = 1; i < k; i++) a = a->next;
    for (int i = 1; i < n - k + 1; i++) b = b->next;   // k-th from end = (n-k+1)-th from start
    swap(a->val, b->val);
    return head;
}

// ---------- Approach 2: One Pass with a Gap Pointer ⭐ ----------
ListNode* swapNodes(ListNode* head, int k) {
    ListNode* front = head;
    for (int i = 1; i < k; i++) front = front->next;   // node k from the start
    ListNode *first = front, *back = head;
    while (front->next) {                  // keep the k-1 gap until front is the last node
        front = front->next;
        back = back->next;
    }
    swap(first->val, back->val);
    return head;
}

// ---------- Driver ----------
ListNode* build(const vector<int>& v) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int x : v) tail = tail->next = new ListNode(x);
    return dummy.next;
}

string str(ListNode* h) {
    string s = "[";
    for (; h; h = h->next) s += to_string(h->val) + (h->next ? "," : "");
    return s + "]";
}

int main() {
    vector<pair<vector<int>, int>> tests = {{{1, 2, 3, 4, 5}, 2}, {{7, 9, 6, 6, 7, 8, 3, 0, 9, 5}, 5}, {{1}, 1}, {{1, 2}, 1}, {{1, 2, 3}, 2}};
    for (auto& [v, k] : tests) {
        cout << "twoPass: " << str(swapNodesTwoPass(build(v), k)) << "\n";
        cout << "gap    : " << str(swapNodes(build(v), k)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - swap(a->val, b->val) swaps the two ints through the pointers.
 * - ListNode *a = head, *b = head; needs a * on each name.
 * - Loops from i = 1 to < k take k-1 steps, landing on node k (1-indexed).
 */
