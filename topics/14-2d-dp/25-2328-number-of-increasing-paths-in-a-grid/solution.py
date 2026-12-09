"""
2328. Number of Increasing Paths in a Grid  |  Hard  |  2-D Dynamic Programming
Link: https://leetcode.com/problems/number-of-increasing-paths-in-a-grid/

Problem: Count strictly increasing 4-directional paths (single cells count), mod 1e9+7.

Examples:
  [[1,1],[3,4]]        -> 8
  [[1],[2]]            -> 3
  [[1,2],[3,4]]        -> 10
  [[5,5],[5,5]]        -> 4
  [[7]]                -> 1

Approaches:
  1. DFS from every cell, no memo   exponential time, O(mn) space
  2. DFS + memo  ⭐                 O(mn) time, O(mn) space   <- go-to
"""

import sys
from functools import cache

sys.setrecursionlimit(1 << 20)  # an increasing snake can be 10^5 cells deep

MOD = 10**9 + 7
DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


# ---------- Approach 1: DFS from Every Cell, No Memo ----------
def count_paths_brute(g: list[list[int]]) -> int:
    m, n = len(g), len(g[0])

    def count_from(r: int, c: int) -> int:
        total = 1  # the path that stops here
        for dr, dc in DIRS:
            nr, nc = r + dr, c + dc
            if 0 <= nr < m and 0 <= nc < n and g[nr][nc] > g[r][c]:
                total += count_from(nr, nc)
        return total % MOD

    return sum(count_from(r, c) for r in range(m) for c in range(n)) % MOD


# ---------- Approach 2: DFS + Memo ⭐ ----------
def count_paths(grid: list[list[int]]) -> int:
    m, n = len(grid), len(grid[0])

    @cache
    def ways(r: int, c: int) -> int:
        total = 1
        for dr, dc in DIRS:
            nr, nc = r + dr, c + dc
            if 0 <= nr < m and 0 <= nc < n and grid[nr][nc] > grid[r][c]:  # strictly up: no cycles
                total += ways(nr, nc)
        return total % MOD

    return sum(ways(r, c) for r in range(m) for c in range(n)) % MOD


# ---------- Driver ----------
if __name__ == "__main__":
    for g in [[[1, 1], [3, 4]], [[1], [2]], [[1, 2], [3, 4]], [[5, 5], [5, 5]], [[7]]]:
        print("brute:", count_paths_brute(g))
        print("memo :", count_paths(g))
        print("---")

"""
Syntax notes (Python):
- @functools.cache on a nested function memoises per call of count_paths (fresh cache each time).
- sum(gen) % MOD: Python ints are unbounded, so one final mod is enough for small inputs.
- 0 <= nr < m chains both bound checks.
"""
