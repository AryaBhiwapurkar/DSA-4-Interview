/*
 * 1135. Connecting Cities With Minimum Cost  |  Medium  |  Advanced Graphs  (Premium)
 * Link: https://leetcode.com/problems/connecting-cities-with-minimum-cost/
 *
 * Problem: Cities 1..n, undirected weighted connections. Min total cost so all
 *          cities are connected, or -1 if impossible.
 *
 * Examples:
 *   n=3, [[1,2,5],[1,3,6],[2,3,1]]               -> 6
 *   n=4, [[1,2,3],[3,4,4]]                       -> -1
 *   n=4, [[1,2,3],[2,3,1],[3,4,4],[1,4,2]]       -> 6
 *   n=1, []                                      -> 0
 *
 * Approaches:
 *   1. Prim with a min-heap          O(E log E) time, O(n + E) space
 *   2. Kruskal + Union-Find  ⭐      O(E log E) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Prim with a Min-heap ----------
int minimumCostPrim(int n, const vector<vector<int>>& connections) {
    vector<vector<pair<int, int>>> adj(n + 1);   // (cost, neighbour)
    for (auto& e : connections) {
        adj[e[0]].push_back({e[2], e[1]});
        adj[e[1]].push_back({e[2], e[0]});
    }
    vector<bool> seen(n + 1, false);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, 1});
    int total = 0, visited = 0;
    while (!pq.empty() && visited < n) {
        auto [cost, u] = pq.top();
        pq.pop();
        if (seen[u]) continue;                    // a cheaper edge already reached u
        seen[u] = true;
        total += cost;
        visited++;
        for (auto [w, v] : adj[u])
            if (!seen[v]) pq.push({w, v});
    }
    return visited == n ? total : -1;
}

// ---------- Approach 2: Kruskal + Union-Find ⭐ ----------
struct DSU {
    vector<int> p, r;
    DSU(int n) : p(n), r(n, 0) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;                 // already connected: edge would close a cycle
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
        return true;
    }
};

int minimumCost(int n, vector<vector<int>> connections) {
    sort(connections.begin(), connections.end(), [](auto& a, auto& b) { return a[2] < b[2]; });
    DSU dsu(n + 1);                               // cities are 1-indexed
    int total = 0, used = 0;
    for (auto& e : connections) {
        if (used == n - 1) break;
        if (dsu.unite(e[0], e[1])) { total += e[2]; used++; }
    }
    return used == n - 1 ? total : -1;
}

// ---------- Driver ----------
int main() {
    vector<pair<int, vector<vector<int>>>> tests = {{3, {{1, 2, 5}, {1, 3, 6}, {2, 3, 1}}},
                                                    {4, {{1, 2, 3}, {3, 4, 4}}},
                                                    {4, {{1, 2, 3}, {2, 3, 1}, {3, 4, 4}, {1, 4, 2}}},
                                                    {1, {}}};
    for (auto& [n, c] : tests) {
        cout << "prim   : " << minimumCostPrim(n, c) << "\n";
        cout << "kruskal: " << minimumCost(n, c) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - sort with a lambda on e[2] orders edges by cost.
 * - iota(p.begin(), p.end(), 0) makes every node its own parent.
 * - priority_queue<pair<int,int>, vector<...>, greater<>> is a min-heap on cost.
 */
