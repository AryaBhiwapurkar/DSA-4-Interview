"""
0161. One Edit Distance  |  Medium  |  Two Pointers  (Premium)
Link: https://leetcode.com/problems/one-edit-distance/

Problem: Are s and t exactly one insert / delete / replace apart?

Examples:
  "ab",  "acb"  -> true
  "",    ""     -> false
  "a",   ""     -> true
  "abc", "abd"  -> true
  "abc", "abc"  -> false
  "ab",  "ba"   -> false
  "a",   "abc"  -> false

Approaches:
  1. Edit distance DP == 1   O(mn) time, O(mn) space
  2. Single scan  ⭐         O(n) time, O(1) extra space   <- go-to
"""


# ---------- Approach 1: Edit Distance DP ----------
def is_one_edit_distance_dp(s: str, t: str) -> bool:
    m, n = len(s), len(t)
    dp = [[0] * (n + 1) for _ in range(m + 1)]
    for i in range(m + 1):
        dp[i][0] = i
    for j in range(n + 1):
        dp[0][j] = j
    for i in range(1, m + 1):
        for j in range(1, n + 1):
            if s[i - 1] == t[j - 1]:
                dp[i][j] = dp[i - 1][j - 1]
            else:
                dp[i][j] = 1 + min(dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1])
    return dp[m][n] == 1


# ---------- Approach 2: Single Scan ⭐ ----------
def is_one_edit_distance(s: str, t: str) -> bool:
    if len(s) > len(t):  # s is the shorter one
        s, t = t, s
    m, n = len(s), len(t)
    if n - m > 1:
        return False
    for i in range(m):
        if s[i] != t[i]:
            if m == n:
                return s[i + 1:] == t[i + 1:]  # replace
            return s[i:] == t[i + 1:]  # insert into s
    return n == m + 1  # no mismatch: only an extra last char works


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [("ab", "acb"), ("", ""), ("a", ""), ("abc", "abd"), ("abc", "abc"), ("ab", "ba"), ("a", "abc")]
    for s, t in tests:
        print("dp  :", str(is_one_edit_distance_dp(s, t)).lower())
        print("scan:", str(is_one_edit_distance(s, t)).lower())
        print("---")

"""
Syntax notes (Python):
- s, t = t, s swaps in one statement.
- Slices s[i:] copy, but only once per call, so the scan stays O(n).
- min(a, b, c) takes any number of arguments.
"""
