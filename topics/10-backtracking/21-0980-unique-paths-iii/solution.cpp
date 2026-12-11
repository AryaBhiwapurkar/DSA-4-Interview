/*
 * 0980. Unique Paths III  |  Hard  |  Backtracking
 * Link: https://leetcode.com/problems/unique-paths-iii/
 *
 * Problem: Count 4-directional walks from 1 (start) to 2 (end) that visit
 *          every non-obstacle cell exactly once (-1 = obstacle).
 *
 * Examples:
 *   [[1,0,0,0],[0,0,0,0],[0,0,2,-1]]   -> 2
 *   [[1,0,0,0],[0,0,0,0],[0,0,0,2]]    -> 4
 *   [[0,1],[2,0]]                      -> 0
 *   [[1,2]]                            -> 1
 *   [[1,-1,2]]                         -> 0
 *
 * Approaches:
 *   1. Backtracking DFS  ⭐     O(3^cells) worst time, O(cells) space   <- go-to
 *   2. Bitmask memo DP          O(cells^2 * 2^cells) time, O(cells * 2^cells) space
 */

#include <bits/stdc++.h>
using namespace std;

const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

// ---------- Approach 1: Backtracking DFS ⭐ ----------
int dfs(vector<vector<int>>& g, int r, int c, int left) {
    if (r < 0 || c < 0 || r >= (int)g.size() || c >= (int)g[0].size() || g[r][c] == -1) return 0;
    if (g[r][c] == 2) return left == 1;        // end must be the last unvisited cell
    int saved = g[r][c];
    g[r][c] = -1;                              // mark visited
    int ways = 0;
    for (int d = 0; d < 4; d++) ways += dfs(g, r + DR[d], c + DC[d], left - 1);
    g[r][c] = saved;                           // unmark
    return ways;
}

int uniquePathsIII(vector<vector<int>> grid) {
    int open = 0, sr = 0, sc = 0;
    for (int r = 0; r < (int)grid.size(); r++)
        for (int c = 0; c < (int)grid[0].size(); c++) {
            if (grid[r][c] != -1) open++;      // start, end and zeros
            if (grid[r][c] == 1) { sr = r; sc = c; }
        }
    return dfs(grid, sr, sc, open);
}

// ---------- Approach 2: Bitmask Memo DP ----------
int uniquePathsIIIMemo(const vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(), start = 0, end = 0, full = 0;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) {
            int id = r * n + c;
            if (g[r][c] != -1) full |= 1 << id;
            if (g[r][c] == 1) start = id;
            if (g[r][c] == 2) end = id;
        }
    unordered_map<long long, int> memo;
    function<int(int, int)> f = [&](int cell, int mask) -> int {   // ways to finish from cell
        if (cell == end) return mask == full;
        long long key = (long long)mask * (m * n) + cell;
        if (auto it = memo.find(key); it != memo.end()) return it->second;
        int r = cell / n, c = cell % n, ways = 0;
        for (int d = 0; d < 4; d++) {
            int nr = r + DR[d], nc = c + DC[d];
            if (nr < 0 || nc < 0 || nr >= m || nc >= n || g[nr][nc] == -1) continue;
            int nid = nr * n + nc;
            if (mask >> nid & 1) continue;
            ways += f(nid, mask | 1 << nid);
        }
        return memo[key] = ways;
    };
    return f(start, 1 << start);
}

// ---------- Driver ----------
int main() {
    vector<vector<vector<int>>> tests = {{{1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 2, -1}},
                                         {{1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 2}},
                                         {{0, 1}, {2, 0}},
                                         {{1, 2}},
                                         {{1, -1, 2}}};
    for (auto& g : tests) {
        cout << "dfs : " << uniquePathsIII(g) << "\n";
        cout << "memo: " << uniquePathsIIIMemo(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Mark visited by overwriting the cell (-1) and restore the saved value afterwards.
 * - return left == 1; converts bool to int (1 or 0).
 * - function<int(int,int)> f = [&](...) allows a recursive lambda.
 * - if (auto it = m.find(k); it != m.end()) is C++17 if-with-initializer.
 */
