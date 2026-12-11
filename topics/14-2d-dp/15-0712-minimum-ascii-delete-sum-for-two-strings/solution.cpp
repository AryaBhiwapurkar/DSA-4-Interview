/*
 * 0712. Minimum ASCII Delete Sum for Two Strings  |  Medium  |  2-D Dynamic Programming
 * Link: https://leetcode.com/problems/minimum-ascii-delete-sum-for-two-strings/
 *
 * Problem: Delete characters from either string so they become equal; minimise
 *          the sum of the ASCII values deleted.
 *
 * Examples:
 *   "sea",    "eat"     -> 231
 *   "delete", "leet"    -> 403
 *   "abc",    "abc"     -> 0
 *   "a",      "b"       -> 195
 *   "ab",     ""        -> 195   (extra: delete everything)
 *
 * Approaches:
 *   1. Plain recursion on prefixes     O(2^(m+n)) time, O(m+n) space
 *   2. Bottom-up prefix DP  ⭐         O(mn) time, O(mn) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Plain Recursion on Prefixes ----------
int solve(const string& a, const string& b, int i, int j) {
    if (i == 0) { int s = 0; for (int k = 0; k < j; k++) s += b[k]; return s; }   // delete rest of b
    if (j == 0) { int s = 0; for (int k = 0; k < i; k++) s += a[k]; return s; }
    if (a[i - 1] == b[j - 1]) return solve(a, b, i - 1, j - 1);                  // keep both
    return min(solve(a, b, i - 1, j) + a[i - 1], solve(a, b, i, j - 1) + b[j - 1]);
}

int minimumDeleteSumRecursive(const string& s1, const string& s2) {
    return solve(s1, s2, s1.size(), s2.size());
}

// ---------- Approach 2: Bottom-up Prefix DP ⭐ ----------
int minimumDeleteSum(const string& s1, const string& s2) {
    int m = s1.size(), n = s2.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; i++) dp[i][0] = dp[i - 1][0] + s1[i - 1];   // delete all of s1[:i]
    for (int j = 1; j <= n; j++) dp[0][j] = dp[0][j - 1] + s2[j - 1];
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = s1[i - 1] == s2[j - 1] ? dp[i - 1][j - 1]
                                              : min(dp[i - 1][j] + s1[i - 1], dp[i][j - 1] + s2[j - 1]);
    return dp[m][n];
}

// ---------- Driver ----------
int main() {
    vector<pair<string, string>> tests = {{"sea", "eat"}, {"delete", "leet"}, {"abc", "abc"}, {"a", "b"}, {"ab", ""}};
    for (auto& [a, b] : tests) {
        cout << "recursive: " << minimumDeleteSumRecursive(a, b) << "\n";
        cout << "dp       : " << minimumDeleteSum(a, b) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - A char used in arithmetic promotes to int, so `sum + s[i]` adds its ASCII code.
 * - The ternary `cond ? keep : min(...)` keeps the recurrence on one statement.
 * - vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0)) gives the extra empty-prefix row/column.
 */
