/*
 * 0653. Two Sum IV - Input is a BST  |  Easy  |  Trees
 * Link: https://leetcode.com/problems/two-sum-iv-input-is-a-bst/
 *
 * Problem: Do two different nodes of the BST sum to k?
 *
 * Examples:
 *   [5,3,6,2,4,null,7], k=9    -> true
 *   [5,3,6,2,4,null,7], k=28   -> false
 *   [2,1,3], k=4               -> true
 *   [1], k=2                   -> false
 *
 * Approaches:
 *   1. Search BST for complement    O(n*h) time, O(h) space
 *   2. Inorder + two pointers       O(n) time, O(n) space
 *   3. DFS + hash set  ⭐           O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Search the BST for the Complement ----------
TreeNode* search(TreeNode* n, int x) {
    while (n && n->val != x) n = x < n->val ? n->left : n->right;
    return n;
}

bool walkSearch(TreeNode* root, TreeNode* n, int k) {
    if (!n) return false;
    TreeNode* hit = search(root, k - n->val);
    if (hit && hit != n) return true;          // a different node, not itself
    return walkSearch(root, n->left, k) || walkSearch(root, n->right, k);
}

bool findTargetSearch(TreeNode* root, int k) { return walkSearch(root, root, k); }

// ---------- Approach 2: Inorder + Two Pointers ----------
void inorder(TreeNode* n, vector<int>& out) {
    if (!n) return;
    inorder(n->left, out);
    out.push_back(n->val);
    inorder(n->right, out);
}

bool findTargetTwoPointers(TreeNode* root, int k) {
    vector<int> a;
    inorder(root, a);                          // sorted because it's a BST
    int lo = 0, hi = (int)a.size() - 1;
    while (lo < hi) {
        int s = a[lo] + a[hi];
        if (s == k) return true;
        if (s < k) lo++;
        else hi--;
    }
    return false;
}

// ---------- Approach 3: DFS + Hash Set ⭐ ----------
bool dfs(TreeNode* n, int k, unordered_set<int>& seen) {
    if (!n) return false;
    if (seen.count(k - n->val)) return true;   // check before inserting: no self-pair
    seen.insert(n->val);
    return dfs(n->left, k, seen) || dfs(n->right, k, seen);
}

bool findTarget(TreeNode* root, int k) {
    unordered_set<int> seen;
    return dfs(root, k, seen);
}

// ---------- Driver ----------
const int null = INT_MIN;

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
    vector<pair<vector<int>, int>> tests = {{{5, 3, 6, 2, 4, null, 7}, 9}, {{5, 3, 6, 2, 4, null, 7}, 28}, {{2, 1, 3}, 4}, {{1}, 2}};
    cout << boolalpha;
    for (auto& [v, k] : tests) {
        TreeNode* root = build(v);
        cout << "search     : " << findTargetSearch(root, k) << "\n";
        cout << "twoPointers: " << findTargetTwoPointers(root, k) << "\n";
        cout << "hashSet    : " << findTarget(root, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - seen.count(x) tests membership in an unordered_set without inserting.
 * - `a || b` short-circuits, so the DFS stops as soon as one side finds a pair.
 * - Comparing node pointers (hit != n) distinguishes "same value" from "same node".
 */
