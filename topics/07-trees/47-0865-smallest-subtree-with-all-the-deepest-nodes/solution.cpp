/*
 * 0865. Smallest Subtree with all the Deepest Nodes  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/smallest-subtree-with-all-the-deepest-nodes/
 *
 * Problem: Root of the smallest subtree containing all deepest nodes (= LCA of the deepest nodes).
 *
 * Examples:
 *   [3,5,1,6,2,0,8,null,null,7,4]   -> [2,7,4]
 *   [1]                             -> [1]
 *   [0,1,3,null,2]                  -> [2]
 *   [1,2,3]                         -> [1,2,3]
 *
 * Approaches:
 *   1. Two passes (depth map + LCA)          O(n) time, O(n) space
 *   2. Postorder returning (height, node) ⭐ O(n) time, O(h) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Two Passes (Depth Map + LCA) ----------
void depths(TreeNode* n, int d, unordered_map<TreeNode*, int>& depth, int& maxD) {
    if (!n) return;
    depth[n] = d;
    maxD = max(maxD, d);
    depths(n->left, d + 1, depth, maxD);
    depths(n->right, d + 1, depth, maxD);
}

TreeNode* lca(TreeNode* n, unordered_map<TreeNode*, int>& depth, int maxD) {
    if (!n || depth[n] == maxD) return n;      // a deepest node answers for itself
    TreeNode* l = lca(n->left, depth, maxD);
    TreeNode* r = lca(n->right, depth, maxD);
    if (l && r) return n;                      // deepest nodes on both sides
    return l ? l : r;
}

TreeNode* subtreeWithAllDeepestTwoPass(TreeNode* root) {
    unordered_map<TreeNode*, int> depth;
    int maxD = 0;
    depths(root, 0, depth, maxD);
    return lca(root, depth, maxD);
}

// ---------- Approach 2: Postorder Returning (Height, Node) ⭐ ----------
pair<int, TreeNode*> go(TreeNode* n) {
    if (!n) return {0, nullptr};
    auto [lh, lc] = go(n->left);
    auto [rh, rc] = go(n->right);
    if (lh == rh) return {lh + 1, n};          // both sides reach the deepest level
    return lh > rh ? make_pair(lh + 1, lc) : make_pair(rh + 1, rc);
}

TreeNode* subtreeWithAllDeepest(TreeNode* root) { return go(root).second; }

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
    vector<vector<int>> tests = {{3, 5, 1, 6, 2, 0, 8, null, null, 7, 4}, {1}, {0, 1, 3, null, 2}, {1, 2, 3}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "twoPass  : " << serialize(subtreeWithAllDeepestTwoPass(root)) << "\n";
        cout << "postorder: " << serialize(subtreeWithAllDeepest(root)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - auto [lh, lc] = go(...) unpacks the returned pair with structured bindings.
 * - The ternary needs both branches of the same type, hence make_pair on each side.
 * - unordered_map<TreeNode*, int> keys nodes by pointer identity.
 */
