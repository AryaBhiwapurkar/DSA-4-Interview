"""
0664. Strange Printer  |  Hard  |  2-D Dynamic Programming
Link: https://leetcode.com/problems/strange-printer/

Problem: Each turn prints one character over a contiguous range (overwriting).
         Min turns to print s.

Examples:
  "aaabbb"   -> 2
  "aba"      -> 2
  "abab"     -> 3
  "abcabc"   -> 5
  "a"        -> 1

Approaches:
  1. Plain recursion        exponential time, O(n) space
  2. Interval DP  ⭐        O(n^3) time, O(n^2) space   <- go-to
"""


# ---------- Approach 1: Plain Recursion ----------
def strange_printer_recursive(s: str) -> int:
    def turns(i: int, j: int) -> int:
        if i > j:
            return 0
        best = 1 + turns(i + 1, j)  # s[i] gets its own stroke
        for k in range(i + 1, j + 1):
            if s[k] == s[i]:  # s[i]'s stroke extends to s[k]
                best = min(best, turns(i + 1, k - 1) + turns(k, j))
        return best

    return turns(0, len(s) - 1)


# ---------- Approach 2: Interval DP ⭐ ----------
def strange_printer(s: str) -> int:
    n = len(s)
    dp = [[0] * (n + 1) for _ in range(n + 1)]  # dp[i][j] = 0 when i > j

    def get(i: int, j: int) -> int:
        return 0 if i > j else dp[i][j]

    for i in range(n - 1, -1, -1):  # i downward: dp[i+1][...] is ready
        for j in range(i, n):
            best = 1 + get(i + 1, j)
            for k in range(i + 1, j + 1):
                if s[k] == s[i]:
                    best = min(best, get(i + 1, k - 1) + get(k, j))
            dp[i][j] = best
    return dp[0][n - 1]


# ---------- Driver ----------
if __name__ == "__main__":
    for s in ["aaabbb", "aba", "abab", "abcabc", "a"]:
        print("recursive:", strange_printer_recursive(s))
        print("interval :", strange_printer(s))
        print("---")

"""
Syntax notes (Python):
- A tiny get(i, j) helper keeps the empty-interval base case out of the main formula.
- range(i + 1, j + 1) includes j (range's end is exclusive).
- Adding functools.cache to turns() would make approach 1 the top-down DP.
"""
