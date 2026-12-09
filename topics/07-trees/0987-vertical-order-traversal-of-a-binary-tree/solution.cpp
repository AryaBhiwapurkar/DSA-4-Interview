/*
 * 0987. Vertical Order Traversal of a Binary Tree  |  Hard  |  Trees
 * Link: https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/
 *
 * Problem: Columns left to right; inside a column top to bottom; same
 *          (row, col) sorted by value.
 *
 * Examples:
 *   [3,9,20,null,null,15,7]   -> [[9],[3,15],[20],[7]]
 *   [1,2,3,4,5,6,7]           -> [[4],[2],[1,5,6],[3],[7]]
 *   [1,2,3,4,6,5,7]           -> [[4],[2],[1,5,6],[3],[7]]
 *   [1]                       -> [[1]]
 *   [3,1,4,0,2,2]             -> [[0],[1],[3,2,2],[4]]
 *
 * Approaches:
 *   1. DFS + global sort  ⭐                    O(n log n) time, O(n) space   <- go-to
 *   2. BFS into columns, sort each column        O(n log n) time, O(n) space
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: DFS + Global Sort ⭐ ----------
void collect(TreeNode* n, int row, int col, vector<array<int, 3>>& pts) {
    if (!n) return;
    pts.push_back({col, row, n->val});         // sort key order: col, row, val
    collect(n->left, row + 1, col - 1, pts);
    collect(n->right, row + 1, col + 1, pts);
}

vector<vector<int>> verticalTraversal(TreeNode* root) {
    vector<array<int, 3>> pts;
    collect(root, 0, 0, pts);
    sort(pts.begin(), pts.end());
    vector<vector<int>> res;
    for (size_t i = 0; i < pts.size(); i++) {
        if (i == 0 || pts[i][0] != pts[i - 1][0]) res.push_back({});   // new column
        res.back().push_back(pts[i][2]);
    }
    return res;
}

// ---------- Approach 2: BFS into Columns, Sort Each Column ----------
vector<vector<int>> verticalTraversalBfs(TreeNode* root) {
    map<int, vector<pair<int, int>>> cols;     // col -> (row, val); map keeps cols ordered
    queue<tuple<TreeNode*, int, int>> q;
    q.push({root, 0, 0});
    while (!q.empty()) {
        auto [n, row, col] = q.front();
        q.pop();
        cols[col].push_back({row, n->val});
        if (n->left) q.push({n->left, row + 1, col - 1});
        if (n->right) q.push({n->right, row + 1, col + 1});
    }
    vector<vector<int>> res;
    for (auto& [c, v] : cols) {
        sort(v.begin(), v.end());              // by row, then value
        res.push_back({});
        for (auto& [r, val] : v) res.back().push_back(val);
    }
    return res;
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

string str(const vector<vector<int>>& vv) {
    string s = "[";
    for (size_t i = 0; i < vv.size(); i++) {
        s += i ? ",[" : "[";
        for (size_t j = 0; j < vv[i].size(); j++) s += (j ? "," : "") + to_string(vv[i][j]);
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<vector<int>> tests = {{3, 9, 20, null, null, 15, 7}, {1, 2, 3, 4, 5, 6, 7}, {1, 2, 3, 4, 6, 5, 7},
                                 {1}, {3, 1, 4, 0, 2, 2}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "dfsSort: " << str(verticalTraversal(root)) << "\n";
        cout << "bfsCols: " << str(verticalTraversalBfs(root)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - array<int, 3> compares lexicographically, so sort() orders by col, row, val.
 * - std::map iterates keys in ascending order: columns come out left to right.
 * - res.push_back({}) appends an empty group; res.back() fills it.
 */
