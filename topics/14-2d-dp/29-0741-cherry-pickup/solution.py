"""
0741. Cherry Pickup  |  Hard  |  2-D Dynamic Programming
Link: https://leetcode.com/problems/cherry-pickup/

Problem: n x n grid of 0 / 1 (cherry) / -1 (thorn). Walk top-left -> bottom-right
         (right/down) and back (left/up); max cherries collected (each once), or 0.

Examples:
  [[0,1,-1],[1,0,-1],[1,1,1]]     -> 5
  [[1,1,-1],[1,-1,1],[-1,1,1]]    -> 0
  [[1]]                           -> 1
  [[1,1,1,1,0,0,0],[0,0,0,1,0,0,0],[0,0,0,1,0,0,1],[1,0,0,1,0,0,0],
   [0,0,0,1,0,0,0],[0,0,0,1,0,0,0],[0,0,0,1,1,1,1]]   -> 15  (greedy gets less)

Approaches:
  1. Memo DFS on (r1, c1, r2)  ⭐        O(n^3) time, O(n^3) space   <- go-to
  2. Step-indexed bottom-up DP          O(n^3) time, O(n^2) space
"""

from functools import cache
from math import inf


# ---------- Approach 1: Memo DFS on (r1, c1, r2) ⭐ ----------
def cherry_pickup(grid: list[list[int]]) -> int:
    n = len(grid)

    @cache
    def dfs(r1: int, c1: int, r2: int) -> float:
        c2 = r1 + c1 - r2  # both walkers are on diagonal r + c = t
        if max(r1, c1, r2, c2) >= n or grid[r1][c1] == -1 or grid[r2][c2] == -1:
            return -inf
        if r1 == c1 == n - 1:
            return grid[r1][c1]
        gain = grid[r1][c1] + (grid[r2][c2] if r1 != r2 else 0)  # shared cell counts once
        return gain + max(dfs(r1 + 1, c1, r2 + 1), dfs(r1 + 1, c1, r2), dfs(r1, c1 + 1, r2 + 1), dfs(r1, c1 + 1, r2))

    best = dfs(0, 0, 0)
    return 0 if best == -inf else int(best)  # no round trip -> 0


# ---------- Approach 2: Step-indexed Bottom-up DP ----------
def cherry_pickup_bottom_up(grid: list[list[int]]) -> int:
    n = len(grid)
    dp = [[-1] * n for _ in range(n)]  # dp[r1][r2] for the current step, -1 = unreachable
    dp[0][0] = grid[0][0]
    for t in range(1, 2 * n - 1):
        nd = [[-1] * n for _ in range(n)]
        lo, hi = max(0, t - (n - 1)), min(n - 1, t)
        for r1 in range(lo, hi + 1):
            for r2 in range(lo, hi + 1):
                c1, c2 = t - r1, t - r2
                if grid[r1][c1] == -1 or grid[r2][c2] == -1:
                    continue
                best = max(dp[a][b] for a in (r1 - 1, r1) for b in (r2 - 1, r2) if a >= 0 and b >= 0)
                if best < 0:
                    continue
                nd[r1][r2] = best + grid[r1][c1] + (grid[r2][c2] if r1 != r2 else 0)
        dp = nd
    return max(0, dp[n - 1][n - 1])


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[0, 1, -1], [1, 0, -1], [1, 1, 1]], [[1, 1, -1], [1, -1, 1], [-1, 1, 1]], [[1]],
             [[1, 1, 1, 1, 0, 0, 0], [0, 0, 0, 1, 0, 0, 0], [0, 0, 0, 1, 0, 0, 1], [1, 0, 0, 1, 0, 0, 0],
              [0, 0, 0, 1, 0, 0, 0], [0, 0, 0, 1, 0, 0, 0], [0, 0, 0, 1, 1, 1, 1]]]
    for g in tests:
        print("memo    :", cherry_pickup(g))
        print("bottomUp:", cherry_pickup_bottom_up(g))
        print("---")

"""
Syntax notes (Python):
- @cache on a nested function memoises on its arguments for this call only.
- -math.inf absorbs any + gain, so blocked branches lose every max automatically.
- A generator with two `for` clauses and an `if` walks the 4 previous states with bounds checks.
"""
