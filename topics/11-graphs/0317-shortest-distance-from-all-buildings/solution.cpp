/*
 * 0317. Shortest Distance from All Buildings  |  Hard  |  Graphs  (Premium)
 * Link: https://leetcode.com/problems/shortest-distance-from-all-buildings/
 *
 * Problem: 0 empty, 1 building, 2 obstacle. Min total walking distance from an
 *          empty cell to all buildings (through empty cells only); -1 if none.
 *
 * Examples:
 *   [[1,0,2,0,1],[0,0,0,0,0],[0,0,1,0,0]]   -> 7
 *   [[1,0]]                                 -> 1
 *   [[1]]                                   -> -1
 *   [[1,2,0]]                               -> -1
 *   [[1,0,1]]                               -> 2
 *
 * Approaches:
 *   1. BFS from each empty cell        O(E * mn) time, O(mn) space
 *   2. BFS from each building  ⭐      O(B * mn) time, O(mn) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;
const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

// BFS from (sr, sc) through empty cells; calls visit(r, c, d) for every cell reached at distance d.
template <class F> void bfs(const Grid& g, int sr, int sc, F visit) {
    int m = g.size(), n = g[0].size();
    vector<vector<int>> d(m, vector<int>(n, -1));
    queue<pair<int, int>> q;
    q.push({sr, sc});
    d[sr][sc] = 0;
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int k = 0; k < 4; k++) {
            int nr = r + DR[k], nc = c + DC[k];
            if (nr < 0 || nc < 0 || nr >= m || nc >= n || d[nr][nc] != -1) continue;
            d[nr][nc] = d[r][c] + 1;
            visit(nr, nc, d[nr][nc]);
            if (g[nr][nc] == 0) q.push({nr, nc});   // only empty land is walkable
        }
    }
}

// ---------- Approach 1: BFS from Each Empty Cell ----------
int shortestDistanceFromEmpty(const Grid& g) {
    int m = g.size(), n = g[0].size(), buildings = 0, best = INT_MAX;
    for (auto& row : g) buildings += count(row.begin(), row.end(), 1);
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            if (g[r][c] != 0) continue;
            int sum = 0, seen = 0;
            bfs(g, r, c, [&](int x, int y, int d) {
                if (g[x][y] == 1) { sum += d; seen++; }   // buildings are endpoints
            });
            if (seen == buildings) best = min(best, sum);
        }
    return best == INT_MAX ? -1 : best;
}

// ---------- Approach 2: BFS from Each Building ⭐ ----------
int shortestDistance(const Grid& grid) {
    int m = grid.size(), n = grid[0].size(), buildings = 0;
    Grid total(m, vector<int>(n, 0)), reach(m, vector<int>(n, 0));
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++)
            if (grid[r][c] == 1) {
                buildings++;
                bfs(grid, r, c, [&](int x, int y, int d) {
                    if (grid[x][y] == 0) { total[x][y] += d; reach[x][y]++; }
                });
            }
    int best = INT_MAX;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++)
            if (grid[r][c] == 0 && reach[r][c] == buildings) best = min(best, total[r][c]);   // must reach all
    return best == INT_MAX ? -1 : best;
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{1, 0, 2, 0, 1}, {0, 0, 0, 0, 0}, {0, 0, 1, 0, 0}}, {{1, 0}}, {{1}}, {{1, 2, 0}}, {{1, 0, 1}}};
    for (auto& g : tests) {
        cout << "fromEmpty   : " << shortestDistanceFromEmpty(g) << "\n";
        cout << "fromBuilding: " << shortestDistance(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - template <class F> + a lambda callback lets one BFS serve both approaches.
 * - count(row.begin(), row.end(), 1) counts buildings in a row.
 * - Cells are visited (distance recorded) even if not walkable, so buildings are seen as endpoints.
 */
