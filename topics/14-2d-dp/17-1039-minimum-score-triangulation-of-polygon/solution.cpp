/*
 * 1039. Minimum Score Triangulation of Polygon  |  Medium  |  2-D Dynamic Programming
 * Link: https://leetcode.com/problems/minimum-score-triangulation-of-polygon/
 *
 * Problem: Triangulate a convex polygon; triangle score = product of its vertex
 *          values. Minimise the total.
 *
 * Examples:
 *   [1,2,3]          -> 6
 *   [3,7,4,5]        -> 144
 *   [1,3,1,4,1,5]    -> 13
 *   [1,3,1,4]        -> 7
 *   [2,2,2,2,2]      -> 24
 *
 * Approaches:
 *   1. Plain recursion        Catalan-many triangulations, O(n) space
 *   2. Interval DP  ⭐        O(n^3) time, O(n^2) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Plain Recursion ----------
int solve(const vector<int>& v, int i, int j) {
    if (j - i < 2) return 0;                        // an edge, no triangle
    int best = INT_MAX;
    for (int k = i + 1; k < j; k++)                 // apex of the triangle on edge (i, j)
        best = min(best, solve(v, i, k) + solve(v, k, j) + v[i] * v[k] * v[j]);
    return best;
}

int minScoreTriangulationRecursive(const vector<int>& values) { return solve(values, 0, values.size() - 1); }

// ---------- Approach 2: Interval DP ⭐ ----------
int minScoreTriangulation(const vector<int>& values) {
    int n = values.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));    // dp[i][i+1] = 0
    for (int len = 2; len < n; len++)                // len = j - i, shorter intervals first
        for (int i = 0; i + len < n; i++) {
            int j = i + len;
            dp[i][j] = INT_MAX;
            for (int k = i + 1; k < j; k++)
                dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j] + values[i] * values[k] * values[j]);
        }
    return dp[0][n - 1];
}

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{1, 2, 3}, {3, 7, 4, 5}, {1, 3, 1, 4, 1, 5}, {1, 3, 1, 4}, {2, 2, 2, 2, 2}};
    for (auto& v : tests) {
        cout << "recursive: " << minScoreTriangulationRecursive(v) << "\n";
        cout << "interval : " << minScoreTriangulation(v) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Loop over len first, then i, so every dp[i][k] and dp[k][j] is ready.
 * - dp[i][j] = INT_MAX then min(...) is safe because every term is finite (no INT_MAX + x).
 * - vector<vector<int>> dp(n, vector<int>(n, 0)) gives the zero base case for free.
 */
