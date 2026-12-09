/*
 * 0687. Longest Univalue Path  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/longest-univalue-path/
 *
 * Problem: Edges on the longest path whose nodes all share one value.
 *
 * Examples:
 *   [5,4,5,1,1,null,5]   -> 2
 *   [1,4,5,4,4,null,5]   -> 2
 *   []                   -> 0
 *   [1]                  -> 0
 *   [1,1,1,1,1]          -> 3
 *   [1,2,2,2,2]          -> 2
 *
 * Approaches:
 *   1. Recompute arms at every node   O(n^2) time, O(h) space
 *   2. Postorder arm lengths  ⭐      O(n) time, O(h) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Recompute Arms at Every Node ----------
int armOf(TreeNode* n) {                       // longest same-value chain going down from n
    if (!n) return 0;
    int l = n->left && n->left->val == n->val ? 1 + armOf(n->left) : 0;
    int r = n->right && n->right->val == n->val ? 1 + armOf(n->right) : 0;
    return max(l, r);
}

int longestUnivaluePathBrute(TreeNode* n) {
    if (!n) return 0;
    int l = n->left && n->left->val == n->val ? 1 + armOf(n->left) : 0;
    int r = n->right && n->right->val == n->val ? 1 + armOf(n->right) : 0;
    return max({l + r, longestUnivaluePathBrute(n->left), longestUnivaluePathBrute(n->right)});
}

// ---------- Approach 2: Postorder Arm Lengths ⭐ ----------
int arm(TreeNode* n, int& best) {
    if (!n) return 0;
    int la = arm(n->left, best), ra = arm(n->right, best);   // always recurse: paths can start below
    int l = n->left && n->left->val == n->val ? la + 1 : 0;
    int r = n->right && n->right->val == n->val ? ra + 1 : 0;
    best = max(best, l + r);                   // path bending at n
    return max(l, r);                          // a parent can extend only one side
}

int longestUnivaluePath(TreeNode* root) {
    int best = 0;
    arm(root, best);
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
    vector<vector<int>> tests = {{5, 4, 5, 1, 1, null, 5}, {1, 4, 5, 4, 4, null, 5}, {}, {1}, {1, 1, 1, 1, 1},
                                 {1, 2, 2, 2, 2}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "brute    : " << longestUnivaluePathBrute(root) << "\n";
        cout << "postorder: " << longestUnivaluePath(root) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - max({a, b, c}) takes an initializer_list for more than two values.
 * - int& best is the shared global answer, updated during the postorder.
 * - The ternary `cond ? x + 1 : 0` binds after && and ==, so no extra parentheses are needed.
 */
