/*
 * 1312. Minimum Insertion Steps to Make a String Palindrome  |  Hard  |  2-D Dynamic Programming
 * Link: https://leetcode.com/problems/minimum-insertion-steps-to-make-a-string-palindrome/
 *
 * Problem: Fewest character insertions (anywhere) to make s a palindrome.
 *
 * Examples:
 *   "zzazz"      -> 0
 *   "mbadm"      -> 2
 *   "leetcode"   -> 5
 *   "a"          -> 0
 *   "abcd"       -> 3
 *
 * Approaches:
 *   1. n - LCS(s, reverse(s))    O(n^2) time, O(n^2) space
 *   2. Interval DP  ⭐           O(n^2) time, O(n^2) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: n - LCS(s, reverse(s)) ----------
int minInsertionsLCS(const string& s) {
    string r(s.rbegin(), s.rend());
    int n = s.size();
    vector<vector<int>> L(n + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            L[i][j] = s[i - 1] == r[j - 1] ? L[i - 1][j - 1] + 1 : max(L[i - 1][j], L[i][j - 1]);
    return n - L[n][n];                       // LCS with the reverse = longest palindromic subsequence
}

// ---------- Approach 2: Interval DP ⭐ ----------
int minInsertions(const string& s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));   // dp[i][i] = 0, empty ranges read as 0
    for (int i = n - 2; i >= 0; i--)               // dp[i][*] needs row i + 1
        for (int j = i + 1; j < n; j++)
            dp[i][j] = s[i] == s[j] ? (i + 1 <= j - 1 ? dp[i + 1][j - 1] : 0)
                                    : 1 + min(dp[i + 1][j], dp[i][j - 1]);   // insert a partner for one end
    return dp[0][n - 1];
}

// ---------- Driver ----------
int main() {
    for (string s : {"zzazz", "mbadm", "leetcode", "a", "abcd"}) {
        cout << "lcs     : " << minInsertionsLCS(s) << "\n";
        cout << "interval: " << minInsertions(s) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - string r(s.rbegin(), s.rend()) builds the reversed string in one line.
 * - Looping i from n - 2 down to 0 guarantees row i + 1 is filled before row i.
 * - for (string s : {"a", "b"}) iterates an initializer_list of string literals.
 */
