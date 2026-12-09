/*
 * 0785. Is Graph Bipartite?  |  Medium  |  Graphs
 * Link: https://leetcode.com/problems/is-graph-bipartite/
 *
 * Problem: Can the nodes of an undirected graph (adjacency list) be split into
 *          two sets with every edge crossing between them?
 *
 * Examples:
 *   [[1,2,3],[0,2],[0,1,3],[0,2]]        -> false
 *   [[1,3],[0,2],[1,3],[0,2]]            -> true
 *   [[],[2],[1],[]]                      -> true
 *   [[1],[0],[3,4],[2,4],[2,3]]          -> false
 *
 * Approaches:
 *   1. Union-Find             O(E * alpha(V)) time, O(V) space
 *   2. BFS colouring  ⭐      O(V + E) time, O(V) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Union-Find ----------
bool isBipartiteDSU(const vector<vector<int>>& g) {
    int n = g.size();
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    for (int u = 0; u < n; u++) {
        for (int v : g[u]) {
            if (find(u) == find(v)) return false;   // u and a neighbour forced to the same side
            p[find(v)] = find(g[u][0]);            // all neighbours of u share a side
        }
    }
    return true;
}

// ---------- Approach 2: BFS Colouring ⭐ ----------
bool isBipartite(const vector<vector<int>>& graph) {
    int n = graph.size();
    vector<int> color(n, -1);                  // -1 = uncoloured
    for (int s = 0; s < n; s++) {
        if (color[s] != -1) continue;          // every component needs its own start
        color[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : graph[u]) {
                if (color[v] == -1) {
                    color[v] = 1 - color[u];
                    q.push(v);
                } else if (color[v] == color[u]) {
                    return false;              // edge inside one colour: odd cycle
                }
            }
        }
    }
    return true;
}

// ---------- Driver ----------
int main() {
    vector<vector<vector<int>>> tests = {{{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}},
                                         {{1, 3}, {0, 2}, {1, 3}, {0, 2}},
                                         {{}, {2}, {1}, {}},
                                         {{1}, {0}, {3, 4}, {2, 4}, {2, 3}}};
    cout << boolalpha;
    for (auto& g : tests) {
        cout << "dsu: " << isBipartiteDSU(g) << "\n";
        cout << "bfs: " << isBipartite(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - 1 - color[u] flips between colours 0 and 1.
 * - function<int(int)> find = [&](int x) {...} is a recursive lambda for DSU find.
 * - vector<int> color(n, -1) uses -1 so both 0 and 1 are real colours.
 */
