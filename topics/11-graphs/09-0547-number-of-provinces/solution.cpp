/*
 * 0547. Number of Provinces  |  Medium  |  Graphs
 * Link: https://leetcode.com/problems/number-of-provinces/
 *
 * Problem: Count connected components given an n x n adjacency matrix.
 *
 * Examples:
 *   [[1,1,0],[1,1,0],[0,0,1]]                     -> 2
 *   [[1,0,0],[0,1,0],[0,0,1]]                     -> 3
 *   [[1]]                                         -> 1
 *   [[1,0,0,1],[0,1,1,0],[0,1,1,1],[1,0,1,1]]     -> 1
 *
 * Approaches:
 *   1. DFS  ⭐         O(n^2) time, O(n) space   <- go-to
 *   2. Union-Find      O(n^2 * alpha(n)) time, O(n) space
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: DFS ⭐ ----------
void dfs(const vector<vector<int>>& g, int u, vector<bool>& seen) {
    seen[u] = true;
    for (int v = 0; v < (int)g.size(); v++)
        if (g[u][v] && !seen[v]) dfs(g, v, seen);   // row u lists u's neighbours
}

int findCircleNum(const vector<vector<int>>& isConnected) {
    int n = isConnected.size(), provinces = 0;
    vector<bool> seen(n, false);
    for (int i = 0; i < n; i++)
        if (!seen[i]) {
            provinces++;                       // new component starts here
            dfs(isConnected, i, seen);
        }
    return provinces;
}

// ---------- Approach 2: Union-Find ----------
struct DSU {
    vector<int> p, rank;
    DSU(int n) : p(n), rank(n, 0) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }   // path compression
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (rank[a] < rank[b]) swap(a, b);
        p[b] = a;
        if (rank[a] == rank[b]) rank[a]++;
        return true;
    }
};

int findCircleNumDSU(const vector<vector<int>>& g) {
    int n = g.size(), comps = n;
    DSU d(n);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)        // upper triangle: matrix is symmetric
            if (g[i][j] && d.unite(i, j)) comps--;
    return comps;
}

// ---------- Driver ----------
int main() {
    vector<vector<vector<int>>> tests = {{{1, 1, 0}, {1, 1, 0}, {0, 0, 1}},
                                         {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}},
                                         {{1}},
                                         {{1, 0, 0, 1}, {0, 1, 1, 0}, {0, 1, 1, 1}, {1, 0, 1, 1}}};
    for (auto& g : tests) {
        cout << "dfs: " << findCircleNum(g) << "\n";
        cout << "dsu: " << findCircleNumDSU(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - p[x] = find(p[x]) inside the return compresses the path while recursing.
 * - iota fills the parent array with 0..n-1 (each node its own root).
 * - Loop j from i + 1 to visit each undirected pair once.
 */
