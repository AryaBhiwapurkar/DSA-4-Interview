/*
 * 0741. Cherry Pickup  |  Hard  |  2-D Dynamic Programming
 * Link: https://leetcode.com/problems/cherry-pickup/
 *
 * Problem: n x n grid of 0 / 1 (cherry) / -1 (thorn). Walk top-left -> bottom-right
 *          (right/down) and back (left/up); max cherries collected (each once), or 0.
 *
 * Examples:
 *   [[0,1,-1],[1,0,-1],[1,1,1]]     -> 5
 *   [[1,1,-1],[1,-1,1],[-1,1,1]]    -> 0
 *   [[1]]                           -> 1
 *   [[1,1,1,1,0,0,0],[0,0,0,1,0,0,0],[0,0,0,1,0,0,1],[1,0,0,1,0,0,0],
 *    [0,0,0,1,0,0,0],[0,0,0,1,0,0,0],[0,0,0,1,1,1,1]]   -> 15  (greedy gets less)
 *
 * Approaches:
 *   1. Memo DFS on (r1, c1, r2)  ⭐        O(n^3) time, O(n^3) space   <- go-to
 *   2. Step-indexed bottom-up DP          O(n^3) time, O(n^2) space
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;
const int NEG = -1000000000;                   // blocked / unreachable

// ---------- Approach 1: Memo DFS on (r1, c1, r2) ⭐ ----------
int cherryPickup(const Grid& grid) {
    int n = grid.size();
    vector<int> memo(n * n * n, INT_MIN);      // INT_MIN = not computed yet
    function<int(int, int, int)> dfs = [&](int r1, int c1, int r2) -> int {
        int c2 = r1 + c1 - r2;                 // both walkers are on diagonal r + c = t
        if (r1 >= n || c1 >= n || r2 >= n || c2 >= n || grid[r1][c1] == -1 || grid[r2][c2] == -1) return NEG;
        if (r1 == n - 1 && c1 == n - 1) return grid[r1][c1];
        int& m = memo[(r1 * n + c1) * n + r2];
        if (m != INT_MIN) return m;
        int gain = grid[r1][c1] + (r1 != r2 ? grid[r2][c2] : 0);   // shared cell counts once
        int best = max({dfs(r1 + 1, c1, r2 + 1), dfs(r1 + 1, c1, r2), dfs(r1, c1 + 1, r2 + 1), dfs(r1, c1 + 1, r2)});
        return m = best <= NEG ? NEG : gain + best;
    };
    return max(0, dfs(0, 0, 0));
}

// ---------- Approach 2: Step-indexed Bottom-up DP ----------
int cherryPickupBottomUp(const Grid& grid) {
    int n = grid.size();
    vector<vector<int>> dp(n, vector<int>(n, -1));   // dp[r1][r2] for the current step, -1 = unreachable
    dp[0][0] = grid[0][0];
    for (int t = 1; t <= 2 * n - 2; t++) {
        vector<vector<int>> nd(n, vector<int>(n, -1));
        int lo = max(0, t - (n - 1)), hi = min(n - 1, t);
        for (int r1 = lo; r1 <= hi; r1++)
            for (int r2 = lo; r2 <= hi; r2++) {
                int c1 = t - r1, c2 = t - r2;
                if (grid[r1][c1] == -1 || grid[r2][c2] == -1) continue;
                int best = dp[r1][r2];                          // both moved right
                if (r1 > 0) best = max(best, dp[r1 - 1][r2]);
                if (r2 > 0) best = max(best, dp[r1][r2 - 1]);
                if (r1 > 0 && r2 > 0) best = max(best, dp[r1 - 1][r2 - 1]);
                if (best < 0) continue;
                nd[r1][r2] = best + grid[r1][c1] + (r1 != r2 ? grid[r2][c2] : 0);
            }
        dp = move(nd);
    }
    return max(0, dp[n - 1][n - 1]);
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{0, 1, -1}, {1, 0, -1}, {1, 1, 1}},
                          {{1, 1, -1}, {1, -1, 1}, {-1, 1, 1}},
                          {{1}},
                          {{1, 1, 1, 1, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 1}, {1, 0, 0, 1, 0, 0, 0},
                           {0, 0, 0, 1, 0, 0, 0}, {0, 0, 0, 1, 0, 0, 0}, {0, 0, 0, 1, 1, 1, 1}}};
    for (auto& g : tests) {
        cout << "memo    : " << cherryPickup(g) << "\n";
        cout << "bottomUp: " << cherryPickupBottomUp(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - max({a, b, c, d}) takes the max of an initializer list.
 * - A flat vector indexed (r1 * n + c1) * n + r2 replaces a 3-D vector.
 * - Keep two sentinels apart: INT_MIN = "not computed", NEG = "blocked".
 * - dp = move(nd); swaps in the next layer without copying.
 */
