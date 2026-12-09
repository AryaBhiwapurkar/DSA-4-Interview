"""
0931. Minimum Falling Path Sum  |  Medium  |  2-D DP
Link: https://leetcode.com/problems/minimum-falling-path-sum/

Problem: Min sum of a path from row 0 to the last row, moving down or diagonally down.

Examples:
  [[2,1,3],[6,5,4],[7,8,9]]     -> 13
  [[-19,57],[-40,-5]]           -> -59
  [[7]]                         -> 7
  [[1,2,3],[4,5,6],[7,8,9]]     -> 12

Approaches:
  1. Recursion from each start     O(3^n * n) time, O(n) space
  2. Rolling-row DP  ⭐            O(n^2) time, O(n) space   <- go-to
"""

from math import inf


# ---------- Approach 1: Recursion from Each Start ----------
def min_falling_path_sum_brute(a: list[list[int]]) -> int:
    n = len(a)

    def fall(r: int, c: int) -> float:
        if not 0 <= c < n:
            return inf  # off the grid: never chosen
        if r == n - 1:
            return a[r][c]
        return a[r][c] + min(fall(r + 1, c - 1), fall(r + 1, c), fall(r + 1, c + 1))

    return min(fall(0, c) for c in range(n))


# ---------- Approach 2: Rolling-row DP ⭐ ----------
def min_falling_path_sum(matrix: list[list[int]]) -> int:
    n = len(matrix)
    prev = matrix[0][:]
    for r in range(1, n):
        # fresh row built from prev slices: min over prev[c-1..c+1] within bounds
        prev = [matrix[r][c] + min(prev[max(c - 1, 0):c + 2]) for c in range(n)]
    return min(prev)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[2, 1, 3], [6, 5, 4], [7, 8, 9]], [[-19, 57], [-40, -5]], [[7]], [[1, 2, 3], [4, 5, 6], [7, 8, 9]]]
    for g in tests:
        print("brute:", min_falling_path_sum_brute(g))
        print("dp   :", min_falling_path_sum(g))
        print("---")

"""
Syntax notes (Python):
- prev[max(c - 1, 0):c + 2] clamps the three parents; slices past the end just stop.
- A list comprehension builds the new row from the old one, so nothing is overwritten mid-row.
- 0 <= c < n chains comparisons for a bounds check.
"""
