"""
1039. Minimum Score Triangulation of Polygon  |  Medium  |  2-D Dynamic Programming
Link: https://leetcode.com/problems/minimum-score-triangulation-of-polygon/

Problem: Triangulate a convex polygon; triangle score = product of its vertex
         values. Minimise the total.

Examples:
  [1,2,3]          -> 6
  [3,7,4,5]        -> 144
  [1,3,1,4,1,5]    -> 13
  [1,3,1,4]        -> 7
  [2,2,2,2,2]      -> 24

Approaches:
  1. Plain recursion        Catalan-many triangulations, O(n) space
  2. Interval DP  ⭐        O(n^3) time, O(n^2) space   <- go-to
"""


# ---------- Approach 1: Plain Recursion ----------
def min_score_triangulation_recursive(values: list[int]) -> int:
    def solve(i: int, j: int) -> int:
        if j - i < 2:  # an edge, no triangle
            return 0
        return min(solve(i, k) + solve(k, j) + values[i] * values[k] * values[j]
                   for k in range(i + 1, j))  # apex of the triangle on edge (i, j)

    return solve(0, len(values) - 1)


# ---------- Approach 2: Interval DP ⭐ ----------
def min_score_triangulation(values: list[int]) -> int:
    n = len(values)
    dp = [[0] * n for _ in range(n)]  # dp[i][i+1] = 0
    for length in range(2, n):  # shorter intervals first
        for i in range(n - length):
            j = i + length
            dp[i][j] = min(dp[i][k] + dp[k][j] + values[i] * values[k] * values[j] for k in range(i + 1, j))
    return dp[0][n - 1]


# ---------- Driver ----------
if __name__ == "__main__":
    for v in [[1, 2, 3], [3, 7, 4, 5], [1, 3, 1, 4, 1, 5], [1, 3, 1, 4], [2, 2, 2, 2, 2]]:
        print("recursive:", min_score_triangulation_recursive(v))
        print("interval :", min_score_triangulation(v))
        print("---")

"""
Syntax notes (Python):
- min(generator) picks the best split without an explicit loop variable.
- Name the loop variable `length`, not `len`, to avoid shadowing the built-in.
- functools.cache on solve(i, j) would turn approach 1 into the top-down DP.
"""
