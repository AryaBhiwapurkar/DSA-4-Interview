/*
 * 0099. Recover Binary Search Tree  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/recover-binary-search-tree/
 *
 * Problem: Two node values of a BST were swapped; fix the tree in place.
 *
 * Examples:
 *   [1,3,null,null,2]   -> [3,1,null,null,2]
 *   [3,1,4,null,null,2] -> [2,1,4,null,null,3]
 *   [2,3,1]             -> [2,1,3]
 *   [1,2]               -> [2,1]
 *
 * Approaches:
 *   1. Inorder to array, sort, write back   O(n log n) time, O(n) space
 *   2. Inorder with prev  ⭐                O(n) time, O(h) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Inorder to Array, Sort, Write Back ----------
void collect(TreeNode* n, vector<TreeNode*>& nodes) {
    if (!n) return;
    collect(n->left, nodes);
    nodes.push_back(n);
    collect(n->right, nodes);
}

void recoverTreeSort(TreeNode* root) {
    vector<TreeNode*> nodes;
    collect(root, nodes);
    vector<int> vals;
    for (auto* n : nodes) vals.push_back(n->val);
    sort(vals.begin(), vals.end());
    for (size_t i = 0; i < nodes.size(); i++) nodes[i]->val = vals[i];   // sorted values back in inorder slots
}

// ---------- Approach 2: Inorder with Prev ⭐ ----------
void walk(TreeNode* n, TreeNode*& prev, TreeNode*& first, TreeNode*& second) {
    if (!n) return;
    walk(n->left, prev, first, second);
    if (prev && prev->val > n->val) {          // a descent in the inorder sequence
        if (!first) first = prev;              // first descent: the bigger value is wrong
        second = n;                            // last descent: the smaller value is wrong
    }
    prev = n;
    walk(n->right, prev, first, second);
}

void recoverTree(TreeNode* root) {
    TreeNode *prev = nullptr, *first = nullptr, *second = nullptr;
    walk(root, prev, first, second);
    swap(first->val, second->val);
}

// ---------- Driver ----------
const int null = INT_MIN;

TreeNode* build(const vector<int>& v) {        // LeetCode level order
    if (v.empty() || v[0] == null) return nullptr;
    TreeNode* root = new TreeNode(v[0]);
    queue<TreeNode*> q;
    q.push(root);
    for (size_t i = 1; i < v.size(); i += 2) {
        TreeNode* n = q.front();
        q.pop();
        if (v[i] != null) q.push(n->left = new TreeNode(v[i]));
        if (i + 1 < v.size() && v[i + 1] != null) q.push(n->right = new TreeNode(v[i + 1]));
    }
    return root;
}

string serialize(TreeNode* root) {             // level order, trailing nulls trimmed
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
    vector<vector<int>> tests = {{1, 3, null, null, 2}, {3, 1, 4, null, null, 2}, {2, 3, 1}, {1, 2}};
    for (auto& v : tests) {                    // both mutate: fresh tree each
        TreeNode* a = build(v);
        recoverTreeSort(a);
        cout << "sort: " << serialize(a) << "\n";
        TreeNode* b = build(v);
        recoverTree(b);
        cout << "prev: " << serialize(b) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - TreeNode*& passes a pointer by reference so recursive calls can update it.
 * - swap(first->val, second->val) swaps values, leaving the structure untouched.
 * - TreeNode *prev = nullptr, *first = nullptr; needs a * on every name.
 */
