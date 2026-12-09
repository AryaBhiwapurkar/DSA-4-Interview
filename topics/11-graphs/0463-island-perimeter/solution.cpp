/*
 * 0463. Island Perimeter  |  Easy  |  Graphs
 * Link: https://leetcode.com/problems/island-perimeter/
 *
 * Problem: Perimeter of the single island (1s) in a grid.
 *
 * Examples:
 *   [[0,1,0,0],[1,1,1,0],[0,1,0,0],[1,1,0,0]]   -> 16
 *   [[1]]                                       -> 4
 *   [[1,0]]                                     -> 4
 *   [[1,1],[1,0]]                               -> 8
 *   [[1,1,1]]                                   -> 8
 *
 * Approaches:
 *   1. DFS counting boundary crossings   O(mn) time, O(mn) space
 *   2. Count per cell  ⭐                O(mn) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;
const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

// ---------- Approach 1: DFS Counting Boundary Crossings ----------
int dfs(const Grid& g, vector<vector<bool>>& seen, int r, int c) {
    if (r < 0 || c < 0 || r >= (int)g.size() || c >= (int)g[0].size() || !g[r][c]) return 1;   // crossed an edge
    if (seen[r][c]) return 0;
    seen[r][c] = true;
    int p = 0;
    for (int k = 0; k < 4; k++) p += dfs(g, seen, r + DR[k], c + DC[k]);
    return p;
}

int islandPerimeterDFS(const Grid& g) {
    vector<vector<bool>> seen(g.size(), vector<bool>(g[0].size(), false));
    for (int r = 0; r < (int)g.size(); r++)
        for (int c = 0; c < (int)g[0].size(); c++)
            if (g[r][c]) return dfs(g, seen, r, c);   // exactly one island
    return 0;
}

// ---------- Approach 2: Count Per Cell ⭐ ----------
int islandPerimeter(const Grid& grid) {
    int p = 0;
    for (int r = 0; r < (int)grid.size(); r++)
        for (int c = 0; c < (int)grid[0].size(); c++) {
            if (!grid[r][c]) continue;
            p += 4;
            if (r > 0 && grid[r - 1][c]) p -= 2;   // shared edge with the cell above
            if (c > 0 && grid[r][c - 1]) p -= 2;   // shared edge with the cell to the left
        }
    return p;
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 1, 0, 0}, {1, 1, 0, 0}}, {{1}}, {{1, 0}}, {{1, 1}, {1, 0}},
                          {{1, 1, 1}}};
    for (auto& g : tests) {
        cout << "dfs  : " << islandPerimeterDFS(g) << "\n";
        cout << "count: " << islandPerimeter(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Short-circuit (r > 0 && grid[r - 1][c]) guards the index before reading it.
 * - In the DFS, out-of-bounds and water both return 1: each is one perimeter edge.
 * - vector<vector<bool>> seen(m, vector<bool>(n, false)) for a visited grid.
 */
