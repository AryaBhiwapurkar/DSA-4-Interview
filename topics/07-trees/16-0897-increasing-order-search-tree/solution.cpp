/*
 * 0897. Increasing Order Search Tree  |  Easy  |  Trees
 * Link: https://leetcode.com/problems/increasing-order-search-tree/
 *
 * Problem: Rearrange a BST into a right-only chain in increasing order.
 *
 * Examples:
 *   [5,3,6,2,4,null,8,1,null,null,null,7,9]  -> [1,null,2,null,3,null,4,null,5,null,6,null,7,null,8,null,9]
 *   [5,1,7]                                  -> [1,null,5,null,7]
 *   [1]                                      -> [1]
 *   [2,1,3]                                  -> [1,null,2,null,3]
 *   [3,2,null,1]                             -> [1,null,2,null,3]
 *
 * Approaches:
 *   1. Collect values, build a new chain   O(n) time, O(n) space
 *   2. Inorder relinking  ⭐               O(n) time, O(h) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Collect Values, Build a New Chain ----------
void collect(TreeNode* n, vector<int>& v) {
    if (!n) return;
    collect(n->left, v);
    v.push_back(n->val);
    collect(n->right, v);
}

TreeNode* increasingBSTNew(TreeNode* root) {
    vector<int> v;
    collect(root, v);
    TreeNode dummy(0);
    TreeNode* t = &dummy;
    for (int x : v) t = t->right = new TreeNode(x);
    return dummy.right;
}

// ---------- Approach 2: Inorder Relinking ⭐ ----------
void relink(TreeNode* n, TreeNode*& tail) {
    if (!n) return;
    relink(n->left, tail);
    n->left = nullptr;                         // only after the left subtree is done
    tail->right = n;
    tail = n;
    relink(n->right, tail);                    // n->right is still the original child here
}

TreeNode* increasingBST(TreeNode* root) {
    TreeNode dummy(0);
    TreeNode* tail = &dummy;
    relink(root, tail);
    return dummy.right;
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
    vector<vector<int>> tests = {{5, 3, 6, 2, 4, null, 8, 1, null, null, null, 7, 9}, {5, 1, 7}, {1}, {2, 1, 3},
                                 {3, 2, null, 1}};
    for (auto& v : tests) {
        cout << "newChain: " << serialize(increasingBSTNew(build(v))) << "\n";
        cout << "relink  : " << serialize(increasingBST(build(v))) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - TreeNode*& tail: the recursion advances one shared tail pointer.
 * - A stack-allocated dummy (TreeNode dummy(0)) avoids a heap allocation; return dummy.right.
 * - t = t->right = new TreeNode(x) appends and advances in one statement.
 */
