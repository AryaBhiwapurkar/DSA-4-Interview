/*
 * 0314. Binary Tree Vertical Order Traversal  |  Medium  |  Trees  (Premium)
 * Link: https://leetcode.com/problems/binary-tree-vertical-order-traversal/
 *
 * Problem: Values column by column (left to right); inside a column top to
 *          bottom, ties in the same row left to right.
 *
 * Examples:
 *   [3,9,20,null,null,15,7]               -> [[9],[3,15],[20],[7]]
 *   [3,9,8,4,0,1,7]                       -> [[4],[9],[3,0,1],[8],[7]]
 *   [3,9,8,4,0,1,7,null,null,null,2,5]    -> [[4],[9,5],[3,0,1],[8,2],[7]]
 *   []                                    -> []
 *   [1,2,null,null,3]                     -> [[2],[1,3]]
 *
 * Approaches:
 *   1. DFS + sort                    O(n log n) time, O(n) space
 *   2. BFS with column map  ⭐       O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: DFS + Sort ----------
void dfs(TreeNode* n, int row, int col, vector<array<int, 4>>& rec) {
    if (!n) return;
    rec.push_back({col, row, (int)rec.size(), n->val});   // preorder index breaks same-row ties left to right
    dfs(n->left, row + 1, col - 1, rec);
    dfs(n->right, row + 1, col + 1, rec);
}

vector<vector<int>> verticalOrderSort(TreeNode* root) {
    vector<array<int, 4>> rec;
    dfs(root, 0, 0, rec);
    sort(rec.begin(), rec.end());
    vector<vector<int>> out;
    for (size_t i = 0; i < rec.size(); i++) {
        if (i == 0 || rec[i][0] != rec[i - 1][0]) out.push_back({});
        out.back().push_back(rec[i][3]);
    }
    return out;
}

// ---------- Approach 2: BFS with Column Map ⭐ ----------
vector<vector<int>> verticalOrder(TreeNode* root) {
    if (!root) return {};
    unordered_map<int, vector<int>> cols;
    int lo = 0, hi = 0;
    queue<pair<TreeNode*, int>> q;
    q.push({root, 0});
    while (!q.empty()) {
        auto [n, c] = q.front();
        q.pop();
        cols[c].push_back(n->val);             // BFS order = top-down, left-right
        lo = min(lo, c);
        hi = max(hi, c);
        if (n->left) q.push({n->left, c - 1});
        if (n->right) q.push({n->right, c + 1});
    }
    vector<vector<int>> out;
    for (int c = lo; c <= hi; c++) out.push_back(cols[c]);   // columns are contiguous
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

string str(const vector<vector<int>>& r) {
    string s = "[";
    for (size_t i = 0; i < r.size(); i++) {
        s += i ? ",[" : "[";
        for (size_t j = 0; j < r[i].size(); j++) s += (j ? "," : "") + to_string(r[i][j]);
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<vector<int>> tests = {{3, 9, 20, null, null, 15, 7},
                                 {3, 9, 8, 4, 0, 1, 7},
                                 {3, 9, 8, 4, 0, 1, 7, null, null, null, 2, 5},
                                 {},
                                 {1, 2, null, null, 3}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "dfsSort: " << str(verticalOrderSort(root)) << "\n";
        cout << "bfs    : " << str(verticalOrder(root)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - array<int,4> compares lexicographically, so sort() orders by col, row, visit index.
 * - queue<pair<TreeNode*,int>> + structured bindings carries the column with the node.
 * - Columns visited by BFS form a contiguous range, so cols[c] for c in lo..hi always exists.
 */
