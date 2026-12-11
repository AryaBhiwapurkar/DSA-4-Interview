/*
 * 1382. Balance a Binary Search Tree  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/balance-a-binary-search-tree/
 *
 * Problem: Return a height-balanced BST with the same values (any valid one).
 *          Here: lower middle (l + r) / 2 as root.
 *
 * Examples:
 *   [1,null,2,null,3,null,4]   -> [2,1,3,null,null,null,4]
 *   [2,1,3]                    -> [2,1,3]
 *   [1]                        -> [1]
 *   [3,2,null,1]               -> [2,1,3]
 *
 * Approaches:
 *   1. Inorder values + new nodes   O(n) time, O(n) space
 *   2. Inorder nodes + relink  ⭐   O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Inorder Values + New Nodes ----------
void inorderVals(TreeNode* n, vector<int>& v) {
    if (!n) return;
    inorderVals(n->left, v);
    v.push_back(n->val);
    inorderVals(n->right, v);
}

TreeNode* buildVals(const vector<int>& v, int l, int r) {
    if (l > r) return nullptr;
    int m = (l + r) / 2;
    return new TreeNode(v[m], buildVals(v, l, m - 1), buildVals(v, m + 1, r));
}

TreeNode* balanceBSTNew(TreeNode* root) {
    vector<int> v;
    inorderVals(root, v);
    return buildVals(v, 0, (int)v.size() - 1);
}

// ---------- Approach 2: Inorder Nodes + Relink ⭐ ----------
void inorderNodes(TreeNode* root, vector<TreeNode*>& out) {   // iterative: safe on long chains
    stack<TreeNode*> st;
    TreeNode* cur = root;
    while (cur || !st.empty()) {
        while (cur) { st.push(cur); cur = cur->left; }
        cur = st.top();
        st.pop();
        out.push_back(cur);
        cur = cur->right;
    }
}

TreeNode* relink(vector<TreeNode*>& nodes, int l, int r) {
    if (l > r) return nullptr;
    int m = (l + r) / 2;
    TreeNode* n = nodes[m];
    n->left = relink(nodes, l, m - 1);         // always overwrite both children
    n->right = relink(nodes, m + 1, r);
    return n;
}

TreeNode* balanceBST(TreeNode* root) {
    vector<TreeNode*> nodes;
    inorderNodes(root, nodes);
    return relink(nodes, 0, (int)nodes.size() - 1);
}

// ---------- Driver ----------
const int null = INT_MIN;                  // marks a missing node in level-order input

TreeNode* build(const vector<int>& v) {    // LeetCode level order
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
    vector<vector<int>> tests = {{1, null, 2, null, 3, null, 4}, {2, 1, 3}, {1}, {3, 2, null, 1}};
    for (auto& v : tests) {
        cout << "newNodes: " << serialize(balanceBSTNew(build(v))) << "\n";
        cout << "relink  : " << serialize(balanceBST(build(v))) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - new TreeNode(v[m], left, right) builds a node and its children in one expression.
 * - Iterative inorder: push the left spine, pop, then move to the right child.
 * - vector<TreeNode*> stores pointers, so relinking reuses the original nodes.
 */
