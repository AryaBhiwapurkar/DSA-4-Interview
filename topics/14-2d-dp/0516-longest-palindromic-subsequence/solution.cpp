/*
 * 0516. Longest Palindromic Subsequence  |  Medium  |  2-D DP
 * Link: https://leetcode.com/problems/longest-palindromic-subsequence/
 *
 * Problem: Length of the longest subsequence of s that is a palindrome.
 *
 * Examples:
 *   "bbbab"      -> 4
 *   "cbbd"       -> 2
 *   "a"          -> 1
 *   "abcde"      -> 1
 *   "agbdba"     -> 5
 *
 * Approaches:
 *   1. Plain recursion on (i, j)          O(2^n) time, O(n) space
 *   2. LCS of s and reverse(s)            O(n^2) time, O(n^2) space
 *   3. Interval DP, rolling row  ⭐       O(n^2) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Plain Recursion ----------
int rec(const string& s, int i, int j) {
    if (i > j) return 0;
    if (i == j) return 1;
    if (s[i] == s[j]) return 2 + rec(s, i + 1, j - 1);
    return max(rec(s, i + 1, j), rec(s, i, j - 1));   // drop one end
}
int longestPalindromeSubseqBrute(const string& s) { return rec(s, 0, (int)s.size() - 1); }

// ---------- Approach 2: LCS of s and reverse(s) ----------
int longestPalindromeSubseqLCS(const string& s) {
    string t(s.rbegin(), s.rend());
    int n = s.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = s[i - 1] == t[j - 1] ? dp[i - 1][j - 1] + 1 : max(dp[i - 1][j], dp[i][j - 1]);
    return dp[n][n];
}

// ---------- Approach 3: Interval DP, Rolling Row ⭐ ----------
int longestPalindromeSubseq(const string& s) {
    int n = s.size();
    vector<int> dp(n, 0);                  // dp[j] = LPS of s[i..j] for the current i
    for (int i = n - 1; i >= 0; i--) {     // i downwards: row i+1 must be ready
        dp[i] = 1;
        int diag = 0;                      // old dp[j-1] = LPS of s[i+1..j-1]
        for (int j = i + 1; j < n; j++) {
            int keep = dp[j];              // LPS of s[i+1..j], becomes the next diag
            dp[j] = s[i] == s[j] ? 2 + diag : max(dp[j], dp[j - 1]);
            diag = keep;
        }
    }
    return dp[n - 1];
}

// ---------- Driver ----------
int main() {
    vector<string> tests = {"bbbab", "cbbd", "a", "abcde", "agbdba"};
    for (auto& s : tests) {
        cout << "brute   : " << longestPalindromeSubseqBrute(s) << "\n";
        cout << "lcs     : " << longestPalindromeSubseqLCS(s) << "\n";
        cout << "interval: " << longestPalindromeSubseq(s) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - string t(s.rbegin(), s.rend()) builds the reversed copy.
 * - Rolling 1-D interval DP: dp[j] (before update) is row i+1, dp[j-1] (after update) is row i.
 * - Save the overwritten value in `keep` so the next j still sees the old diagonal.
 */
