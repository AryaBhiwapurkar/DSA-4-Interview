/*
 * 0437. Path Sum III  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/path-sum-iii/
 *
 * Problem: Count downward paths (any start, any end) whose values sum to targetSum.
 *
 * Examples:
 *   [10,5,-3,3,2,null,11,3,-2,null,1], 8           -> 3
 *   [5,4,8,11,null,13,4,7,2,null,null,5,1], 22     -> 3
 *   [], 0                                          -> 0
 *   [0,0], 0                                       -> 3
 *   [1000000000,1000000000,null,294967296,null,1000000000,null,1000000000,null,1000000000], 0
 *                                                  -> 0   (int sums would wrap)
 *
 * Approaches:
 *   1. Start a path at every node                 O(n^2) time, O(h) space
 *   2. Prefix-sum hashmap with backtracking  ⭐   O(n) time, O(h) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Start a Path at Every Node ----------
int countFrom(TreeNode* n, long long remain) {     // paths starting exactly at n
    if (!n) return 0;
    remain -= n->val;
    return (remain == 0) + countFrom(n->left, remain) + countFrom(n->right, remain);
}

int pathSumBrute(TreeNode* root, int target) {
    if (!root) return 0;
    return countFrom(root, target) + pathSumBrute(root->left, target) + pathSumBrute(root->right, target);
}

// ---------- Approach 2: Prefix-sum Hashmap with Backtracking ⭐ ----------
int dfs(TreeNode* n, long long cur, long long target, unordered_map<long long, int>& seen) {
    if (!n) return 0;
    cur += n->val;
    auto it = seen.find(cur - target);           // look up BEFORE adding cur
    int cnt = it == seen.end() ? 0 : it->second;
    seen[cur]++;
    cnt += dfs(n->left, cur, target, seen) + dfs(n->right, cur, target, seen);
    seen[cur]--;                                 // leave the path: undo
    return cnt;
}

int pathSum(TreeNode* root, int targetSum) {
    unordered_map<long long, int> seen = {{0, 1}};   // empty prefix: paths from the root
    return dfs(root, 0, targetSum, seen);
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
    const int B = 1000000000;
    vector<pair<vector<int>, int>> tests = {
        {{10, 5, -3, 3, 2, null, 11, 3, -2, null, 1}, 8},
        {{5, 4, 8, 11, null, 13, 4, 7, 2, null, null, 5, 1}, 22},
        {{}, 0}, {{0, 0}, 0},
        {{B, B, null, 294967296, null, B, null, B, null, B}, 0}};
    for (auto& [v, t] : tests) {
        TreeNode* root = build(v);
        cout << "everyStart: " << pathSumBrute(root, t) << "\n";
        cout << "prefixMap : " << pathSum(root, t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - unordered_map<long long, int> keys sums in 64-bit; int keys would wrap.
 * - find() for the lookup avoids operator[] inserting a zero entry.
 * - (remain == 0) adds as 0/1 in an int expression.
 */
