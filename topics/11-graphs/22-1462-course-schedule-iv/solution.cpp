/*
 * 1462. Course Schedule IV  |  Medium  |  Graphs
 * Link: https://leetcode.com/problems/course-schedule-iv/
 *
 * Problem: For each query [u, v], is u a (direct or indirect) prerequisite of v?
 *
 * Examples:
 *   n=2, [[1,0]],               [[0,1],[1,0]]          -> [false,true]
 *   n=2, [],                    [[1,0],[0,1]]          -> [false,false]
 *   n=3, [[1,2],[1,0],[2,0]],   [[1,0],[1,2]]          -> [true,true]
 *   n=4, [[0,1],[1,2],[2,3]],   [[0,3],[3,0],[1,3]]    -> [true,false,true]
 *
 * Approaches:
 *   1. DFS per query                  O(q * (n + E)) time, O(n + E) space
 *   2. Floyd-Warshall closure  ⭐     O(n^3 + q) time, O(n^2) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: DFS per Query ----------
bool reaches(const vector<vector<int>>& adj, int u, int target, vector<bool>& seen) {
    if (u == target) return true;
    seen[u] = true;
    for (int v : adj[u])
        if (!seen[v] && reaches(adj, v, target, seen)) return true;
    return false;
}

vector<bool> checkIfPrerequisiteDFS(int n, const vector<vector<int>>& pre, const vector<vector<int>>& queries) {
    vector<vector<int>> adj(n);
    for (auto& e : pre) adj[e[0]].push_back(e[1]);   // a -> b: a comes first
    vector<bool> res;
    for (auto& q : queries) {
        vector<bool> seen(n, false);
        res.push_back(reaches(adj, q[0], q[1], seen));
    }
    return res;
}

// ---------- Approach 2: Floyd-Warshall Closure ⭐ ----------
vector<bool> checkIfPrerequisite(int n, const vector<vector<int>>& prerequisites, const vector<vector<int>>& queries) {
    vector<vector<bool>> reach(n, vector<bool>(n, false));
    for (auto& e : prerequisites) reach[e[0]][e[1]] = true;
    for (int k = 0; k < n; k++)                // k outermost: paths through 0..k are done
        for (int i = 0; i < n; i++)
            if (reach[i][k])
                for (int j = 0; j < n; j++)
                    if (reach[k][j]) reach[i][j] = true;
    vector<bool> res;
    for (auto& q : queries) res.push_back(reach[q[0]][q[1]]);
    return res;
}

// ---------- Driver ----------
string str(const vector<bool>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += string(i ? "," : "") + (v[i] ? "true" : "false");
    return s + "]";
}

int main() {
    vector<tuple<int, vector<vector<int>>, vector<vector<int>>>> tests = {
        {2, {{1, 0}}, {{0, 1}, {1, 0}}},
        {2, {}, {{1, 0}, {0, 1}}},
        {3, {{1, 2}, {1, 0}, {2, 0}}, {{1, 0}, {1, 2}}},
        {4, {{0, 1}, {1, 2}, {2, 3}}, {{0, 3}, {3, 0}, {1, 3}}}};
    for (auto& [n, pre, qs] : tests) {
        cout << "dfs  : " << str(checkIfPrerequisiteDFS(n, pre, qs)) << "\n";
        cout << "floyd: " << str(checkIfPrerequisite(n, pre, qs)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<vector<bool>> reach(n, vector<bool>(n, false)) is the closure matrix.
 * - Hoisting `if (reach[i][k])` out of the j loop skips whole rows cheaply.
 * - For larger n, bitset<N> rows make the inner loop a single OR: row[i] |= row[k].
 */
