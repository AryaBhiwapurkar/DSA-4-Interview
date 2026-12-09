/*
 * 0113. Path Sum II  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/path-sum-ii/
 *
 * Problem: Return every root-to-leaf path whose values sum to targetSum.
 *
 * Examples:
 *   [5,4,8,11,null,13,4,7,2,null,null,5,1], 22  -> [[5,4,11,2],[5,8,4,5]]
 *   [1,2,3], 5                                  -> []
 *   [1,2], 0                                    -> []
 *   [-2,null,-3], -5                            -> [[-2,-3]]
 *   [1,2,3,null,4], 7                           -> [[1,2,4]]
 *   [], 0                                       -> []
 *
 * Approaches:
 *   1. Iterative DFS with path copies   O(n h) time, O(n h) space
 *   2. Backtracking DFS  ⭐             O(n h) time, O(h) extra space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Iterative DFS with Path Copies ----------
vector<vector<int>> pathSumIterative(TreeNode* root, int target) {
    vector<vector<int>> res;
    if (!root) return res;
    vector<tuple<TreeNode*, vector<int>, int>> st = {{root, {root->val}, root->val}};
    while (!st.empty()) {
        auto [n, path, sum] = st.back();       // copy out before popping
        st.pop_back();
        if (!n->left && !n->right && sum == target) res.push_back(path);
        for (TreeNode* c : {n->right, n->left})  // right first so left pops first
            if (c) {
                auto p = path;
                p.push_back(c->val);
                st.push_back({c, p, sum + c->val});
            }
    }
    return res;
}

// ---------- Approach 2: Backtracking DFS ⭐ ----------
void dfs(TreeNode* n, int remain, vector<int>& path, vector<vector<int>>& res) {
    if (!n) return;
    path.push_back(n->val);
    remain -= n->val;
    if (!n->left && !n->right && remain == 0) res.push_back(path);   // copy on match
    dfs(n->left, remain, path, res);
    dfs(n->right, remain, path, res);
    path.pop_back();                           // undo before returning
}

vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
    vector<vector<int>> res;
    vector<int> path;
    dfs(root, targetSum, path, res);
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
    vector<pair<vector<int>, int>> tests = {
        {{5, 4, 8, 11, null, 13, 4, 7, 2, null, null, 5, 1}, 22}, {{1, 2, 3}, 5}, {{1, 2}, 0},
        {{-2, null, -3}, -5}, {{1, 2, 3, null, 4}, 7}, {{}, 0}};
    for (auto& [v, t] : tests) {
        TreeNode* root = build(v);
        cout << "iterative   : " << str(pathSumIterative(root, t)) << "\n";
        cout << "backtracking: " << str(pathSum(root, t)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - auto [n, path, sum] = st.back(); copies the tuple, so pop_back() afterwards is safe.
 * - res.push_back(path) copies the shared vector; later pops don't affect it.
 * - Pass path and res by reference so recursion shares one of each.
 */
