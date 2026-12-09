/*
 * 0257. Binary Tree Paths  |  Easy  |  Trees
 * Link: https://leetcode.com/problems/binary-tree-paths/
 *
 * Problem: Return every root-to-leaf path as "v1->v2->...".
 *
 * Examples:
 *   [1,2,3,null,5]      -> ["1->2->5","1->3"]
 *   [1]                 -> ["1"]
 *   [1,2,3,4,5,6,7]     -> ["1->2->4","1->2->5","1->3->6","1->3->7"]
 *   [-1,null,-2]        -> ["-1->-2"]
 *
 * Approaches:
 *   1. Iterative DFS with path strings   O(n h) time, O(n h) space
 *   2. Backtracking DFS  ⭐              O(n h) time, O(h) extra space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Iterative DFS with Path Strings ----------
vector<string> binaryTreePathsIterative(TreeNode* root) {
    vector<string> res;
    vector<pair<TreeNode*, string>> st = {{root, to_string(root->val)}};
    while (!st.empty()) {
        auto [n, s] = st.back();
        st.pop_back();
        if (!n->left && !n->right) res.push_back(s);
        for (TreeNode* c : {n->right, n->left})   // right first so left pops first
            if (c) st.push_back({c, s + "->" + to_string(c->val)});
    }
    return res;
}

// ---------- Approach 2: Backtracking DFS ⭐ ----------
void dfs(TreeNode* n, vector<int>& path, vector<string>& res) {
    path.push_back(n->val);
    if (!n->left && !n->right) {               // join only at a leaf
        string s;
        for (size_t i = 0; i < path.size(); i++) s += (i ? "->" : "") + to_string(path[i]);
        res.push_back(s);
    }
    if (n->left) dfs(n->left, path, res);
    if (n->right) dfs(n->right, path, res);
    path.pop_back();
}

vector<string> binaryTreePaths(TreeNode* root) {
    vector<string> res;
    vector<int> path;
    dfs(root, path, res);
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

string str(const vector<string>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? ",\"" : "\"") + v[i] + "\"";
    return s + "]";
}

int main() {
    vector<vector<int>> tests = {{1, 2, 3, null, 5}, {1}, {1, 2, 3, 4, 5, 6, 7}, {-1, null, -2}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "iterative   : " << str(binaryTreePathsIterative(root)) << "\n";
        cout << "backtracking: " << str(binaryTreePaths(root)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - (i ? "->" : "") + to_string(x): const char* + std::string yields a std::string.
 * - to_string handles negative ints ("-1").
 * - Recursing only into non-null children lets dfs assume n != nullptr.
 */
