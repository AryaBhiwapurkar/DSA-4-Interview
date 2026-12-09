/*
 * 0583. Delete Operation for Two Strings  |  Medium  |  2-D DP
 * Link: https://leetcode.com/problems/delete-operation-for-two-strings/
 *
 * Problem: Min single-character deletions (from either string) to make them equal.
 *
 * Examples:
 *   "sea", "eat"            -> 2
 *   "leetcode", "etco"      -> 4
 *   "abc", "abc"            -> 0
 *   "abc", "xyz"            -> 6
 *
 * Approaches:
 *   1. Direct delete-distance DP      O(mn) time, O(mn) space
 *   2. LCS, rolling row  ⭐           O(mn) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Direct Delete-distance DP ----------
int minDistanceDirect(const string& a, const string& b) {
    int m = a.size(), n = b.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1));
    for (int i = 0; i <= m; i++) dp[i][0] = i;   // delete all of a's prefix
    for (int j = 0; j <= n; j++) dp[0][j] = j;
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] : 1 + min(dp[i - 1][j], dp[i][j - 1]);
    return dp[m][n];
}

// ---------- Approach 2: LCS, Rolling Row ⭐ ----------
int minDistance(const string& word1, const string& word2) {
    int m = word1.size(), n = word2.size();
    vector<int> dp(n + 1, 0);
    for (int i = 1; i <= m; i++) {
        int prev = 0;                      // dp[i-1][j-1]
        for (int j = 1; j <= n; j++) {
            int keep = dp[j];
            dp[j] = word1[i - 1] == word2[j - 1] ? prev + 1 : max(dp[j], dp[j - 1]);
            prev = keep;
        }
    }
    return m + n - 2 * dp[n];              // each kept char saves one deletion per string
}

// ---------- Driver ----------
int main() {
    vector<pair<string, string>> tests = {{"sea", "eat"}, {"leetcode", "etco"}, {"abc", "abc"}, {"abc", "xyz"}};
    for (auto& [a, b] : tests) {
        cout << "direct: " << minDistanceDirect(a, b) << "\n";
        cout << "lcs   : " << minDistance(a, b) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<vector<int>> dp(m + 1, vector<int>(n + 1)) value-initialises to 0.
 * - Rolling LCS row: `prev` holds the diagonal, `keep` saves dp[j] before overwrite.
 * - for (auto& [a, b] : tests) unpacks pairs of strings.
 */
