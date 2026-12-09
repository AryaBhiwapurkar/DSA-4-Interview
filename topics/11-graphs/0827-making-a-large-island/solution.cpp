/*
 * 0827. Making A Large Island  |  Hard  |  Graphs
 * Link: https://leetcode.com/problems/making-a-large-island/
 *
 * Problem: Flip at most one 0 to 1; return the largest possible island.
 *
 * Examples:
 *   [[1,0],[0,1]]                 -> 3
 *   [[1,1],[1,0]]                 -> 4
 *   [[1,1],[1,1]]                 -> 4
 *   [[0,0],[0,0]]                 -> 1
 *   [[1,0,1],[0,0,0],[1,1,0]]     -> 4
 *
 * Approaches:
 *   1. Flip each 0 and flood-fill             O(n^4) time, O(n^2) space
 *   2. Label islands, evaluate each 0  ⭐     O(n^2) time, O(n^2) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;
const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

// Iterative flood fill: writes `label` into every cell of the island at (r, c); returns its size.
int fill(Grid& g, int r, int c, int from, int label) {
    int n = g.size(), size = 0;
    vector<pair<int, int>> st = {{r, c}};
    g[r][c] = label;
    while (!st.empty()) {
        auto [x, y] = st.back();
        st.pop_back();
        size++;
        for (int k = 0; k < 4; k++) {
            int nx = x + DR[k], ny = y + DC[k];
            if (nx < 0 || ny < 0 || nx >= n || ny >= n || g[nx][ny] != from) continue;
            g[nx][ny] = label;
            st.push_back({nx, ny});
        }
    }
    return size;
}

// ---------- Approach 1: Flip Each 0 and Flood-fill ----------
int largestIslandBrute(const Grid& grid) {
    int n = grid.size(), best = 0;
    bool anyZero = false;
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++) {
            if (grid[r][c]) continue;
            anyZero = true;
            Grid g = grid;                     // fresh copy per flip
            g[r][c] = 1;
            best = max(best, fill(g, r, c, 1, 2));
        }
    return anyZero ? best : n * n;
}

// ---------- Approach 2: Label Islands, Evaluate Each 0 ⭐ ----------
int largestIsland(Grid grid) {
    int n = grid.size();
    vector<int> size(2, 0);                    // ids start at 2 (0 and 1 are cell values)
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++)
            if (grid[r][c] == 1) size.push_back(fill(grid, r, c, 1, size.size()));
    int best = *max_element(size.begin(), size.end());   // no zero to flip
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++) {
            if (grid[r][c]) continue;
            set<int> ids;                      // distinct neighbouring islands only
            for (int k = 0; k < 4; k++) {
                int nr = r + DR[k], nc = c + DC[k];
                if (nr >= 0 && nc >= 0 && nr < n && nc < n && grid[nr][nc] > 1) ids.insert(grid[nr][nc]);
            }
            int total = 1;
            for (int id : ids) total += size[id];
            best = max(best, total);
        }
    return best;
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{1, 0}, {0, 1}}, {{1, 1}, {1, 0}}, {{1, 1}, {1, 1}}, {{0, 0}, {0, 0}},
                          {{1, 0, 1}, {0, 0, 0}, {1, 1, 0}}};
    for (auto& g : tests) {
        cout << "brute: " << largestIslandBrute(g) << "\n";
        cout << "label: " << largestIsland(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - size.push_back(fill(..., size.size())): the label is the index the new size will occupy.
 * - vector<pair<int,int>> as an explicit stack avoids deep recursion on 250k cells.
 * - set<int> ids dedupes neighbour labels (at most 4, so cheap).
 */
