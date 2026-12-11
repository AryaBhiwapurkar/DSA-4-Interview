/*
 * 1650. Lowest Common Ancestor of a Binary Tree III  |  Medium  |  Trees  (Premium)
 * Link: https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree-iii/
 *
 * Problem: Nodes have parent pointers; given only p and q, return their LCA.
 *
 * Examples:
 *   [3,5,1,6,2,0,8,null,null,7,4], p=5, q=1   -> 3
 *   [3,5,1,6,2,0,8,null,null,7,4], p=5, q=4   -> 5
 *   [1,2],                         p=1, q=2   -> 1
 *   [3,5,1,6,2,0,8,null,null,7,4], p=6, q=4   -> 5
 *   [3,5,1,6,2,0,8,null,null,7,4], p=7, q=8   -> 3
 *
 * Approaches:
 *   1. Ancestor set             O(h) time, O(h) space
 *   2. Two-pointer switch  ⭐   O(h) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node *left = nullptr, *right = nullptr, *parent = nullptr;
    Node(int x) : val(x) {}
};

// ---------- Approach 1: Ancestor Set ----------
Node* lowestCommonAncestorSet(Node* p, Node* q) {
    unordered_set<Node*> anc;
    for (Node* a = p; a; a = a->parent) anc.insert(a);
    for (Node* b = q; b; b = b->parent)
        if (anc.count(b)) return b;
    return nullptr;                            // unreachable: same tree is guaranteed
}

// ---------- Approach 2: Two-Pointer Switch ⭐ ----------
Node* lowestCommonAncestor(Node* p, Node* q) {
    Node *a = p, *b = q;
    while (a != b) {
        a = a ? a->parent : q;                 // fell off the top: restart at the OTHER node
        b = b ? b->parent : p;
    }
    return a;
}

// ---------- Driver ----------
const int null = INT_MIN;                  // marks a missing node in level-order input

Node* build(const vector<int>& v) {        // LeetCode level order, sets parent pointers
    if (v.empty() || v[0] == null) return nullptr;
    Node* root = new Node(v[0]);
    queue<Node*> q;
    q.push(root);
    for (size_t i = 1; i < v.size(); i += 2) {
        Node* n = q.front();
        q.pop();
        if (v[i] != null) {
            n->left = new Node(v[i]);
            n->left->parent = n;
            q.push(n->left);
        }
        if (i + 1 < v.size() && v[i + 1] != null) {
            n->right = new Node(v[i + 1]);
            n->right->parent = n;
            q.push(n->right);
        }
    }
    return root;
}

Node* findVal(Node* n, int val) {
    if (!n || n->val == val) return n;
    Node* l = findVal(n->left, val);
    return l ? l : findVal(n->right, val);
}

int main() {
    vector<int> big = {3, 5, 1, 6, 2, 0, 8, null, null, 7, 4};
    vector<tuple<vector<int>, int, int>> tests = {{big, 5, 1}, {big, 5, 4}, {{1, 2}, 1, 2}, {big, 6, 4}, {big, 7, 8}};
    for (auto& [v, pv, qv] : tests) {
        Node* root = build(v);
        Node *p = findVal(root, pv), *q = findVal(root, qv);
        cout << "set    : " << lowestCommonAncestorSet(p, q)->val << "\n";
        cout << "switch : " << lowestCommonAncestor(p, q)->val << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Default member initialisers (Node* parent = nullptr;) keep the constructor short.
 * - a = a ? a->parent : q; is the LC 160 switch on one line.
 * - unordered_set<Node*> hashes pointers, i.e. node identity.
 */
