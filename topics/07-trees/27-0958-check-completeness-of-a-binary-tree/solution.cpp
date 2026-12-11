/*
 * 0958. Check Completeness of a Binary Tree  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/check-completeness-of-a-binary-tree/
 *
 * Problem: Return whether every level is full except possibly the last,
 *          whose nodes are as far left as possible.
 *
 * Examples:
 *   [1,2,3,4,5,6]            -> true
 *   [1,2,3,4,5,null,7]       -> false
 *   [1]                      -> true
 *   [1,null,2]               -> false
 *   [1,2]                    -> true
 *   [1,2,3,null,null,6]      -> false
 *   [1,2,3,4,5,6,7,8]        -> true
 *
 * Approaches:
 *   1. Index check                       O(n) time, O(h) space
 *   2. BFS with a seen-null flag  ⭐     O(n) time, O(w) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Index Check ----------
int countNodes(TreeNode* n) { return n ? 1 + countNodes(n->left) + countNodes(n->right) : 0; }

bool indicesFit(TreeNode* n, int idx, int total) {
    if (!n) return true;
    if (idx >= total) return false;            // a gap pushed this node past n - 1
    return indicesFit(n->left, 2 * idx + 1, total) && indicesFit(n->right, 2 * idx + 2, total);
}

bool isCompleteTreeIndex(TreeNode* root) {
    return indicesFit(root, 0, countNodes(root));
}

// ---------- Approach 2: BFS with a Seen-null Flag ⭐ ----------
bool isCompleteTree(TreeNode* root) {
    queue<TreeNode*> q;
    q.push(root);
    bool seenNull = false;
    while (!q.empty()) {
        TreeNode* n = q.front();
        q.pop();
        if (!n) { seenNull = true; continue; }
        if (seenNull) return false;            // a real node after a gap
        q.push(n->left);                       // push nulls too
        q.push(n->right);
    }
    return true;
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
    vector<vector<int>> tests = {{1, 2, 3, 4, 5, 6}, {1, 2, 3, 4, 5, null, 7}, {1}, {1, null, 2},
                                 {1, 2}, {1, 2, 3, null, null, 6}, {1, 2, 3, 4, 5, 6, 7, 8}};
    cout << boolalpha;
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "index: " << isCompleteTreeIndex(root) << "\n";
        cout << "bfs  : " << isCompleteTree(root) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - queue<TreeNode*> happily stores nullptr; that's the point here.
 * - continue skips the child pushes for a null entry.
 * - && short-circuits: the right subtree isn't checked once the left fails.
 */
