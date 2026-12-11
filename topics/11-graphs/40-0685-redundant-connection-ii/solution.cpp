/*
 * 0685. Redundant Connection II  |  Hard  |  Graphs
 * Link: https://leetcode.com/problems/redundant-connection-ii/
 *
 * Problem: Rooted tree on 1..n plus one extra directed edge [parent, child].
 *          Return the edge to remove (the last valid one in input order).
 *
 * Examples:
 *   [[1,2],[1,3],[2,3]]                  -> [2,3]
 *   [[1,2],[2,3],[3,4],[4,1],[1,5]]      -> [4,1]
 *   [[2,1],[3,1],[4,2],[1,4]]            -> [2,1]
 *   [[1,2],[2,3],[1,3]]                  -> [1,3]
 *
 * Approaches:
 *   1. Try removing each edge (last first)   O(n^2) time, O(n) space
 *   2. Candidates + Union-Find  ⭐           O(n * alpha(n)) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Edges = vector<vector<int>>;

// ---------- Approach 1: Try Removing Each Edge (Last First) ----------
bool isRootedTree(int n, const Edges& edges, int skip) {
    vector<int> parent(n + 1, 0);
    vector<vector<int>> children(n + 1);
    for (int i = 0; i < (int)edges.size(); i++) {
        if (i == skip) continue;
        int u = edges[i][0], v = edges[i][1];
        if (parent[v]) return false;              // second parent
        parent[v] = u;
        children[u].push_back(v);
    }
    int root = 0;
    for (int v = 1; v <= n; v++)
        if (!parent[v]) {
            if (root) return false;               // two roots
            root = v;
        }
    if (!root) return false;
    int reached = 0;                              // all nodes reachable from the root?
    queue<int> q;
    q.push(root);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        reached++;
        for (int v : children[u]) q.push(v);
        if (reached > n) return false;            // cycle guard
    }
    return reached == n;
}

vector<int> findRedundantDirectedConnectionBrute(const Edges& edges) {
    int n = edges.size();
    for (int i = n - 1; i >= 0; i--)
        if (isRootedTree(n, edges, i)) return edges[i];
    return {};
}

// ---------- Approach 2: Candidates + Union-Find ⭐ ----------
struct DSU {
    vector<int> p;
    DSU(int n) : p(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;                 // already connected: cycle
        p[a] = b;
        return true;
    }
};

vector<int> findRedundantDirectedConnection(const Edges& edges) {
    int n = edges.size();
    vector<int> parent(n + 1, 0), cand1, cand2;
    for (auto& e : edges) {
        if (parent[e[1]]) {                       // second parent found
            cand1 = {parent[e[1]], e[1]};
            cand2 = e;
        } else {
            parent[e[1]] = e[0];                  // keep the first parent for cand1
        }
    }
    DSU d(n + 1);
    for (auto& e : edges) {
        if (!cand2.empty() && e == cand2) continue;   // pretend the later edge is gone
        if (!d.unite(e[0], e[1])) return cand1.empty() ? e : cand1;
    }
    return cand2;                                 // no cycle left: the later edge was the extra one
}

// ---------- Driver ----------
int main() {
    vector<Edges> tests = {{{1, 2}, {1, 3}, {2, 3}},
                           {{1, 2}, {2, 3}, {3, 4}, {4, 1}, {1, 5}},
                           {{2, 1}, {3, 1}, {4, 2}, {1, 4}},
                           {{1, 2}, {2, 3}, {1, 3}}};
    for (auto& e : tests) {
        auto a = findRedundantDirectedConnectionBrute(e), b = findRedundantDirectedConnection(e);
        cout << "brute: [" << a[0] << "," << a[1] << "]\n";
        cout << "dsu  : [" << b[0] << "," << b[1] << "]\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - e == cand2 compares two vector<int> element-wise.
 * - cand1 = {parent[v], v}; assigns a brace list to an existing vector.
 * - p[x] = find(p[x]) inside the return compresses the path on the way back.
 */
