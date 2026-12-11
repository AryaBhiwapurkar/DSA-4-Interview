/*
 * 0549. Binary Tree Longest Consecutive Sequence II  |  Medium  |  Trees  (Premium)
 * Link: https://leetcode.com/problems/binary-tree-longest-consecutive-sequence-ii/
 *
 * Problem: Longest path (may bend at one node) whose values step by exactly +1 or -1.
 *
 * Examples:
 *   [1,2,3]     -> 2
 *   [2,1,3]     -> 3
 *   [1,2,0,3]   -> 4
 *   [1]         -> 1
 *
 * Approaches:
 *   1. Recompute runs per node              O(n*h) time, O(h) space
 *   2. Postorder returning (inc, dec)  ⭐   O(n) time, O(h) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Recompute Runs per Node ----------
int run(TreeNode* n, int step) {               // longest downward run with values n, n+step, ...
    int best = 1;
    for (TreeNode* c : {n->left, n->right})
        if (c && c->val == n->val + step) best = max(best, 1 + run(c, step));
    return best;
}

int longestConsecutiveBrute(TreeNode* root) {
    if (!root) return 0;
    int here = run(root, 1) + run(root, -1) - 1;
    return max({here, longestConsecutiveBrute(root->left), longestConsecutiveBrute(root->right)});
}

// ---------- Approach 2: Postorder Returning (Inc, Dec) ⭐ ----------
pair<int, int> go(TreeNode* n, int& best) {
    if (!n) return {0, 0};
    int inc = 1, dec = 1;
    for (TreeNode* c : {n->left, n->right}) {
        if (!c) continue;
        auto [ci, cd] = go(c, best);
        if (c->val == n->val + 1) inc = max(inc, ci + 1);
        if (c->val == n->val - 1) dec = max(dec, cd + 1);
    }
    best = max(best, inc + dec - 1);           // decreasing side + node + increasing side
    return {inc, dec};
}

int longestConsecutive(TreeNode* root) {
    int best = 0;
    go(root, best);
    return best;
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

int main() {
    vector<vector<int>> tests = {{1, 2, 3}, {2, 1, 3}, {1, 2, 0, 3}, {1}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "brute    : " << longestConsecutiveBrute(root) << "\n";
        cout << "postorder: " << longestConsecutive(root) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - for (TreeNode* c : {n->left, n->right}) loops over both children via an initializer_list.
 * - max({a, b, c}) takes the max of several values at once.
 * - int& best threads one global answer through the recursion.
 */
