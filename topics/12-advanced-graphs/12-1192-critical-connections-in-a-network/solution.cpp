/*
 * 1192. Critical Connections in a Network  |  Hard  |  Advanced Graphs
 * Link: https://leetcode.com/problems/critical-connections-in-a-network/
 *
 * Problem: All bridges of a connected undirected graph (printed as [min,max], sorted).
 *
 * Examples:
 *   n=4, [[0,1],[1,2],[2,0],[1,3]]                          -> [[1,3]]
 *   n=2, [[0,1]]                                            -> [[0,1]]
 *   n=5, [[0,1],[1,2],[2,0],[1,3],[3,4]]                    -> [[1,3],[3,4]]
 *   n=6, [[0,1],[1,2],[2,0],[3,4],[4,5],[5,3],[2,3]]        -> [[2,3]]
 *
 * Approaches:
 *   1. Remove each edge, check connectivity   O(E * (V + E)) time, O(V + E) space
 *   2. Tarjan's bridges  ⭐                   O(V + E) time, O(V + E) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> normalised(vector<vector<int>> es) {
    for (auto& e : es)
        if (e[0] > e[1]) swap(e[0], e[1]);
    sort(es.begin(), es.end());
    return es;
}

// ---------- Approach 1: Remove Each Edge, Check Connectivity ----------
vector<vector<int>> criticalConnectionsBrute(int n, const vector<vector<int>>& conns) {
    vector<vector<int>> res;
    for (size_t skip = 0; skip < conns.size(); skip++) {
        vector<vector<int>> adj(n);
        for (size_t i = 0; i < conns.size(); i++)
            if (i != skip) { adj[conns[i][0]].push_back(conns[i][1]); adj[conns[i][1]].push_back(conns[i][0]); }
        vector<bool> seen(n, false);
        queue<int> q;
        q.push(0);
        seen[0] = true;
        int reached = 1;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u])
                if (!seen[v]) { seen[v] = true; reached++; q.push(v); }
        }
        if (reached < n) res.push_back(conns[skip]);   // removing it disconnected something
    }
    return normalised(res);
}

// ---------- Approach 2: Tarjan's Bridges ⭐ ----------
struct Tarjan {
    vector<vector<pair<int, int>>> adj;        // (neighbour, edge id)
    vector<int> disc, low;
    vector<vector<int>> bridges;
    int timer = 0;
    Tarjan(int n, const vector<vector<int>>& conns) : adj(n), disc(n, -1), low(n, 0) {
        for (int i = 0; i < (int)conns.size(); i++) {
            adj[conns[i][0]].push_back({conns[i][1], i});
            adj[conns[i][1]].push_back({conns[i][0], i});
        }
    }
    void dfs(int u, int parentEdge) {
        disc[u] = low[u] = timer++;
        for (auto [v, id] : adj[u]) {
            if (id == parentEdge) continue;    // don't climb back through the tree edge itself
            if (disc[v] == -1) {
                dfs(v, id);
                low[u] = min(low[u], low[v]);
                if (low[v] > disc[u]) bridges.push_back({u, v});   // v's subtree can't reach u or above
            } else {
                low[u] = min(low[u], disc[v]); // back edge
            }
        }
    }
};

vector<vector<int>> criticalConnections(int n, const vector<vector<int>>& connections) {
    Tarjan t(n, connections);
    t.dfs(0, -1);                              // graph is connected
    return normalised(t.bridges);
}

// ---------- Driver ----------
string str(const vector<vector<int>>& r) {
    string s = "[";
    for (size_t i = 0; i < r.size(); i++) s += (i ? ",[" : "[") + to_string(r[i][0]) + "," + to_string(r[i][1]) + "]";
    return s + "]";
}

int main() {
    vector<pair<int, vector<vector<int>>>> tests = {{4, {{0, 1}, {1, 2}, {2, 0}, {1, 3}}},
                                                    {2, {{0, 1}}},
                                                    {5, {{0, 1}, {1, 2}, {2, 0}, {1, 3}, {3, 4}}},
                                                    {6, {{0, 1}, {1, 2}, {2, 0}, {3, 4}, {4, 5}, {5, 3}, {2, 3}}}};
    for (auto& [n, c] : tests) {
        cout << "brute : " << str(criticalConnectionsBrute(n, c)) << "\n";
        cout << "tarjan: " << str(criticalConnections(n, c)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - disc[u] = low[u] = timer++ stamps both with the same time, then advances the clock.
 * - Store (neighbour, edge id) so the parent edge is skipped by id, which is safe with parallel edges.
 * - Bridges need strict >; articulation points use >= (with a root special case).
 */
