"""
1312. Minimum Insertion Steps to Make a String Palindrome  |  Hard  |  2-D Dynamic Programming
Link: https://leetcode.com/problems/minimum-insertion-steps-to-make-a-string-palindrome/

Problem: Fewest character insertions (anywhere) to make s a palindrome.

Examples:
  "zzazz"      -> 0
  "mbadm"      -> 2
  "leetcode"   -> 5
  "a"          -> 0
  "abcd"       -> 3

Approaches:
  1. n - LCS(s, reverse(s))    O(n^2) time, O(n^2) space
  2. Interval DP  ⭐           O(n^2) time, O(n^2) space   <- go-to
"""


# ---------- Approach 1: n - LCS(s, reverse(s)) ----------
def min_insertions_lcs(s: str) -> int:
    r, n = s[::-1], len(s)
    L = [[0] * (n + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        for j in range(1, n + 1):
            L[i][j] = L[i - 1][j - 1] + 1 if s[i - 1] == r[j - 1] else max(L[i - 1][j], L[i][j - 1])
    return n - L[n][n]  # LCS with the reverse = longest palindromic subsequence


# ---------- Approach 2: Interval DP ⭐ ----------
def min_insertions(s: str) -> int:
    n = len(s)
    dp = [[0] * n for _ in range(n)]  # dp[i][i] = 0, empty ranges read as 0
    for i in range(n - 2, -1, -1):  # dp[i][*] needs row i + 1
        for j in range(i + 1, n):
            if s[i] == s[j]:
                dp[i][j] = dp[i + 1][j - 1] if i + 1 <= j - 1 else 0
            else:
                dp[i][j] = 1 + min(dp[i + 1][j], dp[i][j - 1])  # insert a partner for one end
    return dp[0][n - 1]


# ---------- Driver ----------
if __name__ == "__main__":
    for s in ["zzazz", "mbadm", "leetcode", "a", "abcd"]:
        print("lcs     :", min_insertions_lcs(s))
        print("interval:", min_insertions(s))
        print("---")

"""
Syntax notes (Python):
- s[::-1] reverses a string.
- range(n - 2, -1, -1) counts down to 0 inclusive.
- `a if cond else b` keeps the LCS recurrence on one line.
"""
