/*
 * 0298. Binary Tree Longest Consecutive Sequence  |  Medium  |  Trees  (Premium)
 * Link: https://leetcode.com/problems/binary-tree-longest-consecutive-sequence/
 *
 * Problem: Longest downward parent->child path whose values increase by
 *          exactly 1 per step (length in nodes).
 *
 * Examples:
 *   [1,null,3,2,4,null,null,null,5]   -> 3
 *   [2,null,3,2,null,1]               -> 2
 *   [1]                               -> 1
 *   [1,2,3]                           -> 2
 *   [-1,0,null,1]                     -> 3
 *
 * Approaches:
 *   1. Top-down DFS  ⭐   O(n) time, O(h) space   <- go-to
 *   2. Bottom-up DFS      O(n) time, O(h) space
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Top-down DFS ⭐ ----------
void down(TreeNode* n, TreeNode* parent, int len, int& best) {
    if (!n) return;
    len = (parent && n->val == parent->val + 1) ? len + 1 : 1;   // extend or restart
    best = max(best, len);
    down(n->left, n, len, best);
    down(n->right, n, len, best);
}

int longestConsecutive(TreeNode* root) {
    int best = 0;
    down(root, nullptr, 0, best);
    return best;
}

// ---------- Approach 2: Bottom-up DFS ----------
int up(TreeNode* n, int& best) {               // longest run starting at n going down
    if (!n) return 0;
    int l = up(n->left, best), r = up(n->right, best);
    int run = 1;
    if (n->left && n->left->val == n->val + 1) run = max(run, l + 1);
    if (n->right && n->right->val == n->val + 1) run = max(run, r + 1);
    best = max(best, run);
    return run;
}

int longestConsecutiveBottomUp(TreeNode* root) {
    int best = 0;
    up(root, best);
    return best;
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

int main() {
    vector<vector<int>> tests = {{1, null, 3, 2, 4, null, null, null, 5}, {2, null, 3, 2, null, 1}, {1}, {1, 2, 3},
                                 {-1, 0, null, 1}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "topDown : " << longestConsecutive(root) << "\n";
        cout << "bottomUp: " << longestConsecutiveBottomUp(root) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Passing the parent pointer (nullptr at the root) avoids a fake sentinel value.
 * - int& best is shared by all recursive calls.
 * - val + 1 is safe: |val| <= 3*10^4, far from INT_MAX.
 */
