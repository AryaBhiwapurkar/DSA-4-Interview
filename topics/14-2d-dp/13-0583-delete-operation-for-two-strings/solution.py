"""
0583. Delete Operation for Two Strings  |  Medium  |  2-D DP
Link: https://leetcode.com/problems/delete-operation-for-two-strings/

Problem: Min single-character deletions (from either string) to make them equal.

Examples:
  "sea", "eat"            -> 2
  "leetcode", "etco"      -> 4
  "abc", "abc"            -> 0
  "abc", "xyz"            -> 6

Approaches:
  1. Direct delete-distance DP      O(mn) time, O(mn) space
  2. LCS, rolling row  ⭐           O(mn) time, O(n) space   <- go-to
"""


# ---------- Approach 1: Direct Delete-distance DP ----------
def min_distance_direct(a: str, b: str) -> int:
    m, n = len(a), len(b)
    dp = [[0] * (n + 1) for _ in range(m + 1)]
    for i in range(m + 1):
        dp[i][0] = i  # delete all of a's prefix
    for j in range(n + 1):
        dp[0][j] = j
    for i in range(1, m + 1):
        for j in range(1, n + 1):
            dp[i][j] = dp[i - 1][j - 1] if a[i - 1] == b[j - 1] else 1 + min(dp[i - 1][j], dp[i][j - 1])
    return dp[m][n]


# ---------- Approach 2: LCS, Rolling Row ⭐ ----------
def min_distance(word1: str, word2: str) -> int:
    m, n = len(word1), len(word2)
    dp = [0] * (n + 1)
    for i in range(1, m + 1):
        prev = 0  # dp[i-1][j-1]
        for j in range(1, n + 1):
            keep = dp[j]
            dp[j] = prev + 1 if word1[i - 1] == word2[j - 1] else max(dp[j], dp[j - 1])
            prev = keep
    return m + n - 2 * dp[n]  # each kept char saves one deletion per string


# ---------- Driver ----------
if __name__ == "__main__":
    for a, b in [("sea", "eat"), ("leetcode", "etco"), ("abc", "abc"), ("abc", "xyz")]:
        print("direct:", min_distance_direct(a, b))
        print("lcs   :", min_distance(a, b))
        print("---")

"""
Syntax notes (Python):
- [[0] * (n + 1) for _ in range(m + 1)] builds independent rows (never [[0]*(n+1)]*(m+1)).
- Rolling row: keep the diagonal in `prev`, save dp[j] before overwriting.
- Tuple unpacking in `for a, b in [...]` iterates string pairs.
"""
