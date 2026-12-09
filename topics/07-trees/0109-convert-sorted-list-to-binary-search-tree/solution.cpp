/*
 * 0109. Convert Sorted List to Binary Search Tree  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/convert-sorted-list-to-binary-search-tree/
 *
 * Problem: Build a height-balanced BST from a sorted linked list.
 *          (All approaches use the upper middle, so they build the same tree.)
 *
 * Examples:
 *   [-10,-3,0,5,9]   -> [0,-3,9,-10,null,5]
 *   []               -> []
 *   [1]              -> [1]
 *   [1,2]            -> [2,1]
 *   [1,2,3,4]        -> [3,2,4,1]
 *
 * Approaches:
 *   1. Copy to an array, then LC 108             O(n) time, O(n) space
 *   2. Fast/slow middle each call                O(n log n) time, O(log n) space
 *   3. Inorder simulation  ⭐                    O(n) time, O(log n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x = 0, ListNode* n = nullptr) : val(x), next(n) {}
};

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Copy to an Array, then LC 108 ----------
TreeNode* fromArray(const vector<int>& a, int l, int r) {
    if (l > r) return nullptr;
    int mid = (l + r + 1) / 2;                 // upper middle
    return new TreeNode(a[mid], fromArray(a, l, mid - 1), fromArray(a, mid + 1, r));
}

TreeNode* sortedListToBSTArray(ListNode* head) {
    vector<int> a;
    for (; head; head = head->next) a.push_back(head->val);
    return fromArray(a, 0, (int)a.size() - 1);
}

// ---------- Approach 2: Fast/Slow Middle Each Call ----------
TreeNode* fromRange(ListNode* head, ListNode* tail) {   // builds [head, tail)
    if (head == tail) return nullptr;
    ListNode *slow = head, *fast = head;
    while (fast != tail && fast->next != tail) {   // slow ends on the upper middle
        slow = slow->next;
        fast = fast->next->next;
    }
    return new TreeNode(slow->val, fromRange(head, slow), fromRange(slow->next, tail));
}

TreeNode* sortedListToBSTMiddle(ListNode* head) { return fromRange(head, nullptr); }

// ---------- Approach 3: Inorder Simulation ⭐ ----------
TreeNode* inorderBuild(ListNode*& cur, int l, int r) {
    if (l > r) return nullptr;
    int mid = (l + r + 1) / 2;
    TreeNode* left = inorderBuild(cur, l, mid - 1);   // left subtree consumes first
    TreeNode* root = new TreeNode(cur->val, left);
    cur = cur->next;                                  // this list node is used up
    root->right = inorderBuild(cur, mid + 1, r);
    return root;
}

TreeNode* sortedListToBST(ListNode* head) {
    int n = 0;
    for (ListNode* p = head; p; p = p->next) n++;
    return inorderBuild(head, 0, n - 1);
}

// ---------- Driver ----------
ListNode* buildList(const vector<int>& v) {
    ListNode dummy;
    ListNode* t = &dummy;
    for (int x : v) t = t->next = new ListNode(x);
    return dummy.next;
}

string serialize(TreeNode* root) {         // level order, trailing nulls trimmed
    vector<string> out;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* n = q.front();
        q.pop();
        out.push_back(n ? to_string(n->val) : "null");
        if (n) { q.push(n->left); q.push(n->right); }
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s = "[";
    for (size_t i = 0; i < out.size(); i++) s += (i ? "," : "") + out[i];
    return s + "]";
}

int main() {
    vector<vector<int>> tests = {{-10, -3, 0, 5, 9}, {}, {1}, {1, 2}, {1, 2, 3, 4}};
    for (auto& v : tests) {
        ListNode* head = buildList(v);         // read-only approaches: share one list
        cout << "array  : " << serialize(sortedListToBSTArray(head)) << "\n";
        cout << "middle : " << serialize(sortedListToBSTMiddle(head)) << "\n";
        cout << "inorder: " << serialize(sortedListToBST(head)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - ListNode*& cur shares one advancing pointer across all recursive calls.
 * - (l + r + 1) / 2 is the upper middle; (l + r) / 2 the lower.
 * - Function arguments' evaluation order is unspecified, so the inorder version
 *   builds `left` in its own statement before reading cur->val.
 */
