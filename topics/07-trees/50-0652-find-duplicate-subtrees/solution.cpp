/*
 * 0652. Find Duplicate Subtrees  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/find-duplicate-subtrees/
 *
 * Problem: Return one root for every subtree shape that occurs more than once.
 *          (Output: each root's level-order serialization, sorted.)
 *
 * Examples:
 *   [1,2,3,4,null,2,4,null,null,4]        -> [[2,4],[4]]
 *   [2,1,1]                               -> [[1]]
 *   [2,2,2,3,null,3,null]                 -> [[2,3],[3]]
 *   [0,0,0,0,null,null,0,null,null,null,0] -> [[0]]   (left vs right shape differs)
 *   [1,2,3]                               -> []
 *
 * Approaches:
 *   1. String serialization per subtree   O(n^2) time, O(n^2) space
 *   2. Integer IDs for triples  ⭐        O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

// ---------- Approach 1: String Serialization per Subtree ----------
string sig(TreeNode* n, unordered_map<string, int>& cnt, vector<TreeNode*>& res) {
    if (!n) return "#";                        // null marker keeps shapes distinct
    string s = to_string(n->val) + "," + sig(n->left, cnt, res) + "," + sig(n->right, cnt, res);
    if (++cnt[s] == 2) res.push_back(n);       // report once
    return s;
}

vector<TreeNode*> findDuplicateSubtreesStrings(TreeNode* root) {
    unordered_map<string, int> cnt;
    vector<TreeNode*> res;
    sig(root, cnt, res);
    return res;
}

// ---------- Approach 2: Integer IDs for Triples ⭐ ----------
int getId(TreeNode* n, unordered_map<string, int>& ids, unordered_map<int, int>& cnt, vector<TreeNode*>& res) {
    if (!n) return 0;                          // id 0 = null
    int l = getId(n->left, ids, cnt, res), r = getId(n->right, ids, cnt, res);
    string key = to_string(l) + "," + to_string(n->val) + "," + to_string(r);   // 3 small ints: O(1) size
    auto it = ids.find(key);
    int id;
    if (it != ids.end()) id = it->second;
    else { id = ids.size() + 1; ids[key] = id; }   // new shape: next id
    if (++cnt[id] == 2) res.push_back(n);
    return id;
}

vector<TreeNode*> findDuplicateSubtrees(TreeNode* root) {
    unordered_map<string, int> ids;
    unordered_map<int, int> cnt;
    vector<TreeNode*> res;
    getId(root, ids, cnt, res);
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

string show(const vector<TreeNode*>& roots) {
    vector<string> v;
    for (TreeNode* r : roots) v.push_back(serialize(r));
    sort(v.begin(), v.end());                  // stable output order
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + v[i];
    return s + "]";
}

int main() {
    vector<vector<int>> tests = {{1, 2, 3, 4, null, 2, 4, null, null, 4}, {2, 1, 1}, {2, 2, 2, 3, null, 3, null},
                                 {0, 0, 0, 0, null, null, 0, null, null, null, 0}, {1, 2, 3}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        cout << "strings: " << show(findDuplicateSubtreesStrings(root)) << "\n";
        cout << "ids    : " << show(findDuplicateSubtrees(root)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - The ID key is three small ints joined with commas: constant length, so hashing is O(1).
 * - Read size() before operator[] inserts the key, so the new ID is old size + 1.
 * - ++cnt[s] == 2 increments then compares in one expression.
 */
