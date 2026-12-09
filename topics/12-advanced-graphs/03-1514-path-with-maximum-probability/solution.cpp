/*
 * 1514. Path with Maximum Probability  |  Medium  |  Advanced Graphs
 * Link: https://leetcode.com/problems/path-with-maximum-probability/
 *
 * Problem: Undirected graph with edge success probabilities; max product of
 *          probabilities on a path start -> end (0 if unreachable).
 *
 * Examples:
 *   n=3, [[0,1],[1,2],[0,2]], [0.5,0.5,0.2], 0 -> 2                      -> 0.25000
 *   n=3, [[0,1],[1,2],[0,2]], [0.5,0.5,0.3], 0 -> 2                      -> 0.30000
 *   n=3, [[0,1]],             [0.5],         0 -> 2                      -> 0.00000
 *   n=5, [[0,1],[1,4],[0,2],[2,3],[3,4]], [0.5,0.5,0.9,0.9,0.9], 0 -> 4  -> 0.72900
 *
 * Approaches:
 *   1. Bellman-Ford relaxation           O(V * E) time, O(V) space
 *   2. Dijkstra with a max-heap  ⭐      O(E log V) time, O(V + E) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Bellman-Ford Relaxation ----------
double maxProbabilityBF(int n, const vector<vector<int>>& edges, const vector<double>& p, int start, int end) {
    vector<double> best(n, 0.0);
    best[start] = 1.0;
    for (int round = 0; round < n - 1; round++) {
        bool changed = false;
        for (size_t i = 0; i < edges.size(); i++) {
            int a = edges[i][0], b = edges[i][1];
            if (best[a] * p[i] > best[b]) { best[b] = best[a] * p[i]; changed = true; }   // both directions
            if (best[b] * p[i] > best[a]) { best[a] = best[b] * p[i]; changed = true; }
        }
        if (!changed) break;                   // converged early
    }
    return best[end];
}

// ---------- Approach 2: Dijkstra with a Max-heap ⭐ ----------
double maxProbability(int n, const vector<vector<int>>& edges, const vector<double>& succProb, int start, int end) {
    vector<vector<pair<int, double>>> adj(n);
    for (size_t i = 0; i < edges.size(); i++) {
        adj[edges[i][0]].push_back({edges[i][1], succProb[i]});
        adj[edges[i][1]].push_back({edges[i][0], succProb[i]});
    }
    vector<double> best(n, 0.0);
    priority_queue<pair<double, int>> pq;      // max-heap on probability
    best[start] = 1.0;
    pq.push({1.0, start});
    while (!pq.empty()) {
        auto [prob, u] = pq.top();
        pq.pop();
        if (u == end) return prob;             // first pop of end is optimal
        if (prob < best[u]) continue;          // stale entry
        for (auto [v, w] : adj[u])
            if (prob * w > best[v]) {          // multiply, never increases
                best[v] = prob * w;
                pq.push({best[v], v});
            }
    }
    return 0.0;
}

// ---------- Driver ----------
int main() {
    vector<tuple<int, vector<vector<int>>, vector<double>, int, int>> tests = {
        {3, {{0, 1}, {1, 2}, {0, 2}}, {0.5, 0.5, 0.2}, 0, 2},
        {3, {{0, 1}, {1, 2}, {0, 2}}, {0.5, 0.5, 0.3}, 0, 2},
        {3, {{0, 1}}, {0.5}, 0, 2},
        {5, {{0, 1}, {1, 4}, {0, 2}, {2, 3}, {3, 4}}, {0.5, 0.5, 0.9, 0.9, 0.9}, 0, 4}};
    cout << fixed << setprecision(5);
    for (auto& [n, e, p, s, t] : tests) {
        cout << "bellman : " << maxProbabilityBF(n, e, p, s, t) << "\n";
        cout << "dijkstra: " << maxProbability(n, e, p, s, t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - priority_queue<pair<double,int>> is already a max-heap (no comparator needed).
 * - for (auto [v, w] : adj[u]) unpacks (neighbour, probability) pairs.
 * - cout << fixed << setprecision(5) prints 0.25000.
 */
