/*
 * 0450. Delete Node in a BST  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/delete-node-in-a-bst/
 *
 * Problem: Delete the node with value key (if any); return the BST's root.
 *
 * Examples (both approaches give these shapes; in general they can differ):
 *   [5,3,6,2,4,null,7], key 3   -> [5,4,6,2,null,null,7]
 *   [5,3,6,2,4,null,7], key 0   -> [5,3,6,2,4,null,7]
 *   [],                 key 0   -> []
 *   [5,3,6,2,4,null,7], key 5   -> [6,3,7,2,4]       (delete the root)
 *   [5,3,6,2,4,null,7], key 7   -> [5,3,6,2,4]       (leaf)
 *   [5,3,6,2,4,null,7], key 6   -> [5,3,7,2,4]       (one child)
 *
 * Approaches:
 *   1. Splice left subtree under the successor   O(h) time, O(h) space
 *   2. Successor replacement  ⭐                 O(h) time, O(h) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Splice Left Subtree under the Successor ----------
TreeNode* deleteNodeSplice(TreeNode* root, int key) {
    if (!root) return root;
    if (key < root->val) { root->left = deleteNodeSplice(root->left, key); return root; }
    if (key > root->val) { root->right = deleteNodeSplice(root->right, key); return root; }
    if (!root->left) return root->right;
    if (!root->right) return root->left;
    TreeNode* m = root->right;
    while (m->left) m = m->left;               // successor: leftmost of right subtree
    m->left = root->left;                      // everything on the left is smaller than m
    return root->right;
}

// ---------- Approach 2: Successor Replacement ⭐ ----------
TreeNode* deleteNode(TreeNode* root, int key) {
    if (!root) return root;                    // key not found
    if (key < root->val) root->left = deleteNode(root->left, key);
    else if (key > root->val) root->right = deleteNode(root->right, key);
    else {
        if (!root->left) return root->right;   // 0 or 1 child: lift the other side
        if (!root->right) return root->left;
        TreeNode* m = root->right;
        while (m->left) m = m->left;
        root->val = m->val;                    // copy the successor in...
        root->right = deleteNode(root->right, m->val);   // ...and remove it below
    }
    return root;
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

string serialize(TreeNode* root) {         // level order, trailing nulls trimmed
    vector<string> out;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* n = q.front();
        q.pop();
        out.push_back(n ? to_string(n->val) : "null");
        if (n) { q.push(n->left); q.push(n->right); }
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s = "[";
    for (size_t i = 0; i < out.size(); i++) s += (i ? "," : "") + out[i];
    return s + "]";
}

int main() {
    vector<int> t = {5, 3, 6, 2, 4, null, 7};
    vector<pair<vector<int>, int>> tests = {{t, 3}, {t, 0}, {{}, 0}, {t, 5}, {t, 7}, {t, 6}};
    for (auto& [v, key] : tests) {             // both approaches mutate: fresh tree each
        cout << "splice   : " << serialize(deleteNodeSplice(build(v), key)) << "\n";
        cout << "successor: " << serialize(deleteNode(build(v), key)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - root->left = deleteNode(root->left, key) lets the child call relink the parent.
 * - while (m->left) m = m->left; walks to the minimum of a subtree.
 * - if / else if / else covers less, greater and found in one chain.
 */
