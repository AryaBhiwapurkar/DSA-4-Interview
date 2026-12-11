/*
 * 1008. Construct Binary Search Tree from Preorder Traversal  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/construct-binary-search-tree-from-preorder-traversal/
 *
 * Problem: Rebuild a BST from its preorder traversal (distinct values).
 *
 * Examples:
 *   [8,5,1,7,10,12]   -> [8,5,10,1,7,null,12]
 *   [1,3]             -> [1,null,3]
 *   [3,1,2,5,4]       -> [3,1,5,null,2,4]
 *   [4,2]             -> [4,2]
 *
 * Approaches:
 *   1. Insert one by one              O(n*h) time (O(n^2) worst), O(h) space
 *   2. Upper-bound recursion  ⭐      O(n) time, O(h) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Insert One by One ----------
TreeNode* insert(TreeNode* root, int val) {
    if (!root) return new TreeNode(val);
    if (val < root->val) root->left = insert(root->left, val);
    else root->right = insert(root->right, val);
    return root;
}

TreeNode* bstFromPreorderInsert(const vector<int>& preorder) {
    TreeNode* root = nullptr;
    for (int v : preorder) root = insert(root, v);
    return root;
}

// ---------- Approach 2: Upper-Bound Recursion ⭐ ----------
TreeNode* build(const vector<int>& pre, size_t& i, long long bound) {
    if (i == pre.size() || pre[i] > bound) return nullptr;   // next value belongs higher up
    TreeNode* node = new TreeNode(pre[i++]);
    node->left = build(pre, i, node->val);     // left subtree: values below node
    node->right = build(pre, i, bound);        // right subtree: up to the parent's bound
    return node;
}

TreeNode* bstFromPreorder(const vector<int>& preorder) {
    size_t i = 0;
    return build(preorder, i, LLONG_MAX);
}

// ---------- Driver ----------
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
    vector<vector<int>> tests = {{8, 5, 1, 7, 10, 12}, {1, 3}, {3, 1, 2, 5, 4}, {4, 2}};
    for (auto& p : tests) {
        cout << "insert: " << serialize(bstFromPreorderInsert(p)) << "\n";
        cout << "bound : " << serialize(bstFromPreorder(p)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - size_t& i shares one index across all recursive calls.
 * - pre[i++] reads the value, then advances the index.
 * - LLONG_MAX as the root's bound avoids a special "no bound" case.
 */
