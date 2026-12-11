/*
 * 1254. Number of Closed Islands  |  Medium  |  Graphs
 * Link: https://leetcode.com/problems/number-of-closed-islands/
 *
 * Problem: 0 = land, 1 = water. Count islands of 0s that touch no grid edge.
 *
 * Examples:
 *   [[1,1,1,1,1,1,1,0],[1,0,0,0,0,1,1,0],[1,0,1,0,1,1,1,0],[1,0,0,0,0,1,0,1],[1,1,1,1,1,1,1,0]]   -> 2
 *   [[0,0,1,0,0],[0,1,0,1,0],[0,1,1,1,0]]                                                       -> 1
 *   [[1,1,1,1,1,1,1],[1,0,0,0,0,0,1],[1,0,1,1,1,0,1],[1,0,1,0,1,0,1],[1,0,1,1,1,0,1],[1,0,0,0,0,0,1],[1,1,1,1,1,1,1]]   -> 2
 *   [[0,0],[0,0]]                                                                               -> 0
 *   [[1,1,1,1],[1,0,1,0],[1,1,1,1]]                                                             -> 1
 *
 * Approaches:
 *   1. Flood each island, track border contact   O(mn) time, O(mn) space
 *   2. Border flood, then count  ⭐               O(mn) time, O(mn) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;
const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

// Iterative flood: turns the land region at (r, c) into water; returns true if it touched the border.
bool flood(Grid& g, int r, int c) {
    int m = g.size(), n = g[0].size();
    bool border = false;
    vector<pair<int, int>> st = {{r, c}};
    g[r][c] = 1;
    while (!st.empty()) {
        auto [x, y] = st.back();
        st.pop_back();
        if (x == 0 || y == 0 || x == m - 1 || y == n - 1) border = true;
        for (int k = 0; k < 4; k++) {
            int nx = x + DR[k], ny = y + DC[k];
            if (nx < 0 || ny < 0 || nx >= m || ny >= n || g[nx][ny] != 0) continue;
            g[nx][ny] = 1;
            st.push_back({nx, ny});
        }
    }
    return border;
}

// ---------- Approach 1: Flood Each Island, Track Border Contact ----------
int closedIslandFlag(Grid g) {
    int count = 0;
    for (int r = 0; r < (int)g.size(); r++)
        for (int c = 0; c < (int)g[0].size(); c++)
            if (g[r][c] == 0 && !flood(g, r, c)) count++;   // flood always finishes the whole island
    return count;
}

// ---------- Approach 2: Border Flood, Then Count ⭐ ----------
int closedIsland(Grid grid) {
    int m = grid.size(), n = grid[0].size();
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++)
            if ((r == 0 || c == 0 || r == m - 1 || c == n - 1) && grid[r][c] == 0) flood(grid, r, c);   // erase open land
    int count = 0;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++)
            if (grid[r][c] == 0) {
                flood(grid, r, c);
                count++;
            }
    return count;
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {
        {{1, 1, 1, 1, 1, 1, 1, 0}, {1, 0, 0, 0, 0, 1, 1, 0}, {1, 0, 1, 0, 1, 1, 1, 0}, {1, 0, 0, 0, 0, 1, 0, 1}, {1, 1, 1, 1, 1, 1, 1, 0}},
        {{0, 0, 1, 0, 0}, {0, 1, 0, 1, 0}, {0, 1, 1, 1, 0}},
        {{1, 1, 1, 1, 1, 1, 1}, {1, 0, 0, 0, 0, 0, 1}, {1, 0, 1, 1, 1, 0, 1}, {1, 0, 1, 0, 1, 0, 1}, {1, 0, 1, 1, 1, 0, 1}, {1, 0, 0, 0, 0, 0, 1}, {1, 1, 1, 1, 1, 1, 1}},
        {{0, 0}, {0, 0}},
        {{1, 1, 1, 1}, {1, 0, 1, 0}, {1, 1, 1, 1}}};
    for (auto& g : tests) {
        cout << "flag  : " << closedIslandFlag(g) << "\n";
        cout << "border: " << closedIsland(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - An explicit vector stack avoids deep recursion on large grids.
 * - Grid passed by value (Grid g) so each approach floods its own copy.
 * - (r == 0 || c == 0 || r == m - 1 || c == n - 1) is the border test in one line.
 */
