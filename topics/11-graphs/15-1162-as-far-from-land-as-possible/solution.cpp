/*
 * 1162. As Far from Land as Possible  |  Medium  |  Graphs
 * Link: https://leetcode.com/problems/as-far-from-land-as-possible/
 *
 * Problem: n x n grid, 0 water, 1 land. Max over water cells of the Manhattan
 *          distance to the nearest land; -1 if there is no land or no water.
 *
 * Examples:
 *   [[1,0,1],[0,0,0],[1,0,1]]   -> 2
 *   [[1,0,0],[0,0,0],[0,0,0]]   -> 4
 *   [[1,1],[1,1]]               -> -1
 *   [[0,0],[0,0]]               -> -1
 *   [[0,0,0],[0,1,0],[0,0,0]]   -> 2
 *
 * Approaches:
 *   1. BFS from each water cell            O(n^4) time, O(n^2) space
 *   2. Multi-source BFS from all land  ⭐  O(n^2) time, O(n^2) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;
const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

// ---------- Approach 1: BFS from Each Water Cell ----------
int maxDistanceBrute(const Grid& g) {
    int n = g.size(), best = -1;
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++) {
            if (g[r][c] != 0) continue;
            vector<vector<int>> d(n, vector<int>(n, -1));
            queue<pair<int, int>> q;
            q.push({r, c});
            d[r][c] = 0;
            int found = -1;
            while (!q.empty() && found == -1) {
                auto [x, y] = q.front();
                q.pop();
                if (g[x][y] == 1) { found = d[x][y]; break; }   // first land popped is the nearest
                for (int k = 0; k < 4; k++) {
                    int nx = x + DR[k], ny = y + DC[k];
                    if (nx < 0 || ny < 0 || nx >= n || ny >= n || d[nx][ny] != -1) continue;
                    d[nx][ny] = d[x][y] + 1;
                    q.push({nx, ny});
                }
            }
            if (found == -1) return -1;        // no land anywhere
            best = max(best, found);
        }
    return best;
}

// ---------- Approach 2: Multi-source BFS from All Land ⭐ ----------
int maxDistance(Grid grid) {
    int n = grid.size();
    queue<pair<int, int>> q;
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++)
            if (grid[r][c] == 1) q.push({r, c});
    if (q.empty() || (int)q.size() == n * n) return -1;   // no land, or no water
    int layer = -1;
    while (!q.empty()) {
        layer++;
        for (int sz = q.size(); sz > 0; sz--) {
            auto [x, y] = q.front();
            q.pop();
            for (int k = 0; k < 4; k++) {
                int nx = x + DR[k], ny = y + DC[k];
                if (nx < 0 || ny < 0 || nx >= n || ny >= n || grid[nx][ny] != 0) continue;
                grid[nx][ny] = 1;              // mark on push
                q.push({nx, ny});
            }
        }
    }
    return layer;                               // depth of the last non-empty layer
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{1, 0, 1}, {0, 0, 0}, {1, 0, 1}},
                          {{1, 0, 0}, {0, 0, 0}, {0, 0, 0}},
                          {{1, 1}, {1, 1}},
                          {{0, 0}, {0, 0}},
                          {{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}};
    for (auto& g : tests) {
        cout << "brute     : " << maxDistanceBrute(g) << "\n";
        cout << "multi-BFS : " << maxDistance(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - for (int sz = q.size(); sz > 0; sz--) processes exactly one BFS layer.
 * - Grid passed by value so the BFS can mark visited cells on its own copy.
 * - auto [x, y] = q.front(); copies the pair before pop() invalidates the reference.
 */
