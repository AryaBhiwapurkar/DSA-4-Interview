/*
 * 0111. Minimum Depth of Binary Tree  |  Easy  |  Trees
 * Link: https://leetcode.com/problems/minimum-depth-of-binary-tree/
 *
 * Problem: Number of nodes on the shortest root-to-leaf path (0 if empty).
 *
 * Examples:
 *   [3,9,20,null,null,15,7]           -> 2
 *   [2,null,3,null,4,null,5,null,6]   -> 5
 *   []                                -> 0
 *   [1,2]                             -> 2   (root has one child: not a leaf)
 *   [1]                               -> 1
 *   [1,2,3,4,null,null,5,6]           -> 3
 *
 * Approaches:
 *   1. Recursive DFS                O(n) time, O(h) space
 *   2. BFS with early exit  ⭐      O(n) worst, O(w) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Recursive DFS ----------
int minDepthDfs(TreeNode* n) {
    if (!n) return 0;
    if (!n->left) return 1 + minDepthDfs(n->right);   // missing side is not a leaf
    if (!n->right) return 1 + minDepthDfs(n->left);
    return 1 + min(minDepthDfs(n->left), minDepthDfs(n->right));
}

// ---------- Approach 2: BFS with Early Exit ⭐ ----------
int minDepth(TreeNode* root) {
    if (!root) return 0;
    queue<TreeNode*> q;
    q.push(root);
    for (int depth = 1;; depth++) {
        for (int sz = q.size(); sz > 0; sz--) {  // one full level
            TreeNode* n = q.front();
            q.pop();
            if (!n->left && !n->right) return depth;   // first leaf is the shallowest
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
        }
    }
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
    vector<vector<int>> tests = {{3, 9, 20, null, null, 15, 7}, {2, null, 3, null, 4, null, 5, null, 6},
                                 {}, {1, 2}, {1}, {1, 2, 3, 4, null, null, 5, 6}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "dfs: " << minDepthDfs(root) << "\n";
        cout << "bfs: " << minDepth(root) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - for (int sz = q.size(); sz > 0; sz--) processes exactly one level.
 * - for (int depth = 1;; depth++) has no condition; the leaf check always returns.
 * - Check !n->left before !n->right so a one-child node recurses into the real child.
 */
