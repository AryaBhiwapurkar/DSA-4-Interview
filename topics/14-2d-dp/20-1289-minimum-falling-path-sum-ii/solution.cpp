/*
 * 1289. Minimum Falling Path Sum II  |  Hard  |  2-D Dynamic Programming
 * Link: https://leetcode.com/problems/minimum-falling-path-sum-ii/
 *
 * Problem: Pick one cell per row of an n x n grid, adjacent rows in different
 *          columns; minimise the sum.
 *
 * Examples:
 *   [[1,2,3],[4,5,6],[7,8,9]]                     -> 13
 *   [[7]]                                         -> 7
 *   [[2,2,1,2,2],[2,2,1,2,2],[2,2,1,2,2]]         -> 4   (extra: tie handling)
 *   [[-73,61],[-21,-93]]                          -> -94 (extra: negatives)
 *
 * Approaches:
 *   1. Plain row DP           O(n^3) time, O(n) space
 *   2. Top-2 row DP  ⭐       O(n^2) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;

// ---------- Approach 1: Plain Row DP ----------
int minFallingPathSumPlain(const Grid& g) {
    int rows = g.size(), n = g[0].size();
    vector<int> prev = g[0];
    for (int r = 1; r < rows; r++) {
        vector<int> cur(n);
        for (int c = 0; c < n; c++) {
            int best = INT_MAX;
            for (int p = 0; p < n; p++)
                if (p != c) best = min(best, prev[p]);    // any other column
            cur[c] = g[r][c] + best;
        }
        prev = cur;
    }
    return *min_element(prev.begin(), prev.end());
}

// ---------- Approach 2: Top-2 Row DP ⭐ ----------
int minFallingPathSum(const Grid& grid) {
    int n = grid.size();
    if (n == 1) return grid[0][0];             // no other column exists
    int min1 = 0, idx1 = -1, min2 = 0;         // summary of the previous row (virtual row of zeros)
    for (auto& row : grid) {
        int n1 = INT_MAX, i1 = -1, n2 = INT_MAX;
        for (int c = 0; c < n; c++) {
            int v = row[c] + (c == idx1 ? min2 : min1);   // can't reuse the min's own column
            if (v < n1) { n2 = n1; n1 = v; i1 = c; }     // old best slides to second
            else if (v < n2) n2 = v;
        }
        min1 = n1; idx1 = i1; min2 = n2;
    }
    return min1;
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}},
                          {{7}},
                          {{2, 2, 1, 2, 2}, {2, 2, 1, 2, 2}, {2, 2, 1, 2, 2}},
                          {{-73, 61}, {-21, -93}}};
    for (auto& g : tests) {
        cout << "plain: " << minFallingPathSumPlain(g) << "\n";
        cout << "top2 : " << minFallingPathSum(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Track (min1, idx1, min2) with: if (v < n1) { n2 = n1; n1 = v; } else if (v < n2) n2 = v;
 * - *min_element(v.begin(), v.end()) returns the smallest value of a vector.
 * - Starting from a "virtual row of zeros" (min1 = min2 = 0, idx1 = -1) avoids special-casing row 0.
 */
