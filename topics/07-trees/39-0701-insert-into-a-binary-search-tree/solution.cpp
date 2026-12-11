/*
 * 0701. Insert into a Binary Search Tree  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/insert-into-a-binary-search-tree/
 *
 * Problem: Insert a new (absent) value into a BST and return the root.
 *
 * Examples:
 *   [4,2,7,1,3], 5                                   -> [4,2,7,1,3,5]
 *   [40,20,60,10,30,50,70], 25                       -> [40,20,60,10,30,50,70,null,null,25]
 *   [4,2,7,1,3,null,null,null,null,null,null], 5     -> [4,2,7,1,3,5]
 *   [], 5                                            -> [5]
 *
 * Approaches:
 *   1. Recursive                  O(h) time, O(h) space
 *   2. Iterative descent  ⭐      O(h) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Recursive ----------
TreeNode* insertIntoBSTRecursive(TreeNode* root, int val) {
    if (!root) return new TreeNode(val);
    if (val < root->val) root->left = insertIntoBSTRecursive(root->left, val);   // reassign the child
    else root->right = insertIntoBSTRecursive(root->right, val);
    return root;
}

// ---------- Approach 2: Iterative Descent ⭐ ----------
TreeNode* insertIntoBST(TreeNode* root, int val) {
    if (!root) return new TreeNode(val);
    TreeNode* cur = root;
    while (true) {
        TreeNode*& next = val < cur->val ? cur->left : cur->right;   // reference to the child slot
        if (!next) { next = new TreeNode(val); break; }
        cur = next;
    }
    return root;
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
    vector<pair<vector<int>, int>> tests = {{{4, 2, 7, 1, 3}, 5},
                                            {{40, 20, 60, 10, 30, 50, 70}, 25},
                                            {{4, 2, 7, 1, 3, null, null, null, null, null, null}, 5},
                                            {{}, 5}};
    for (auto& [v, x] : tests) {               // both mutate: fresh tree each
        cout << "recursive: " << serialize(insertIntoBSTRecursive(build(v), x)) << "\n";
        cout << "iterative: " << serialize(insertIntoBST(build(v), x)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - TreeNode*& next = cond ? a->left : a->right; binds a reference to the child slot itself.
 * - Assigning through that reference (next = new TreeNode(val)) links the node into the tree.
 * - An empty vector {} builds a null root via the v.empty() check.
 */
