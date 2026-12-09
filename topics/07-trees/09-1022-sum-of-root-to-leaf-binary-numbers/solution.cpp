/*
 * 1022. Sum of Root To Leaf Binary Numbers  |  Easy  |  Trees
 * Link: https://leetcode.com/problems/sum-of-root-to-leaf-binary-numbers/
 *
 * Problem: Each root-to-leaf path of 0/1 values is a binary number (MSB at
 *          the root); return their sum.
 *
 * Examples:
 *   [1,0,1,0,1,0,1]   -> 22
 *   [0]               -> 0
 *   [1,1]             -> 3
 *   [1,0,null,1]      -> 5
 *   [1]               -> 1
 *
 * Approaches:
 *   1. Iterative DFS with (node, value) pairs   O(n) time, O(h) space
 *   2. Recursive DFS  ⭐                        O(n) time, O(h) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Iterative DFS with (node, value) Pairs ----------
int sumRootToLeafIterative(TreeNode* root) {
    int total = 0;
    vector<pair<TreeNode*, int>> st = {{root, root->val}};
    while (!st.empty()) {
        auto [n, cur] = st.back();
        st.pop_back();
        if (!n->left && !n->right) total += cur;
        for (TreeNode* c : {n->left, n->right})
            if (c) st.push_back({c, (cur << 1) | c->val});
    }
    return total;
}

// ---------- Approach 2: Recursive DFS ⭐ ----------
int dfs(TreeNode* n, int cur) {
    if (!n) return 0;
    cur = (cur << 1) | n->val;                 // append one binary digit
    if (!n->left && !n->right) return cur;     // only leaves contribute
    return dfs(n->left, cur) + dfs(n->right, cur);
}

int sumRootToLeaf(TreeNode* root) { return dfs(root, 0); }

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

int main() {
    vector<vector<int>> tests = {{1, 0, 1, 0, 1, 0, 1}, {0}, {1, 1}, {1, 0, null, 1}, {1}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "iterative: " << sumRootToLeafIterative(root) << "\n";
        cout << "recursive: " << sumRootToLeaf(root) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - (cur << 1) | bit: parentheses needed, since + and | bind differently from <<.
 * - auto [n, cur] = st.back(); copies the pair before pop_back().
 * - Returning 0 for null lets a one-child node sum only its real side.
 */
