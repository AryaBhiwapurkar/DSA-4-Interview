/*
 * 0886. Possible Bipartition  |  Medium  |  Graphs
 * Link: https://leetcode.com/problems/possible-bipartition/
 *
 * Problem: People 1..n; each dislike pair must be in different groups.
 *          Can everyone be split into two groups?
 *
 * Examples:
 *   n=4, [[1,2],[1,3],[2,4]]                  -> true
 *   n=3, [[1,2],[1,3],[2,3]]                  -> false
 *   n=5, [[1,2],[2,3],[3,4],[4,5],[1,5]]      -> false   (odd cycle of length 5)
 *   n=1, []                                   -> true
 *   n=6, [[1,2],[3,4],[4,5],[5,6],[3,6]]      -> true    (two components, even cycle)
 *
 * Approaches:
 *   1. Union-Find                 O((n + E) α(n)) time, O(n + E) space
 *   2. BFS colouring  ⭐          O(n + E) time, O(n + E) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> buildAdj(int n, const vector<vector<int>>& dislikes) {
    vector<vector<int>> adj(n + 1);            // people are 1-indexed
    for (auto& d : dislikes) {
        adj[d[0]].push_back(d[1]);
        adj[d[1]].push_back(d[0]);             // dislikes are mutual
    }
    return adj;
}

// ---------- Approach 1: Union-Find ----------
bool possibleBipartitionDSU(int n, const vector<vector<int>>& dislikes) {
    auto adj = buildAdj(n, dislikes);
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    for (int u = 1; u <= n; u++)
        for (int v : adj[u]) {
            if (find(u) == find(v)) return false;   // u and someone it dislikes in one group
            p[find(v)] = find(adj[u][0]);           // all of u's enemies share the other group
        }
    return true;
}

// ---------- Approach 2: BFS Colouring ⭐ ----------
bool possibleBipartition(int n, const vector<vector<int>>& dislikes) {
    auto adj = buildAdj(n, dislikes);
    vector<int> color(n + 1, -1);
    for (int s = 1; s <= n; s++) {
        if (color[s] != -1) continue;          // colour every component
        queue<int> q;
        q.push(s);
        color[s] = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (color[v] == -1) {
                    color[v] = 1 - color[u];
                    q.push(v);
                } else if (color[v] == color[u]) {
                    return false;              // odd cycle
                }
            }
        }
    }
    return true;
}

// ---------- Driver ----------
int main() {
    vector<pair<int, vector<vector<int>>>> tests = {{4, {{1, 2}, {1, 3}, {2, 4}}},
                                                    {3, {{1, 2}, {1, 3}, {2, 3}}},
                                                    {5, {{1, 2}, {2, 3}, {3, 4}, {4, 5}, {1, 5}}},
                                                    {1, {}},
                                                    {6, {{1, 2}, {3, 4}, {4, 5}, {5, 6}, {3, 6}}}};
    cout << boolalpha;
    for (auto& [n, d] : tests) {
        cout << "dsu: " << possibleBipartitionDSU(n, d) << "\n";
        cout << "bfs: " << possibleBipartition(n, d) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<vector<int>> adj(n + 1) sizes for 1-indexed nodes.
 * - color[v] = 1 - color[u] flips between 0 and 1.
 * - function<int(int)> lets a lambda call itself (recursive find).
 */
