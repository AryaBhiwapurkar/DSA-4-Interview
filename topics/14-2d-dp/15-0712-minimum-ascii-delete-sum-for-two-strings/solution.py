"""
0712. Minimum ASCII Delete Sum for Two Strings  |  Medium  |  2-D Dynamic Programming
Link: https://leetcode.com/problems/minimum-ascii-delete-sum-for-two-strings/

Problem: Delete characters from either string so they become equal; minimise
         the sum of the ASCII values deleted.

Examples:
  "sea",    "eat"     -> 231
  "delete", "leet"    -> 403
  "abc",    "abc"     -> 0
  "a",      "b"       -> 195
  "ab",     ""        -> 195   (extra: delete everything)

Approaches:
  1. Plain recursion on prefixes     O(2^(m+n)) time, O(m+n) space
  2. Bottom-up prefix DP  ⭐         O(mn) time, O(mn) space   <- go-to
"""


# ---------- Approach 1: Plain Recursion on Prefixes ----------
def minimum_delete_sum_recursive(s1: str, s2: str) -> int:
    def solve(i: int, j: int) -> int:
        if i == 0:
            return sum(map(ord, s2[:j]))  # delete rest of s2
        if j == 0:
            return sum(map(ord, s1[:i]))
        if s1[i - 1] == s2[j - 1]:
            return solve(i - 1, j - 1)  # keep both
        return min(solve(i - 1, j) + ord(s1[i - 1]), solve(i, j - 1) + ord(s2[j - 1]))

    return solve(len(s1), len(s2))


# ---------- Approach 2: Bottom-up Prefix DP ⭐ ----------
def minimum_delete_sum(s1: str, s2: str) -> int:
    m, n = len(s1), len(s2)
    dp = [[0] * (n + 1) for _ in range(m + 1)]
    for i in range(1, m + 1):
        dp[i][0] = dp[i - 1][0] + ord(s1[i - 1])  # delete all of s1[:i]
    for j in range(1, n + 1):
        dp[0][j] = dp[0][j - 1] + ord(s2[j - 1])
    for i in range(1, m + 1):
        for j in range(1, n + 1):
            if s1[i - 1] == s2[j - 1]:
                dp[i][j] = dp[i - 1][j - 1]
            else:
                dp[i][j] = min(dp[i - 1][j] + ord(s1[i - 1]), dp[i][j - 1] + ord(s2[j - 1]))
    return dp[m][n]


# ---------- Driver ----------
if __name__ == "__main__":
    for a, b in [("sea", "eat"), ("delete", "leet"), ("abc", "abc"), ("a", "b"), ("ab", "")]:
        print("recursive:", minimum_delete_sum_recursive(a, b))
        print("dp       :", minimum_delete_sum(a, b))
        print("---")

"""
Syntax notes (Python):
- ord(c) gives a character's code point; sum(map(ord, s)) sums a whole string.
- [[0] * (n + 1) for _ in range(m + 1)] builds independent rows (never [[0]*(n+1)]*(m+1)).
- A nested def can read the outer strings without passing them around.
"""
