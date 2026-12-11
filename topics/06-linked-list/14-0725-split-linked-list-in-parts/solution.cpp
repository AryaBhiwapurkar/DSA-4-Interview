/*
 * 0725. Split Linked List in Parts  |  Medium  |  Linked List
 * Link: https://leetcode.com/problems/split-linked-list-in-parts/
 *
 * Problem: Split a list into k consecutive parts, sizes differing by at most 1,
 *          earlier parts not smaller. Empty parts are null.
 *
 * Examples:
 *   [1,2,3], k=5                  -> [[1],[2],[3],[],[]]
 *   [1,2,3,4,5,6,7,8,9,10], k=3   -> [[1,2,3,4],[5,6,7],[8,9,10]]
 *   [], k=2                       -> [[],[]]
 *   [1,2,3,4], k=3                -> [[1,2],[3],[4]]
 *
 * Approaches:
 *   1. Copy values, build new lists   O(n + k) time, O(n) space
 *   2. Count + cut in place  ⭐       O(n + k) time, O(1) extra   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x = 0, ListNode* n = nullptr) : val(x), next(n) {}
};

// ---------- Approach 1: Copy Values, Build New Lists ----------
vector<ListNode*> splitListToPartsCopy(ListNode* head, int k) {
    vector<int> vals;
    for (ListNode* p = head; p; p = p->next) vals.push_back(p->val);
    int n = vals.size(), base = n / k, extra = n % k, idx = 0;
    vector<ListNode*> parts(k, nullptr);
    for (int i = 0; i < k; i++) {
        ListNode dummy;
        ListNode* tail = &dummy;
        for (int j = 0; j < base + (i < extra); j++) tail = tail->next = new ListNode(vals[idx++]);
        parts[i] = dummy.next;
    }
    return parts;
}

// ---------- Approach 2: Count + Cut in Place ⭐ ----------
vector<ListNode*> splitListToParts(ListNode* head, int k) {
    int n = 0;
    for (ListNode* p = head; p; p = p->next) n++;
    int base = n / k, extra = n % k;        // first `extra` parts get one more node
    vector<ListNode*> parts(k, nullptr);
    ListNode* cur = head;
    for (int i = 0; i < k && cur; i++) {
        parts[i] = cur;
        int size = base + (i < extra);
        for (int j = 1; j < size; j++) cur = cur->next;   // move to this part's last node
        ListNode* nxt = cur->next;
        cur->next = nullptr;                 // cut
        cur = nxt;
    }
    return parts;
}

// ---------- Driver ----------
ListNode* build(const vector<int>& v) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int x : v) tail = tail->next = new ListNode(x);
    return dummy.next;
}

string str(const vector<ListNode*>& parts) {
    string s = "[";
    for (size_t i = 0; i < parts.size(); i++) {
        s += i ? ",[" : "[";
        for (ListNode* h = parts[i]; h; h = h->next) s += to_string(h->val) + (h->next ? "," : "");
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<pair<vector<int>, int>> tests = {{{1, 2, 3}, 5}, {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 3}, {{}, 2}, {{1, 2, 3, 4}, 3}};
    for (auto& [v, k] : tests) {
        cout << "copy: " << str(splitListToPartsCopy(build(v), k)) << "\n";
        cout << "cut : " << str(splitListToParts(build(v), k)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - base + (i < extra) adds 1 because a bool converts to 0/1.
 * - vector<ListNode*> parts(k, nullptr) pre-fills the empty parts.
 * - Save cur->next before cutting, or the rest of the list is lost.
 */
