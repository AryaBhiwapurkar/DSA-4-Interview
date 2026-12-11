/*
 * 0116. Populating Next Right Pointers in Each Node  |  Medium  |  Trees
 * Link: https://leetcode.com/problems/populating-next-right-pointers-in-each-node/
 *
 * Problem: In a perfect binary tree, point each node's next to its right
 *          neighbour on the same level (null at the end of a level).
 *
 * Examples (output reads levels via next; # ends a level):
 *   [1,2,3,4,5,6,7]                       -> [1,#,2,3,#,4,5,6,7,#]
 *   []                                    -> []
 *   [1]                                   -> [1,#]
 *   [1,2,3]                               -> [1,#,2,3,#]
 *   [1..15]                               -> [1,#,2,3,#,4,...,7,#,8,...,15,#]
 *
 * Approaches:
 *   1. BFS level by level                    O(n) time, O(n) space
 *   2. Level walk with next pointers  ⭐     O(n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node *left = nullptr, *right = nullptr, *next = nullptr;
    explicit Node(int v) : val(v) {}
};

// ---------- Approach 1: BFS Level by Level ----------
Node* connectBfs(Node* root) {
    if (!root) return root;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* prev = nullptr;
        for (int sz = q.size(); sz > 0; sz--) {
            Node* n = q.front();
            q.pop();
            if (prev) prev->next = n;          // link to the previous node of this level
            prev = n;
            if (n->left) { q.push(n->left); q.push(n->right); }
        }
    }
    return root;
}

// ---------- Approach 2: Level Walk with Next Pointers ⭐ ----------
Node* connect(Node* root) {
    for (Node* lm = root; lm && lm->left; lm = lm->left)       // leftmost of each level
        for (Node* p = lm; p; p = p->next) {                   // walk the linked level
            p->left->next = p->right;                          // siblings
            if (p->next) p->right->next = p->next->left;       // across parents
        }
    return root;
}

// ---------- Driver ----------
Node* buildPerfect(const vector<int>& v) {   // complete level order: children of i at 2i+1, 2i+2
    if (v.empty()) return nullptr;
    vector<Node*> nodes;
    for (int x : v) nodes.push_back(new Node(x));
    for (size_t i = 0; 2 * i + 2 < nodes.size(); i++) {
        nodes[i]->left = nodes[2 * i + 1];
        nodes[i]->right = nodes[2 * i + 2];
    }
    return nodes[0];
}

string byNext(Node* root) {
    string s = "[";
    for (Node* lm = root; lm; lm = lm->left) {
        for (Node* p = lm; p; p = p->next) s += to_string(p->val) + ",";
        s += "#,";
    }
    if (s.size() > 1) s.pop_back();            // drop the trailing comma
    return s + "]";
}

int main() {
    vector<int> fifteen(15);
    iota(fifteen.begin(), fifteen.end(), 1);
    vector<vector<int>> tests = {{1, 2, 3, 4, 5, 6, 7}, {}, {1}, {1, 2, 3}, fifteen};
    for (auto& v : tests) {
        cout << "bfs      : " << byNext(connectBfs(buildPerfect(v))) << "\n";
        cout << "levelWalk: " << byNext(connect(buildPerfect(v))) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Default member initialisers (Node *next = nullptr) keep the constructor tiny.
 * - iota(begin, end, 1) fills 1, 2, 3, ...
 * - A nested for over two pointer chains: outer goes down, inner goes right.
 */
