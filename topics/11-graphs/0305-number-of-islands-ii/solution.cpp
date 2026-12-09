/*
 * 0305. Number of Islands II  |  Hard  |  Graphs  (Premium)
 * Link: https://leetcode.com/problems/number-of-islands-ii/
 *
 * Problem: Add land cells one at a time to an all-water m x n grid; report
 *          the island count after each addition.
 *
 * Examples:
 *   m=3, n=3, [[0,0],[0,1],[1,2],[2,1]]   -> [1,1,2,3]
 *   m=1, n=1, [[0,0]]                     -> [1]
 *   m=3, n=3, [[0,0],[0,1],[1,2],[1,2]]   -> [1,1,2,2]
 *   m=2, n=2, [[0,0],[1,1],[0,1]]         -> [1,2,1]
 *
 * Approaches:
 *   1. Recount with BFS after each add   O(k * mn) time, O(mn) space
 *   2. Union-Find  ⭐                    O(mn + k * alpha) time, O(mn) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

// ---------- Approach 1: Recount with BFS After Each Add ----------
vector<int> numIslands2BFS(int m, int n, const vector<vector<int>>& positions) {
    vector<vector<int>> g(m, vector<int>(n, 0));
    vector<int> res;
    for (auto& p : positions) {
        g[p[0]][p[1]] = 1;
        vector<vector<bool>> seen(m, vector<bool>(n, false));
        int count = 0;
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) {
                if (!g[r][c] || seen[r][c]) continue;
                count++;
                queue<pair<int, int>> q;
                q.push({r, c});
                seen[r][c] = true;
                while (!q.empty()) {
                    auto [x, y] = q.front();
                    q.pop();
                    for (int k = 0; k < 4; k++) {
                        int nx = x + DR[k], ny = y + DC[k];
                        if (nx < 0 || ny < 0 || nx >= m || ny >= n || !g[nx][ny] || seen[nx][ny]) continue;
                        seen[nx][ny] = true;
                        q.push({nx, ny});
                    }
                }
            }
        res.push_back(count);
    }
    return res;
}

// ---------- Approach 2: Union-Find ⭐ ----------
vector<int> numIslands2(int m, int n, const vector<vector<int>>& positions) {
    vector<int> parent(m * n, -1), rank(m * n, 0);   // -1 = water
    function<int(int)> find = [&](int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); };
    vector<int> res;
    int count = 0;
    for (auto& p : positions) {
        int id = p[0] * n + p[1];
        if (parent[id] != -1) { res.push_back(count); continue; }   // already land
        parent[id] = id;
        count++;                                       // new island on its own
        for (int k = 0; k < 4; k++) {
            int r = p[0] + DR[k], c = p[1] + DC[k], nid = r * n + c;
            if (r < 0 || c < 0 || r >= m || c >= n || parent[nid] == -1) continue;
            int a = find(id), b = find(nid);
            if (a == b) continue;                      // already the same island
            if (rank[a] < rank[b]) swap(a, b);
            parent[b] = a;
            if (rank[a] == rank[b]) rank[a]++;
            count--;                                   // two islands merged
        }
        res.push_back(count);
    }
    return res;
}

// ---------- Driver ----------
string str(const vector<int>& v) {
    string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + to_string(v[i]);
    return s + "]";
}

int main() {
    vector<tuple<int, int, vector<vector<int>>>> tests = {{3, 3, {{0, 0}, {0, 1}, {1, 2}, {2, 1}}},
                                                          {1, 1, {{0, 0}}},
                                                          {3, 3, {{0, 0}, {0, 1}, {1, 2}, {1, 2}}},
                                                          {2, 2, {{0, 0}, {1, 1}, {0, 1}}}};
    for (auto& [m, n, pos] : tests) {
        cout << "bfs: " << str(numIslands2BFS(m, n, pos)) << "\n";
        cout << "dsu: " << str(numIslands2(m, n, pos)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Flatten (r, c) to id = r * n + c so the DSU is a plain vector.
 * - parent = -1 doubles as "water"; a land cell is its own root when added.
 * - Union by rank + path compression keeps each operation near O(1).
 */
