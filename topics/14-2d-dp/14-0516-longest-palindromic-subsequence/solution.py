"""
0516. Longest Palindromic Subsequence  |  Medium  |  2-D DP
Link: https://leetcode.com/problems/longest-palindromic-subsequence/

Problem: Length of the longest subsequence of s that is a palindrome.

Examples:
  "bbbab"      -> 4
  "cbbd"       -> 2
  "a"          -> 1
  "abcde"      -> 1
  "agbdba"     -> 5

Approaches:
  1. Plain recursion on (i, j)          O(2^n) time, O(n) space
  2. LCS of s and reverse(s)            O(n^2) time, O(n^2) space
  3. Interval DP, rolling row  ⭐       O(n^2) time, O(n) space   <- go-to
"""


# ---------- Approach 1: Plain Recursion ----------
def longest_palindrome_subseq_brute(s: str) -> int:
    def rec(i: int, j: int) -> int:
        if i > j:
            return 0
        if i == j:
            return 1
        if s[i] == s[j]:
            return 2 + rec(i + 1, j - 1)
        return max(rec(i + 1, j), rec(i, j - 1))  # drop one end

    return rec(0, len(s) - 1)


# ---------- Approach 2: LCS of s and reverse(s) ----------
def longest_palindrome_subseq_lcs(s: str) -> int:
    t, n = s[::-1], len(s)
    dp = [[0] * (n + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        for j in range(1, n + 1):
            dp[i][j] = dp[i - 1][j - 1] + 1 if s[i - 1] == t[j - 1] else max(dp[i - 1][j], dp[i][j - 1])
    return dp[n][n]


# ---------- Approach 3: Interval DP, Rolling Row ⭐ ----------
def longest_palindrome_subseq(s: str) -> int:
    n = len(s)
    dp = [0] * n  # dp[j] = LPS of s[i..j] for the current i
    for i in range(n - 1, -1, -1):  # i downwards: row i+1 must be ready
        dp[i] = 1
        diag = 0  # old dp[j-1] = LPS of s[i+1..j-1]
        for j in range(i + 1, n):
            keep = dp[j]  # LPS of s[i+1..j], becomes the next diag
            dp[j] = 2 + diag if s[i] == s[j] else max(dp[j], dp[j - 1])
            diag = keep
    return dp[n - 1]


# ---------- Driver ----------
if __name__ == "__main__":
    for s in ["bbbab", "cbbd", "a", "abcde", "agbdba"]:
        print("brute   :", longest_palindrome_subseq_brute(s))
        print("lcs     :", longest_palindrome_subseq_lcs(s))
        print("interval:", longest_palindrome_subseq(s))
        print("---")

"""
Syntax notes (Python):
- s[::-1] reverses a string.
- range(n - 1, -1, -1) walks i downwards to 0 inclusive.
- `a if cond else b` keeps the recurrence on one line.
"""
