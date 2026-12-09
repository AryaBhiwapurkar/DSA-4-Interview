/*
 * 0542. 01 Matrix  |  Medium  |  Graphs
 * Link: https://leetcode.com/problems/01-matrix/
 *
 * Problem: For each cell, the 4-directional distance to the nearest 0.
 *
 * Examples:
 *   [[0,0,0],[0,1,0],[0,0,0]]   -> [[0,0,0],[0,1,0],[0,0,0]]
 *   [[0,0,0],[0,1,0],[1,1,1]]   -> [[0,0,0],[0,1,0],[1,2,1]]
 *   [[1,1,1],[1,1,1],[1,1,0]]   -> [[4,3,2],[3,2,1],[2,1,0]]
 *   [[0]]                       -> [[0]]
 *
 * Approaches:
 *   1. BFS from each 1             O((mn)^2) time, O(mn) space
 *   2. Multi-source BFS  ⭐        O(mn) time, O(mn) space   <- go-to
 *   3. Two-pass DP                 O(mn) time, O(1) extra
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;
const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

// ---------- Approach 1: BFS from Each 1 ----------
Grid updateMatrixBrute(const Grid& mat) {
    int m = mat.size(), n = mat[0].size();
    Grid res(m, vector<int>(n, 0));
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            if (mat[r][c] == 0) continue;
            vector<vector<int>> d(m, vector<int>(n, -1));
            queue<pair<int, int>> q;
            q.push({r, c});
            d[r][c] = 0;
            while (!q.empty()) {
                auto [x, y] = q.front();
                q.pop();
                if (mat[x][y] == 0) { res[r][c] = d[x][y]; break; }   // first 0 reached is nearest
                for (int k = 0; k < 4; k++) {
                    int nx = x + DR[k], ny = y + DC[k];
                    if (nx < 0 || ny < 0 || nx >= m || ny >= n || d[nx][ny] != -1) continue;
                    d[nx][ny] = d[x][y] + 1;
                    q.push({nx, ny});
                }
            }
        }
    return res;
}

// ---------- Approach 2: Multi-source BFS ⭐ ----------
Grid updateMatrix(const Grid& mat) {
    int m = mat.size(), n = mat[0].size();
    Grid dist(m, vector<int>(n, -1));          // -1 = not reached yet (0 is a real distance)
    queue<pair<int, int>> q;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++)
            if (mat[r][c] == 0) { dist[r][c] = 0; q.push({r, c}); }   // every zero is a source
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int k = 0; k < 4; k++) {
            int nr = r + DR[k], nc = c + DC[k];
            if (nr < 0 || nc < 0 || nr >= m || nc >= n || dist[nr][nc] != -1) continue;
            dist[nr][nc] = dist[r][c] + 1;     // first assignment is the shortest
            q.push({nr, nc});
        }
    }
    return dist;
}

// ---------- Approach 3: Two-pass DP ----------
Grid updateMatrixDP(Grid d) {
    int m = d.size(), n = d[0].size(), INF = m + n;   // safe "infinity": no overflow on +1
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            if (d[r][c] == 0) continue;
            d[r][c] = INF;
            if (r > 0) d[r][c] = min(d[r][c], d[r - 1][c] + 1);
            if (c > 0) d[r][c] = min(d[r][c], d[r][c - 1] + 1);
        }
    for (int r = m - 1; r >= 0; r--)
        for (int c = n - 1; c >= 0; c--) {
            if (r < m - 1) d[r][c] = min(d[r][c], d[r + 1][c] + 1);
            if (c < n - 1) d[r][c] = min(d[r][c], d[r][c + 1] + 1);
        }
    return d;
}

// ---------- Driver ----------
string str(const Grid& g) {
    string s = "[";
    for (size_t i = 0; i < g.size(); i++) {
        s += i ? ",[" : "[";
        for (size_t j = 0; j < g[i].size(); j++) s += (j ? "," : "") + to_string(g[i][j]);
        s += "]";
    }
    return s + "]";
}

int main() {
    vector<Grid> tests = {{{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}, {{0, 0, 0}, {0, 1, 0}, {1, 1, 1}},
                          {{1, 1, 1}, {1, 1, 1}, {1, 1, 0}}, {{0}}};
    for (auto& g : tests) {
        cout << "brute: " << str(updateMatrixBrute(g)) << "\n";
        cout << "bfs  : " << str(updateMatrix(g)) << "\n";
        cout << "dp   : " << str(updateMatrixDP(g)) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Grid(m, vector<int>(n, -1)) builds an m x n matrix filled with -1.
 * - Pushing every source before the loop is all "multi-source" means.
 * - Passing Grid by value (updateMatrixDP(Grid d)) gives a working copy.
 */
