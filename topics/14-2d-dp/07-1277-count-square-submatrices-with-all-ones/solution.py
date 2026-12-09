"""
1277. Count Square Submatrices with All Ones  |  Medium  |  2-D DP
Link: https://leetcode.com/problems/count-square-submatrices-with-all-ones/

Problem: Count all square submatrices made only of 1s.

Examples:
  [[0,1,1,1],[1,1,1,1],[0,1,1,1]]   -> 15
  [[1,0,1],[1,1,0],[1,1,0]]         -> 7
  [[0]]                             -> 0
  [[1,1],[1,1]]                     -> 5

Approaches:
  1. Every corner and size              O(mn * min(m,n)^2) time, O(1) space
  2. Maximal-square DP + sum  ⭐        O(mn) time, O(n) space   <- go-to
"""


# ---------- Approach 1: Every Corner and Size ----------
def count_squares_brute(a: list[list[int]]) -> int:
    m, n, total = len(a), len(a[0]), 0
    for r in range(m):
        for c in range(n):
            k = 1
            while r + k <= m and c + k <= n:
                # check the new bottom row and right column of the k x k square
                if not all(a[r + k - 1][c + i] and a[r + i][c + k - 1] for i in range(k)):
                    break  # bigger squares contain this one
                total += 1
                k += 1
    return total


# ---------- Approach 2: Maximal-square DP + Sum ⭐ ----------
def count_squares(matrix: list[list[int]]) -> int:
    n, total = len(matrix[0]), 0
    dp = [0] * (n + 1)  # dp[c+1] = side ending at (r, c)
    for row in matrix:
        diag = 0  # dp of (r-1, c-1)
        for c, v in enumerate(row):
            up = dp[c + 1]
            dp[c + 1] = 1 + min(up, dp[c], diag) if v else 0
            diag = up
            total += dp[c + 1]  # side k => k squares end here
    return total


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[0, 1, 1, 1], [1, 1, 1, 1], [0, 1, 1, 1]], [[1, 0, 1], [1, 1, 0], [1, 1, 0]], [[0]], [[1, 1], [1, 1]]]
    for g in tests:
        print("brute:", count_squares_brute(g))
        print("dp   :", count_squares(g))
        print("---")

"""
Syntax notes (Python):
- dp of length n + 1 with index c + 1 avoids a special case for column 0.
- all(gen) short-circuits on the first 0 in the new row/column.
- enumerate(row) gives (column, value) without indexing the matrix twice.
"""
