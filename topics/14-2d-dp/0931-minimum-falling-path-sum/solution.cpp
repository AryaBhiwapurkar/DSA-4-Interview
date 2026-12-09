/*
 * 0931. Minimum Falling Path Sum  |  Medium  |  2-D DP
 * Link: https://leetcode.com/problems/minimum-falling-path-sum/
 *
 * Problem: Min sum of a path from row 0 to the last row, moving down or diagonally down.
 *
 * Examples:
 *   [[2,1,3],[6,5,4],[7,8,9]]     -> 13
 *   [[-19,57],[-40,-5]]           -> -59
 *   [[7]]                         -> 7
 *   [[1,2,3],[4,5,6],[7,8,9]]     -> 12
 *
 * Approaches:
 *   1. Recursion from each start     O(3^n * n) time, O(n) space
 *   2. Rolling-row DP  ⭐            O(n^2) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

using Grid = vector<vector<int>>;

// ---------- Approach 1: Recursion from Each Start ----------
int fall(const Grid& a, int r, int c) {
    int n = a.size();
    if (c < 0 || c >= n) return INT_MAX / 2;      // off the grid: never chosen
    if (r == n - 1) return a[r][c];
    return a[r][c] + min({fall(a, r + 1, c - 1), fall(a, r + 1, c), fall(a, r + 1, c + 1)});
}
int minFallingPathSumBrute(const Grid& a) {
    int best = INT_MAX;
    for (int c = 0; c < (int)a.size(); c++) best = min(best, fall(a, 0, c));
    return best;
}

// ---------- Approach 2: Rolling-row DP ⭐ ----------
int minFallingPathSum(const Grid& matrix) {
    int n = matrix.size();
    vector<int> prev = matrix[0];
    for (int r = 1; r < n; r++) {
        vector<int> cur(n);                       // fresh row: don't read updated values
        for (int c = 0; c < n; c++) {
            int best = prev[c];
            if (c > 0) best = min(best, prev[c - 1]);
            if (c + 1 < n) best = min(best, prev[c + 1]);
            cur[c] = matrix[r][c] + best;
        }
        prev = move(cur);
    }
    return *min_element(prev.begin(), prev.end());
}

// ---------- Driver ----------
int main() {
    vector<Grid> tests = {{{2, 1, 3}, {6, 5, 4}, {7, 8, 9}}, {{-19, 57}, {-40, -5}}, {{7}}, {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}};
    for (auto& g : tests) {
        cout << "brute: " << minFallingPathSumBrute(g) << "\n";
        cout << "dp   : " << minFallingPathSum(g) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - min({a, b, c}) takes an initializer list for a three-way min.
 * - INT_MAX / 2 as "infinity" avoids overflow when a value is added to it.
 * - prev = move(cur) swaps in the new row without copying.
 */
