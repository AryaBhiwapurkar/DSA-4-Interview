/*
 * 0847. Shortest Path Visiting All Nodes  |  Hard  |  Graphs
 * Link: https://leetcode.com/problems/shortest-path-visiting-all-nodes/
 *
 * Problem: Connected undirected graph (n <= 12). Length of the shortest walk that
 *          visits every node; any start/end, revisits allowed.
 *
 * Examples:
 *   [[1,2,3],[0],[0],[0]]                 -> 4
 *   [[1],[0,2,4],[1,3,4],[2],[1,2]]       -> 4
 *   [[]]                                  -> 0
 *   [[1],[0]]                             -> 1
 *   [[1],[0,2],[1,3],[2]]                 -> 3
 *
 * Approaches:
 *   1. All-pairs distances + bitmask DP        O(2^n * n^2) time, O(2^n * n) space
 *   2. Multi-source BFS on (node, mask)  ⭐    O(2^n * n^2) time, O(2^n * n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Graph = vector<vector<int>>;

// ---------- Approach 1: All-pairs Distances + Bitmask DP ----------
int shortestPathLengthDP(const Graph& g) {
    int n = g.size(), all = (1 << n) - 1;
    vector<vector<int>> dist(n, vector<int>(n, INT_MAX));
    for (int s = 0; s < n; s++) {                  // BFS from each node (unit edges)
        queue<int> q;
        q.push(s);
        dist[s][s] = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : g[u])
                if (dist[s][v] == INT_MAX) { dist[s][v] = dist[s][u] + 1; q.push(v); }
        }
    }
    const int INF = 1e9;
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    for (int i = 0; i < n; i++) dp[1 << i][i] = 0;
    for (int mask = 1; mask <= all; mask++)        // supersets are always larger numbers
        for (int i = 0; i < n; i++) {
            if (dp[mask][i] == INF) continue;
            for (int j = 0; j < n; j++) {
                if (mask >> j & 1) continue;
                int nm = mask | 1 << j;
                dp[nm][j] = min(dp[nm][j], dp[mask][i] + dist[i][j]);
            }
        }
    return *min_element(dp[all].begin(), dp[all].end());
}

// ---------- Approach 2: Multi-source BFS on (node, mask) ⭐ ----------
int shortestPathLength(const Graph& graph) {
    int n = graph.size(), all = (1 << n) - 1;
    if (n == 1) return 0;
    vector<vector<bool>> seen(n, vector<bool>(1 << n, false));
    queue<tuple<int, int, int>> q;                 // (node, mask, dist)
    for (int i = 0; i < n; i++) {                  // every node is a possible start
        q.push({i, 1 << i, 0});
        seen[i][1 << i] = true;
    }
    while (!q.empty()) {
        auto [u, mask, d] = q.front();
        q.pop();
        for (int v : graph[u]) {
            int nm = mask | 1 << v;
            if (nm == all) return d + 1;
            if (!seen[v][nm]) {
                seen[v][nm] = true;
                q.push({v, nm, d + 1});
            }
        }
    }
    return -1;                                     // unreachable for a connected graph
}

// ---------- Driver ----------
int main() {
    vector<Graph> tests = {{{1, 2, 3}, {0}, {0}, {0}},
                           {{1}, {0, 2, 4}, {1, 3, 4}, {2}, {1, 2}},
                           {{}},
                           {{1}, {0}},
                           {{1}, {0, 2}, {1, 3}, {2}}};
    for (auto& g : tests) {
        cout << "dp : " << shortestPathLengthDP(g) << "\n";
        cout << "bfs: " << shortestPathLength(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - mask >> j & 1 tests bit j (>> binds tighter than &).
 * - mask | 1 << v sets bit v (<< binds tighter than |).
 * - Iterating masks in increasing order is a valid DP order: a superset is always numerically larger.
 */
