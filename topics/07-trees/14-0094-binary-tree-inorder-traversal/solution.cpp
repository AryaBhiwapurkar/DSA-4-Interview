/*
 * 0094. Binary Tree Inorder Traversal  |  Easy  |  Trees
 * Link: https://leetcode.com/problems/binary-tree-inorder-traversal/
 *
 * Problem: Return the node values in inorder (left, node, right).
 *
 * Examples:
 *   [1,null,2,3]                       -> [1,3,2]
 *   [1,2,3,4,5,null,8,null,null,6,7,9] -> [4,2,6,5,7,1,3,9,8]
 *   []                                 -> []
 *   [1]                                -> [1]
 *   [3,2,null,1]                       -> [1,2,3]
 *
 * Approaches:
 *   1. Recursive              O(n) time, O(h) space
 *   2. Iterative stack  ⭐    O(n) time, O(h) space   <- go-to
 *   3. Morris traversal       O(n) time, O(1) space
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Recursive ----------
void go(TreeNode* n, vector<int>& out) {
    if (!n) return;
    go(n->left, out);
    out.push_back(n->val);
    go(n->right, out);
}

vector<int> inorderTraversalRecursive(TreeNode* root) {
    vector<int> out;
    go(root, out);
    return out;
}

// ---------- Approach 2: Iterative Stack ⭐ ----------
vector<int> inorderTraversal(TreeNode* root) {
    vector<int> out;
    stack<TreeNode*> st;
    TreeNode* cur = root;
    while (cur || !st.empty()) {               // cur: subtree still to walk
        while (cur) { st.push(cur); cur = cur->left; }   // left spine
        cur = st.top();
        st.pop();
        out.push_back(cur->val);
        cur = cur->right;
    }
    return out;
}

// ---------- Approach 3: Morris Traversal ----------
vector<int> inorderTraversalMorris(TreeNode* root) {
    vector<int> out;
    TreeNode* cur = root;
    while (cur) {
        if (!cur->left) {
            out.push_back(cur->val);
            cur = cur->right;
            continue;
        }
        TreeNode* pred = cur->left;
        while (pred->right && pred->right != cur) pred = pred->right;
        if (!pred->right) {                    // first visit: thread back, go left
            pred->right = cur;
            cur = cur->left;
        } else {                               // second visit: undo thread, record
            pred->right = nullptr;
            out.push_back(cur->val);
            cur = cur->right;
        }
    }
    return out;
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

string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<vector<int>> tests = {{1, null, 2, 3}, {1, 2, 3, 4, 5, null, 8, null, null, 6, 7, 9}, {}, {1}, {3, 2, null, 1}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "recursive: " << str(inorderTraversalRecursive(root)) << "\n";
        cout << "stack    : " << str(inorderTraversal(root)) << "\n";
        cout << "morris   : " << str(inorderTraversalMorris(root)) << "\n";   // restores the tree
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - while (cur || !st.empty()) keeps going while there is a subtree or a pending ancestor.
 * - Inner while pushes the whole left spine in one go.
 * - Morris writes pred->right temporarily; always reset it to nullptr on the second visit.
 */
