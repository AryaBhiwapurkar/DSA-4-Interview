/*
 * 0449. Serialize and Deserialize BST  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/serialize-and-deserialize-bst/
 *
 * Problem: Encode a BST to a string and decode it back; keep it compact.
 *
 * Examples (encoded string, then the decoded tree in level order):
 *   [2,1,3]               -> generic "2,1,#,#,3,#,#"  bst "2,1,3"         -> [2,1,3]
 *   []                    -> generic "#"              bst ""              -> []
 *   [5,3,6,2,4,null,7]    -> bst "5,3,2,4,6,7"                            -> [5,3,6,2,4,null,7]
 *   [1,null,2,null,3]     -> bst "1,2,3"                                  -> [1,null,2,null,3]
 *
 * Approaches:
 *   1. Preorder with null markers (generic)     O(n) time, O(n) space
 *   2. Preorder values + bounded rebuild  ⭐    O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(x), left(l), right(r) {}
};

vector<string> split(const string& s) {
    vector<string> out;
    string tok;
    stringstream ss(s);
    while (getline(ss, tok, ',')) out.push_back(tok);
    return out;
}

// ---------- Approach 1: Preorder with Null Markers ----------
void encGeneric(TreeNode* n, string& s) {
    if (!s.empty()) s += ",";
    if (!n) { s += "#"; return; }
    s += to_string(n->val);
    encGeneric(n->left, s);
    encGeneric(n->right, s);
}

string serializeGeneric(TreeNode* root) { string s; encGeneric(root, s); return s; }

TreeNode* decGeneric(const vector<string>& t, size_t& i) {
    if (t[i] == "#") { i++; return nullptr; }
    TreeNode* n = new TreeNode(stoi(t[i++]));
    n->left = decGeneric(t, i);
    n->right = decGeneric(t, i);
    return n;
}

TreeNode* deserializeGeneric(const string& s) { size_t i = 0; return decGeneric(split(s), i); }

// ---------- Approach 2: Preorder Values + Bounded Rebuild ⭐ ----------
void encBst(TreeNode* n, string& s) {
    if (!n) return;                            // no null markers
    if (!s.empty()) s += ",";
    s += to_string(n->val);
    encBst(n->left, s);
    encBst(n->right, s);
}

string serialize(TreeNode* root) { string s; encBst(root, s); return s; }

TreeNode* decBst(const vector<int>& v, size_t& i, long lo, long hi) {
    if (i == v.size() || v[i] <= lo || v[i] >= hi) return nullptr;   // doesn't belong here
    TreeNode* n = new TreeNode(v[i++]);
    n->left = decBst(v, i, lo, n->val);
    n->right = decBst(v, i, n->val, hi);
    return n;
}

TreeNode* deserialize(const string& s) {
    vector<int> v;
    for (auto& t : split(s)) v.push_back(stoi(t));
    size_t i = 0;
    return decBst(v, i, LONG_MIN, LONG_MAX);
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

string levelOrder(TreeNode* root) {        // level order, trailing nulls trimmed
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
    vector<vector<int>> tests = {{2, 1, 3}, {}, {5, 3, 6, 2, 4, null, 7}, {1, null, 2, null, 3}};
    for (auto& v : tests) {
        TreeNode* root = build(v);
        string g = serializeGeneric(root), b = serialize(root);
        cout << "generic: \"" << g << "\" -> " << levelOrder(deserializeGeneric(g)) << "\n";
        cout << "bst    : \"" << b << "\" -> " << levelOrder(deserialize(b)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - getline(stringstream, tok, ',') splits on a delimiter; an empty string yields no tokens.
 * - size_t& i is the shared read position across recursive calls.
 * - LONG_MIN / LONG_MAX as open bounds so any int value fits strictly inside.
 */
