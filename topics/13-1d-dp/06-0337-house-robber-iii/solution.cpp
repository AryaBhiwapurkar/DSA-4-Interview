/*
 * 0337. House Robber III  |  Medium  |  1-D DP
 * Link: https://leetcode.com/problems/house-robber-iii/
 *
 * Problem: Max sum of tree nodes with no parent-child pair both chosen.
 *
 * Examples (level order, null = missing):
 *   [3,2,3,null,3,null,1]   -> 7
 *   [3,4,5,1,3,null,1]      -> 9
 *   [5]                     -> 5
 *   [4,1,null,2,null,3]     -> 7   (path 4-1-2-3: rob 4 and 3)
 *
 * Approaches:
 *   1. Memoised recursion over nodes          O(n) time, O(n) space
 *   2. Post-order returning (rob, skip)  ⭐   O(n) time, O(h) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Memoised Recursion over Nodes ----------
int robMemoHelper(TreeNode* n, unordered_map<TreeNode*, int>& memo) {
    if (!n) return 0;
    if (auto it = memo.find(n); it != memo.end()) return it->second;
    int take = n->val;                         // rob n: jump to grandchildren
    if (n->left) take += robMemoHelper(n->left->left, memo) + robMemoHelper(n->left->right, memo);
    if (n->right) take += robMemoHelper(n->right->left, memo) + robMemoHelper(n->right->right, memo);
    int skip = robMemoHelper(n->left, memo) + robMemoHelper(n->right, memo);
    return memo[n] = max(take, skip);
}

int robMemo(TreeNode* root) {
    unordered_map<TreeNode*, int> memo;
    return robMemoHelper(root, memo);
}

// ---------- Approach 2: Post-order Returning (rob, skip) ⭐ ----------
pair<int, int> dfs(TreeNode* n) {              // {best if n robbed, best if n skipped}
    if (!n) return {0, 0};
    auto [lr, ls] = dfs(n->left);
    auto [rr, rs] = dfs(n->right);
    return {n->val + ls + rs,                  // robbed: children must be skipped
            max(lr, ls) + max(rr, rs)};        // skipped: children choose freely
}

int rob(TreeNode* root) {
    auto [r, s] = dfs(root);
    return max(r, s);
}

// ---------- Driver ----------
const int null = INT_MIN;                      // marks a missing node in level-order input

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
    vector<vector<int>> tests = {{3, 2, 3, null, 3, null, 1}, {3, 4, 5, 1, 3, null, 1}, {5}, {4, 1, null, 2, null, 3}};
    for (auto& t : tests) {
        TreeNode* root = build(t);
        cout << "memo    : " << robMemo(root) << "\n";
        cout << "postorder: " << rob(root) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Returning pair<int,int> and unpacking with auto [a, b] = dfs(...) keeps both states.
 * - if (auto it = m.find(k); it != m.end()) is the C++17 if-with-initializer lookup.
 * - return memo[n] = value; stores and returns in one line.
 */
