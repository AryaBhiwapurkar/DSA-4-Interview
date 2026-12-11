/*
 * 0107. Binary Tree Level Order Traversal II  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/binary-tree-level-order-traversal-ii/
 *
 * Problem: Level-order values from the bottom level up, each level left to right.
 *
 * Examples:
 *   [3,9,20,null,null,15,7]   -> [[15,7],[9,20],[3]]
 *   [1]                       -> [[1]]
 *   []                        -> []
 *   [1,2,null,3,null,4]       -> [[4],[3],[2],[1]]
 *   [1,2,3,4,5,6,7]           -> [[4,5,6,7],[2,3],[1]]
 *
 * Approaches:
 *   1. DFS by depth, then reverse   O(n) time, O(h) space
 *   2. BFS, then reverse  ⭐         O(n) time, O(w) extra space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: DFS by Depth, then Reverse ----------
void dfs(TreeNode* n, size_t depth, vector<vector<int>>& levels) {
    if (!n) return;
    if (depth == levels.size()) levels.push_back({});   // first visit to this depth
    levels[depth].push_back(n->val);
    dfs(n->left, depth + 1, levels);           // left first keeps each level in order
    dfs(n->right, depth + 1, levels);
}

vector<vector<int>> levelOrderBottomDfs(TreeNode* root) {
    vector<vector<int>> levels;
    dfs(root, 0, levels);
    reverse(levels.begin(), levels.end());
    return levels;
}

// ---------- Approach 2: BFS, then Reverse ⭐ ----------
vector<vector<int>> levelOrderBottom(TreeNode* root) {
    vector<vector<int>> res;
    if (!root) return res;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        res.push_back({});
        for (int sz = q.size(); sz > 0; sz--) {
            TreeNode* n = q.front();
            q.pop();
            res.back().push_back(n->val);
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
        }
    }
    reverse(res.begin(), res.end());           // flip only the order of levels
    return res;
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

string str(const vector<vector<int>>& vv) {
    string s = "[";
    for (size_t i = 0; i < vv.size(); i++) {
        s += i ? ",[" : "[";
        for (size_t j = 0; j < vv[i].size(); j++) s += (j ? "," : "") + to_string(vv[i][j]);
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<vector<int>> tests = {{3, 9, 20, null, null, 15, 7}, {1}, {}, {1, 2, null, 3, null, 4}, {1, 2, 3, 4, 5, 6, 7}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "dfs: " << str(levelOrderBottomDfs(root)) << "\n";
        cout << "bfs: " << str(levelOrderBottom(root)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - reverse(v.begin(), v.end()) on vector<vector<int>> swaps whole rows cheaply (moves).
 * - res.push_back({}) then res.back().push_back(x) builds a level in place.
 * - depth == levels.size() detects the first node seen at a new depth.
 */
