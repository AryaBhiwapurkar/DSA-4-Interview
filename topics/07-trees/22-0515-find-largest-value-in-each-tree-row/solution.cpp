/*
 * 0515. Find Largest Value in Each Tree Row  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/find-largest-value-in-each-tree-row/
 *
 * Problem: Return the largest value on each level, top to bottom.
 *
 * Examples:
 *   [1,3,2,5,3,null,9]   -> [1,3,9]
 *   [1,2,3]              -> [1,3]
 *   []                   -> []
 *   [-1,-5,-3]           -> [-1,-3]
 *   [0,-2147483648]      -> [0,-2147483648]
 *
 * Approaches:
 *   1. DFS with depth                O(n) time, O(h) space
 *   2. BFS with a per-level max  ⭐  O(n) time, O(w) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: DFS with Depth ----------
void dfs(TreeNode* n, size_t depth, vector<int>& res) {
    if (!n) return;
    if (depth == res.size()) res.push_back(n->val);   // first node at this depth
    else res[depth] = max(res[depth], n->val);
    dfs(n->left, depth + 1, res);
    dfs(n->right, depth + 1, res);
}

vector<int> largestValuesDfs(TreeNode* root) {
    vector<int> res;
    dfs(root, 0, res);
    return res;
}

// ---------- Approach 2: BFS with a Per-level Max ⭐ ----------
vector<int> largestValues(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int best = q.front()->val;             // not 0: values can be negative
        for (int sz = q.size(); sz > 0; sz--) {
            TreeNode* n = q.front();
            q.pop();
            best = max(best, n->val);
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
        }
        res.push_back(best);
    }
    return res;
}

// ---------- Driver ----------
const int null = INT_MIN + 1;              // INT_MIN itself is a valid value in this problem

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

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<vector<int>> tests = {{1, 3, 2, 5, 3, null, 9}, {1, 2, 3}, {}, {-1, -5, -3}, {0, INT_MIN}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "dfs: " << str(largestValuesDfs(root)) << "\n";
        cout << "bfs: " << str(largestValues(root)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Seed the max from q.front()->val so no sentinel can collide with real data.
 * - The null marker here is INT_MIN + 1 because INT_MIN is a legal node value.
 * - depth == res.size() means "first node seen at this depth".
 */
