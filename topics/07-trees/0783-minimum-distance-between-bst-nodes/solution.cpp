/*
 * 0783. Minimum Distance Between BST Nodes  |  Easy  |  Trees
 * Link: https://leetcode.com/problems/minimum-distance-between-bst-nodes/
 *
 * Problem: Minimum difference between values of any two nodes in a BST.
 *
 * Examples:
 *   [4,2,6,1,3]                    -> 1
 *   [1,0,48,null,null,12,49]       -> 1
 *   [90,69,null,49,89,null,52]     -> 1
 *   [2,1]                          -> 1
 *   [10,5,15]                      -> 5
 *
 * Approaches:
 *   1. Collect, sort, compare neighbours   O(n log n) time, O(n) space
 *   2. Inorder with prev  ⭐               O(n) time, O(h) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Collect, Sort, Compare Neighbours ----------
void collect(TreeNode* n, vector<int>& v) {
    if (!n) return;
    v.push_back(n->val);
    collect(n->left, v);
    collect(n->right, v);
}

int minDiffInBSTSort(TreeNode* root) {
    vector<int> v;
    collect(root, v);
    sort(v.begin(), v.end());
    int best = INT_MAX;
    for (size_t i = 1; i < v.size(); i++) best = min(best, v[i] - v[i - 1]);
    return best;
}

// ---------- Approach 2: Inorder with Prev ⭐ ----------
void inorder(TreeNode* n, int& prev, int& best) {
    if (!n) return;
    inorder(n->left, prev, best);
    if (prev != -1) best = min(best, n->val - prev);   // -1 = no previous value yet
    prev = n->val;
    inorder(n->right, prev, best);
}

int minDiffInBST(TreeNode* root) {
    int prev = -1, best = INT_MAX;             // values are >= 0, so -1 is a safe "none"
    inorder(root, prev, best);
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
    vector<vector<int>> tests = {{4, 2, 6, 1, 3}, {1, 0, 48, null, null, 12, 49}, {90, 69, null, 49, 89, null, 52},
                                 {2, 1}, {10, 5, 15}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "sort   : " << minDiffInBSTSort(root) << "\n";
        cout << "inorder: " << minDiffInBST(root) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - int& prev, int& best carry state across the recursive inorder.
 * - A sentinel (-1) is safe only because the constraints say values are >= 0.
 * - INT_MAX as the starting minimum.
 */
