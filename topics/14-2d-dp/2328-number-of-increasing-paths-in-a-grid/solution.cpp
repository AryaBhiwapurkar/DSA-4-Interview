/*
 * 2328. Number of Increasing Paths in a Grid  |  Hard  |  2-D Dynamic Programming
 * Link: https://leetcode.com/problems/number-of-increasing-paths-in-a-grid/
 *
 * Problem: Count strictly increasing 4-directional paths (single cells count), mod 1e9+7.
 *
 * Examples:
 *   [[1,1],[3,4]]        -> 8
 *   [[1],[2]]            -> 3
 *   [[1,2],[3,4]]        -> 10
 *   [[5,5],[5,5]]        -> 4
 *   [[7]]                -> 1
 *
 * Approaches:
 *   1. DFS from every cell, no memo   exponential time, O(mn) space
 *   2. DFS + memo  ⭐                 O(mn) time, O(mn) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;
const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};
const long long MOD = 1'000'000'007;

// ---------- Approach 1: DFS from Every Cell, No Memo ----------
long long countFrom(const Grid& g, int r, int c) {
    long long total = 1;                            // the path that stops here
    for (int k = 0; k < 4; k++) {
        int nr = r + DR[k], nc = c + DC[k];
        if (nr >= 0 && nc >= 0 && nr < (int)g.size() && nc < (int)g[0].size() && g[nr][nc] > g[r][c])
            total += countFrom(g, nr, nc);
    }
    return total % MOD;
}

int countPathsBrute(const Grid& g) {
    long long ans = 0;
    for (int r = 0; r < (int)g.size(); r++)
        for (int c = 0; c < (int)g[0].size(); c++) ans += countFrom(g, r, c);
    return ans % MOD;
}

// ---------- Approach 2: DFS + Memo ⭐ ----------
int countPaths(const Grid& grid) {
    int m = grid.size(), n = grid[0].size();
    vector<vector<long long>> memo(m, vector<long long>(n, 0));   // 0 = not computed (real counts >= 1)
    function<long long(int, int)> ways = [&](int r, int c) -> long long {
        if (memo[r][c]) return memo[r][c];
        long long total = 1;
        for (int k = 0; k < 4; k++) {
            int nr = r + DR[k], nc = c + DC[k];
            if (nr >= 0 && nc >= 0 && nr < m && nc < n && grid[nr][nc] > grid[r][c])   // strictly up: no cycles
                total = (total + ways(nr, nc)) % MOD;
        }
        return memo[r][c] = total;
    };
    long long ans = 0;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++) ans = (ans + ways(r, c)) % MOD;
    return ans;
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{1, 1}, {3, 4}}, {{1}, {2}}, {{1, 2}, {3, 4}}, {{5, 5}, {5, 5}}, {{7}}};
    for (auto& g : tests) {
        cout << "brute: " << countPathsBrute(g) << "\n";
        cout << "memo : " << countPaths(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - function<long long(int,int)> lets a lambda call itself recursively.
 * - return memo[r][c] = total; stores and returns in one statement.
 * - Using 0 as "not computed" works because every real count is at least 1.
 */
