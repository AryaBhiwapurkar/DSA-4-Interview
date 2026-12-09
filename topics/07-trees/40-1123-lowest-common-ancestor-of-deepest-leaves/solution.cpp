/*
 * 1123. Lowest Common Ancestor of Deepest Leaves  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/lowest-common-ancestor-of-deepest-leaves/
 *
 * Problem: Return the LCA of all the deepest leaves (printed as its subtree).
 *
 * Examples:
 *   [3,5,1,6,2,0,8,null,null,7,4]  -> [2,7,4]
 *   [1]                            -> [1]
 *   [0,1,3,null,2]                 -> [2]
 *   [1,2,3]                        -> [1,2,3]
 *   [1,2,null,3,4]                 -> [2,3,4]
 *
 * Approaches:
 *   1. Walk down, recomputing heights   O(n*h) time, O(h) space
 *   2. Postorder (height, lca)  ⭐      O(n) time, O(h) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Walk Down, Recomputing Heights ----------
int height(TreeNode* n) { return n ? 1 + max(height(n->left), height(n->right)) : 0; }

TreeNode* lcaDeepestLeavesWalk(TreeNode* root) {
    while (true) {
        int hl = height(root->left), hr = height(root->right);
        if (hl == hr) return root;                 // deepest leaves on both sides (or a leaf)
        root = hl > hr ? root->left : root->right;
    }
}

// ---------- Approach 2: Postorder (height, lca) ⭐ ----------
pair<int, TreeNode*> dfs(TreeNode* n) {
    if (!n) return {0, nullptr};
    auto [hl, l] = dfs(n->left);
    auto [hr, r] = dfs(n->right);
    if (hl > hr) return {hl + 1, l};               // all deepest leaves on the left
    if (hr > hl) return {hr + 1, r};
    return {hl + 1, n};                            // tie: this node joins them
}

TreeNode* lcaDeepestLeaves(TreeNode* root) { return dfs(root).second; }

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
    vector<vector<int>> tests = {{3, 5, 1, 6, 2, 0, 8, null, null, 7, 4}, {1}, {0, 1, 3, null, 2}, {1, 2, 3},
                                 {1, 2, null, 3, 4}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "walk     : " << serialize(lcaDeepestLeavesWalk(root)) << "\n";
        cout << "postorder: " << serialize(lcaDeepestLeaves(root)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - pair<int, TreeNode*> returns two values from one recursive call.
 * - auto [hl, l] = dfs(...); unpacks the pair (by value, so no dangling refs).
 * - dfs(root).second picks the node out of the final pair.
 */
