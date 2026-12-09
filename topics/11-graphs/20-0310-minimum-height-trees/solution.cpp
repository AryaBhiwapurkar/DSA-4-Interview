/*
 * 0310. Minimum Height Trees  |  Medium  |  Graphs
 * Link: https://leetcode.com/problems/minimum-height-trees/
 *
 * Problem: In a tree, return all roots that minimise the height (printed sorted).
 *
 * Examples:
 *   n=4, [[1,0],[1,2],[1,3]]                 -> [1]
 *   n=6, [[3,0],[3,1],[3,2],[3,4],[5,4]]     -> [3,4]
 *   n=1, []                                  -> [0]
 *   n=2, [[0,1]]                             -> [0,1]
 *   n=5, [[0,1],[1,2],[2,3],[3,4]]           -> [2]
 *
 * Approaches:
 *   1. BFS from every node      O(n^2) time, O(n) space
 *   2. Leaf trimming  ⭐        O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adjOf(int n, const vector<vector<int>>& edges) {
    vector<vector<int>> adj(n);
    for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
    return adj;
}

// ---------- Approach 1: BFS from Every Node ----------
vector<int> findMinHeightTreesBrute(int n, const vector<vector<int>>& edges) {
    auto adj = adjOf(n, edges);
    vector<int> h(n);
    for (int s = 0; s < n; s++) {
        vector<int> d(n, -1);
        queue<int> q;
        q.push(s);
        d[s] = 0;
        int far = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            far = max(far, d[u]);
            for (int v : adj[u])
                if (d[v] == -1) { d[v] = d[u] + 1; q.push(v); }
        }
        h[s] = far;                            // height when rooted at s
    }
    int best = *min_element(h.begin(), h.end());
    vector<int> res;
    for (int i = 0; i < n; i++)
        if (h[i] == best) res.push_back(i);
    return res;
}

// ---------- Approach 2: Leaf Trimming ⭐ ----------
vector<int> findMinHeightTrees(int n, const vector<vector<int>>& edges) {
    if (n == 1) return {0};
    auto adj = adjOf(n, edges);
    vector<int> deg(n), leaves;
    for (int i = 0; i < n; i++) {
        deg[i] = adj[i].size();
        if (deg[i] == 1) leaves.push_back(i);
    }
    int remaining = n;
    while (remaining > 2) {                    // the centre has 1 or 2 nodes
        remaining -= leaves.size();
        vector<int> next;
        for (int leaf : leaves)
            for (int v : adj[leaf])
                if (--deg[v] == 1) next.push_back(v);   // neighbour just became a leaf
        leaves = next;
    }
    sort(leaves.begin(), leaves.end());
    return leaves;
}

// ---------- Driver ----------
string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<pair<int, vector<vector<int>>>> tests = {{4, {{1, 0}, {1, 2}, {1, 3}}},
                                                    {6, {{3, 0}, {3, 1}, {3, 2}, {3, 4}, {5, 4}}},
                                                    {1, {}},
                                                    {2, {{0, 1}}},
                                                    {5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}}}};
    for (auto& [n, e] : tests) {
        cout << "brute: " << str(findMinHeightTreesBrute(n, e)) << "\n";
        cout << "trim : " << str(findMinHeightTrees(n, e)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Undirected adjacency: push both directions for each edge.
 * - if (--deg[v] == 1) decrements and tests in one step.
 * - remaining -= leaves.size() peels a whole layer before the loop condition is rechecked.
 */
