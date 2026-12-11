/*
 * 0797. All Paths From Source to Target  |  Medium  |  Backtracking
 * Link: https://leetcode.com/problems/all-paths-from-source-to-target/
 *
 * Problem: In a DAG given as an adjacency list, list every path from node 0
 *          to node n-1 (any order; printed sorted).
 *
 * Examples:
 *   [[1,2],[3],[3],[]]                    -> [[0,1,3],[0,2,3]]
 *   [[4,3,1],[3,2,4],[3],[4],[]]          -> [[0,1,2,3,4],[0,1,3,4],[0,1,4],[0,3,4],[0,4]]
 *   [[1],[]]                              -> [[0,1]]
 *   [[2],[2],[]]                          -> [[0,2]]
 *   [[1,2,3],[2,3],[3],[]]                -> [[0,1,2,3],[0,1,3],[0,2,3],[0,3]]
 *
 * Approaches:
 *   1. BFS of partial paths         O(2^n * n) time, O(2^n * n) space
 *   2. DFS backtracking  ⭐         O(2^n * n) time, O(n) extra space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Paths = vector<vector<int>>;

// ---------- Approach 1: BFS of Partial Paths ----------
Paths allPathsBFS(const vector<vector<int>>& g) {
    int target = g.size() - 1;
    Paths res;
    queue<vector<int>> q;
    q.push({0});
    while (!q.empty()) {
        vector<int> path = q.front();
        q.pop();
        if (path.back() == target) { res.push_back(path); continue; }
        for (int v : g[path.back()]) {
            path.push_back(v);
            q.push(path);                    // queue holds its own copy
            path.pop_back();
        }
    }
    return res;
}

// ---------- Approach 2: DFS Backtracking ⭐ ----------
void dfs(const vector<vector<int>>& g, int u, vector<int>& path, Paths& res) {
    if (u == (int)g.size() - 1) { res.push_back(path); return; }   // copy at the target
    for (int v : g[u]) {
        path.push_back(v);
        dfs(g, v, path, res);                // DAG: no visited set needed
        path.pop_back();
    }
}

Paths allPathsSourceTarget(const vector<vector<int>>& graph) {
    Paths res;
    vector<int> path = {0};
    dfs(graph, 0, path, res);
    return res;
}

// ---------- Driver ----------
string str(Paths p) {
    sort(p.begin(), p.end());                // any order is valid; sort to compare
    string s = "[";
    for (size_t i = 0; i < p.size(); i++) {
        s += i ? ",[" : "[";
        for (size_t j = 0; j < p[i].size(); j++) s += (j ? "," : "") + to_string(p[i][j]);
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<vector<vector<int>>> tests = {{{1, 2}, {3}, {3}, {}}, {{4, 3, 1}, {3, 2, 4}, {3}, {4}, {}}, {{1}, {}},
                                         {{2}, {2}, {}}, {{1, 2, 3}, {2, 3}, {3}, {}}};
    for (auto& g : tests) {
        cout << "bfs: " << str(allPathsBFS(g)) << "\n";
        cout << "dfs: " << str(allPathsSourceTarget(g)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - res.push_back(path) copies the vector, so later pops don't change saved paths.
 * - q.push(path) also copies; push_back/pop_back around it reuses one buffer.
 * - sort on vector<vector<int>> compares lexicographically.
 */
