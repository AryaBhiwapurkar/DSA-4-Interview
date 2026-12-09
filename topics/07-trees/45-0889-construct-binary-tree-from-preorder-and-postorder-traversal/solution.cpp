/*
 * 0889. Construct Binary Tree from Preorder and Postorder Traversal  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/construct-binary-tree-from-preorder-and-postorder-traversal/
 *
 * Problem: Rebuild a tree (distinct values) from preorder + postorder; any
 *          valid tree is accepted (single children are placed on the left).
 *
 * Examples:
 *   pre [1,2,4,5,3,6,7], post [4,5,2,6,7,3,1]   -> [1,2,3,4,5,6,7]
 *   pre [1],             post [1]               -> [1]
 *   pre [1,2,3],         post [3,2,1]           -> [1,2,null,3]
 *   pre [2,1,3],         post [1,3,2]           -> [2,1,3]
 *
 * Approaches:
 *   1. Recursion with a linear search   O(n^2) time, O(n) space
 *   2. Recursion with an index map  ⭐  O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Recursion with a Linear Search ----------
TreeNode* buildLinear(const vector<int>& pre, const vector<int>& post, int preL, int preR, int postL) {
    if (preL > preR) return nullptr;
    TreeNode* root = new TreeNode(pre[preL]);
    if (preL == preR) return root;             // leaf: no pre[preL + 1] to read
    int idx = postL;
    while (post[idx] != pre[preL + 1]) idx++;  // left child's position in postorder
    int leftSize = idx - postL + 1;
    root->left = buildLinear(pre, post, preL + 1, preL + leftSize, postL);
    root->right = buildLinear(pre, post, preL + leftSize + 1, preR, idx + 1);
    return root;
}

TreeNode* constructFromPrePostLinear(const vector<int>& pre, const vector<int>& post) {
    return buildLinear(pre, post, 0, (int)pre.size() - 1, 0);
}

// ---------- Approach 2: Recursion with an Index Map ⭐ ----------
TreeNode* buildMap(const vector<int>& pre, unordered_map<int, int>& at, int preL, int preR, int postL) {
    if (preL > preR) return nullptr;
    TreeNode* root = new TreeNode(pre[preL]);
    if (preL == preR) return root;
    int idx = at[pre[preL + 1]];               // O(1) lookup
    int leftSize = idx - postL + 1;            // the left root is last in its postorder block
    root->left = buildMap(pre, at, preL + 1, preL + leftSize, postL);
    root->right = buildMap(pre, at, preL + leftSize + 1, preR, idx + 1);
    return root;
}

TreeNode* constructFromPrePost(const vector<int>& preorder, const vector<int>& postorder) {
    unordered_map<int, int> at;
    for (int i = 0; i < (int)postorder.size(); i++) at[postorder[i]] = i;
    return buildMap(preorder, at, 0, (int)preorder.size() - 1, 0);
}

// ---------- Driver ----------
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
    vector<pair<vector<int>, vector<int>>> tests = {
        {{1, 2, 4, 5, 3, 6, 7}, {4, 5, 2, 6, 7, 3, 1}}, {{1}, {1}}, {{1, 2, 3}, {3, 2, 1}}, {{2, 1, 3}, {1, 3, 2}}};
    for (auto& [pre, post] : tests) {
        cout << "linear  : " << serialize(constructFromPrePostLinear(pre, post)) << "\n";
        cout << "indexMap: " << serialize(constructFromPrePost(pre, post)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Pass index ranges instead of slicing vectors: no copies per call.
 * - while (post[idx] != target) idx++; is safe because the value must exist.
 * - unordered_map<int, int> at maps value -> postorder index.
 */
