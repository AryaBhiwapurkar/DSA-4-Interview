/*
 * 1277. Count Square Submatrices with All Ones  |  Medium  |  2-D DP
 * Link: https://leetcode.com/problems/count-square-submatrices-with-all-ones/
 *
 * Problem: Count all square submatrices made only of 1s.
 *
 * Examples:
 *   [[0,1,1,1],[1,1,1,1],[0,1,1,1]]   -> 15
 *   [[1,0,1],[1,1,0],[1,1,0]]         -> 7
 *   [[0]]                             -> 0
 *   [[1,1],[1,1]]                     -> 5
 *
 * Approaches:
 *   1. Every corner and size              O(mn * min(m,n)^2) time, O(1) space
 *   2. Maximal-square DP + sum  ⭐        O(mn) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;

// ---------- Approach 1: Every Corner and Size ----------
int countSquaresBrute(const Grid& a) {
    int m = a.size(), n = a[0].size(), total = 0;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++)
            for (int k = 1; r + k <= m && c + k <= n; k++) {
                bool ok = true;                        // check new bottom row and right column
                for (int i = 0; i < k && ok; i++)
                    if (!a[r + k - 1][c + i] || !a[r + i][c + k - 1]) ok = false;
                if (!ok) break;                        // bigger squares contain this one
                total++;
            }
    return total;
}

// ---------- Approach 2: Maximal-square DP + Sum ⭐ ----------
int countSquares(const Grid& matrix) {
    int m = matrix.size(), n = matrix[0].size(), total = 0;
    vector<int> dp(n + 1, 0);                          // dp[c+1] = side ending at (r, c)
    for (int r = 0; r < m; r++) {
        int diag = 0;                                  // dp of (r-1, c-1)
        for (int c = 0; c < n; c++) {
            int up = dp[c + 1];
            dp[c + 1] = matrix[r][c] ? 1 + min({up, dp[c], diag}) : 0;
            diag = up;
            total += dp[c + 1];                        // side k => k squares end here
        }
    }
    return total;
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{0, 1, 1, 1}, {1, 1, 1, 1}, {0, 1, 1, 1}}, {{1, 0, 1}, {1, 1, 0}, {1, 1, 0}}, {{0}}, {{1, 1}, {1, 1}}};
    for (auto& g : tests) {
        cout << "brute: " << countSquaresBrute(g) << "\n";
        cout << "dp   : " << countSquares(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - dp sized n + 1 with an offset of 1 removes the c == 0 boundary check.
 * - min({up, left, diag}) is a three-way min over an initializer list.
 * - Save `up` before overwriting; it becomes the next column's diagonal.
 */
