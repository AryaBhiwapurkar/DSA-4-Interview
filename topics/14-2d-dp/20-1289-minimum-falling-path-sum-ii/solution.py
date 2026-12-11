"""
1289. Minimum Falling Path Sum II  |  Hard  |  2-D Dynamic Programming
Link: https://leetcode.com/problems/minimum-falling-path-sum-ii/

Problem: Pick one cell per row of an n x n grid, adjacent rows in different
         columns; minimise the sum.

Examples:
  [[1,2,3],[4,5,6],[7,8,9]]                     -> 13
  [[7]]                                         -> 7
  [[2,2,1,2,2],[2,2,1,2,2],[2,2,1,2,2]]         -> 4   (extra: tie handling)
  [[-73,61],[-21,-93]]                          -> -94 (extra: negatives)

Approaches:
  1. Plain row DP           O(n^3) time, O(n) space
  2. Top-2 row DP  ⭐       O(n^2) time, O(1) space   <- go-to
"""

from math import inf


# ---------- Approach 1: Plain Row DP ----------
def min_falling_path_sum_plain(g: list[list[int]]) -> int:
    prev = g[0][:]
    for row in g[1:]:
        prev = [v + min(prev[p] for p in range(len(row)) if p != c)  # any other column
                for c, v in enumerate(row)]
    return min(prev)


# ---------- Approach 2: Top-2 Row DP ⭐ ----------
def min_falling_path_sum(grid: list[list[int]]) -> int:
    n = len(grid)
    if n == 1:
        return grid[0][0]  # no other column exists
    min1, idx1, min2 = 0, -1, 0  # summary of the previous row (virtual row of zeros)
    for row in grid:
        n1, i1, n2 = inf, -1, inf
        for c, cell in enumerate(row):
            v = cell + (min2 if c == idx1 else min1)  # can't reuse the min's own column
            if v < n1:
                n1, i1, n2 = v, c, n1  # old best slides to second
            elif v < n2:
                n2 = v
        min1, idx1, min2 = n1, i1, n2
    return min1


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 2, 3], [4, 5, 6], [7, 8, 9]], [[7]], [[2, 2, 1, 2, 2], [2, 2, 1, 2, 2], [2, 2, 1, 2, 2]],
             [[-73, 61], [-21, -93]]]
    for g in tests:
        print("plain:", min_falling_path_sum_plain(g))
        print("top2 :", min_falling_path_sum(g))
        print("---")

"""
Syntax notes (Python):
- n1, i1, n2 = v, c, n1 updates the top-2 summary in one tuple assignment (right side is evaluated first).
- min(gen) with a condition (`if p != c`) skips one column inside a generator.
- math.inf works as a sentinel when comparing with ints.
"""
