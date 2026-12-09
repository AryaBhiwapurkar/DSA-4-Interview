/*
 * 0662. Maximum Width of Binary Tree  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/maximum-width-of-binary-tree/
 *
 * Problem: Max over levels of (rightmost position - leftmost position + 1),
 *          counting the null positions in between.
 *
 * Examples:
 *   [1,3,2,5,3,null,9]                    -> 4
 *   [1,3,2,5,null,null,9,6,null,7]        -> 7
 *   [1,3,2,5]                             -> 2
 *   [1]                                   -> 1
 *   [1,1,1,1,null,null,1,1,null,null,1]   -> 8
 *   right chain 70 deep, then 2 children  -> 2   (raw indices exceed 2^64)
 *
 * Approaches:
 *   1. DFS recording the first index per depth   O(n) time, O(h) space
 *   2. BFS with normalised indices  ⭐           O(n) time, O(w) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: DFS Recording the First Index per Depth ----------
void dfs(TreeNode* n, size_t depth, unsigned long long idx, vector<unsigned long long>& first,
         unsigned long long& best) {
    if (!n) return;
    if (depth == first.size()) first.push_back(idx);    // preorder: leftmost arrives first
    best = max(best, idx - first[depth] + 1);           // unsigned wrap keeps the difference right
    dfs(n->left, depth + 1, 2 * idx, first, best);
    dfs(n->right, depth + 1, 2 * idx + 1, first, best);
}

int widthOfBinaryTreeDfs(TreeNode* root) {
    vector<unsigned long long> first;
    unsigned long long best = 0;
    dfs(root, 0, 0, first, best);
    return (int)best;
}

// ---------- Approach 2: BFS with Normalised Indices ⭐ ----------
int widthOfBinaryTree(TreeNode* root) {
    unsigned long long best = 0;
    queue<pair<TreeNode*, unsigned long long>> q;
    q.push({root, 0});
    while (!q.empty()) {
        unsigned long long first = q.front().second, last = first;
        for (int sz = q.size(); sz > 0; sz--) {
            auto [n, idx] = q.front();
            q.pop();
            idx -= first;                      // normalise: level starts at 0
            last = idx;
            if (n->left) q.push({n->left, 2 * idx});
            if (n->right) q.push({n->right, 2 * idx + 1});
        }
        best = max(best, last + 1);
    }
    return (int)best;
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

TreeNode* deepChain(int depth) {           // right chain `depth` long, ending in two children
    TreeNode* root = new TreeNode(0);
    TreeNode* p = root;
    for (int i = 0; i < depth; i++) p = p->right = new TreeNode(1);
    p->left = new TreeNode(2);
    p->right = new TreeNode(3);
    return root;
}

int main() {
    vector<TreeNode*> tests = {build({1, 3, 2, 5, 3, null, 9}), build({1, 3, 2, 5, null, null, 9, 6, null, 7}),
                               build({1, 3, 2, 5}), build({1}), build({1, 1, 1, 1, null, null, 1, 1, null, null, 1}),
                               deepChain(70)};
    for (TreeNode* root : tests) {
        cout << "dfs: " << widthOfBinaryTreeDfs(root) << "\n";
        cout << "bfs: " << widthOfBinaryTree(root) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - unsigned long long arithmetic wraps mod 2^64 (defined behaviour); signed overflow is UB.
 * - auto [n, idx] = q.front(); copies the pair, so idx can be modified locally.
 * - Building a deep test tree in a loop: p = p->right = new TreeNode(1).
 */
