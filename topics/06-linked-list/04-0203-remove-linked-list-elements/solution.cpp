/*
 * 0203. Remove Linked List Elements  |  Easy  |  Linked List
 * Link: https://leetcode.com/problems/remove-linked-list-elements/
 *
 * Problem: Remove every node whose value equals val; return the new head.
 *
 * Examples:
 *   [1,2,6,3,4,5,6], val=6   -> [1,2,3,4,5]
 *   [], val=1                -> []
 *   [7,7,7,7], val=7         -> []
 *   [1,7,7,2,7], val=7       -> [1,2]
 *
 * Approaches:
 *   1. Recursion                        O(n) time, O(n) space
 *   2. Dummy head + iterative scan  ⭐  O(n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x = 0, ListNode* n = nullptr) : val(x), next(n) {}
};

// ---------- Approach 1: Recursion ----------
ListNode* removeElementsRecursive(ListNode* head, int val) {
    if (!head) return nullptr;
    head->next = removeElementsRecursive(head->next, val);   // clean the tail first
    return head->val == val ? head->next : head;
}

// ---------- Approach 2: Dummy Head + Iterative Scan ⭐ ----------
ListNode* removeElements(ListNode* head, int val) {
    ListNode dummy(0, head);               // gives the head a predecessor
    ListNode* prev = &dummy;
    while (prev->next) {
        if (prev->next->val == val) prev->next = prev->next->next;   // don't advance: recheck new next
        else prev = prev->next;
    }
    return dummy.next;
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
    vector<pair<vector<int>, int>> tests = {{{1, 2, 6, 3, 4, 5, 6}, 6}, {{}, 1}, {{7, 7, 7, 7}, 7}, {{1, 7, 7, 2, 7}, 7}};
    for (auto& [v, val] : tests) {
        cout << "recursive: " << str(removeElementsRecursive(build(v), val)) << "\n";
        cout << "dummy    : " << str(removeElements(build(v), val)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - ListNode dummy(0, head); lives on the stack; return dummy.next, never &dummy.
 * - tail = tail->next = new ListNode(x) appends and advances in one line.
 * - Removed nodes leak here; in production code, delete them after unlinking.
 */
