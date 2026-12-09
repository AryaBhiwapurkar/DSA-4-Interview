/*
 * 0863. All Nodes Distance K in Binary Tree  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/all-nodes-distance-k-in-binary-tree/
 *
 * Problem: Return the values of all nodes exactly k edges from the target
 *          (output sorted here; any order is accepted).
 *
 * Examples:
 *   [3,5,1,6,2,0,8,null,null,7,4], target 5, k 2   -> [1,4,7]
 *   [1],                           target 1, k 3   -> []
 *   [3,5,1,6,2,0,8,null,null,7,4], target 5, k 0   -> [5]
 *   [3,5,1,6,2,0,8,null,null,7,4], target 7, k 3   -> [3,6]
 *   [3,5,1,6,2,0,8,null,null,7,4], target 3, k 1   -> [1,5]
 *
 * Approaches:
 *   1. Parent map + BFS  ⭐                  O(n) time, O(n) space   <- go-to
 *   2. One-pass DFS returning the distance    O(n) time, O(h) space
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: Parent Map + BFS ⭐ ----------
vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
    unordered_map<TreeNode*, TreeNode*> parent;
    vector<TreeNode*> st = {root};
    while (!st.empty()) {
        TreeNode* n = st.back();
        st.pop_back();
        for (TreeNode* c : {n->left, n->right})
            if (c) { parent[c] = n; st.push_back(c); }
    }
    unordered_set<TreeNode*> seen = {target};
    vector<TreeNode*> level = {target};
    for (int d = 0; d < k && !level.empty(); d++) {
        vector<TreeNode*> nxt;
        for (TreeNode* n : level) {
            TreeNode* up = parent.count(n) ? parent[n] : nullptr;   // root has no parent
            for (TreeNode* m : {n->left, n->right, up})
                if (m && seen.insert(m).second) nxt.push_back(m);
        }
        level = nxt;
    }
    vector<int> out;
    for (TreeNode* n : level) out.push_back(n->val);
    return out;
}

// ---------- Approach 2: One-pass DFS Returning the Distance ----------
void collectDown(TreeNode* n, int depth, vector<int>& out) {   // nodes `depth` below n
    if (!n || depth < 0) return;
    if (depth == 0) { out.push_back(n->val); return; }
    collectDown(n->left, depth - 1, out);
    collectDown(n->right, depth - 1, out);
}

// returns the distance from n down to target, or -1 if target isn't below n
int findTarget(TreeNode* n, TreeNode* target, int k, vector<int>& out) {
    if (!n) return -1;
    if (n == target) { collectDown(n, k, out); return 0; }
    int L = findTarget(n->left, target, k, out);
    if (L >= 0) {
        if (L + 1 == k) out.push_back(n->val);
        else collectDown(n->right, k - L - 2, out);   // across n into the other side
        return L + 1;
    }
    int R = findTarget(n->right, target, k, out);
    if (R >= 0) {
        if (R + 1 == k) out.push_back(n->val);
        else collectDown(n->left, k - R - 2, out);
        return R + 1;
    }
    return -1;
}

vector<int> distanceKDfs(TreeNode* root, TreeNode* target, int k) {
    vector<int> out;
    findTarget(root, target, k, out);
    return out;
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

TreeNode* findVal(TreeNode* n, int v) {
    if (!n || n->val == v) return n;
    TreeNode* l = findVal(n->left, v);
    return l ? l : findVal(n->right, v);
}

string str(vector<int> v) {
    sort(v.begin(), v.end());
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<int> big = {3, 5, 1, 6, 2, 0, 8, null, null, 7, 4};
    vector<tuple<vector<int>, int, int>> tests = {{big, 5, 2}, {{1}, 1, 3}, {big, 5, 0}, {big, 7, 3}, {big, 3, 1}};
    for (auto& [v, t, k] : tests) {
        TreeNode* root = build(v);
        TreeNode* target = findVal(root, t);
        cout << "parentBfs: " << str(distanceK(root, target, k)) << "\n";
        cout << "onePass  : " << str(distanceKDfs(root, target, k)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - for (TreeNode* m : {a, b, c}) loops over an initializer_list of neighbours.
 * - seen.insert(m).second is true only the first time m is inserted.
 * - parent.count(n) ? parent[n] : nullptr avoids operator[] inserting the root.
 */
