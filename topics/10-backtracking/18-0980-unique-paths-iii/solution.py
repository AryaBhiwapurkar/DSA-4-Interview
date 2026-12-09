"""
0980. Unique Paths III  |  Hard  |  Backtracking
Link: https://leetcode.com/problems/unique-paths-iii/

Problem: Count 4-directional walks from 1 (start) to 2 (end) that visit
         every non-obstacle cell exactly once (-1 = obstacle).

Examples:
  [[1,0,0,0],[0,0,0,0],[0,0,2,-1]]   -> 2
  [[1,0,0,0],[0,0,0,0],[0,0,0,2]]    -> 4
  [[0,1],[2,0]]                      -> 0
  [[1,2]]                            -> 1
  [[1,-1,2]]                         -> 0

Approaches:
  1. Backtracking DFS  ⭐     O(3^cells) worst time, O(cells) space   <- go-to
  2. Bitmask memo DP          O(cells^2 * 2^cells) time, O(cells * 2^cells) space
"""

from functools import cache

DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


# ---------- Approach 1: Backtracking DFS ⭐ ----------
def unique_paths_iii(grid: list[list[int]]) -> int:
    g = [row[:] for row in grid]  # work on a copy
    m, n = len(g), len(g[0])
    open_cells = sum(v != -1 for row in g for v in row)  # start, end and zeros
    sr, sc = next((r, c) for r in range(m) for c in range(n) if g[r][c] == 1)

    def dfs(r: int, c: int, left: int) -> int:
        if not (0 <= r < m and 0 <= c < n) or g[r][c] == -1:
            return 0
        if g[r][c] == 2:
            return int(left == 1)  # end must be the last unvisited cell
        saved, g[r][c] = g[r][c], -1  # mark visited
        ways = sum(dfs(r + dr, c + dc, left - 1) for dr, dc in DIRS)
        g[r][c] = saved  # unmark
        return ways

    return dfs(sr, sc, open_cells)


# ---------- Approach 2: Bitmask Memo DP ----------
def unique_paths_iii_memo(g: list[list[int]]) -> int:
    m, n = len(g), len(g[0])
    full = start = end = 0
    for r in range(m):
        for c in range(n):
            cid = r * n + c
            if g[r][c] != -1:
                full |= 1 << cid
            if g[r][c] == 1:
                start = cid
            if g[r][c] == 2:
                end = cid

    @cache
    def f(cell: int, mask: int) -> int:  # ways to finish from cell
        if cell == end:
            return int(mask == full)
        r, c = divmod(cell, n)
        ways = 0
        for dr, dc in DIRS:
            nr, nc = r + dr, c + dc
            if 0 <= nr < m and 0 <= nc < n and g[nr][nc] != -1:
                nid = nr * n + nc
                if not mask >> nid & 1:
                    ways += f(nid, mask | 1 << nid)
        return ways

    return f(start, 1 << start)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 0, 0, 0], [0, 0, 0, 0], [0, 0, 2, -1]], [[1, 0, 0, 0], [0, 0, 0, 0], [0, 0, 0, 2]],
             [[0, 1], [2, 0]], [[1, 2]], [[1, -1, 2]]]
    for g in tests:
        print("dfs :", unique_paths_iii(g))
        print("memo:", unique_paths_iii_memo(g))
        print("---")

"""
Syntax notes (Python):
- saved, g[r][c] = g[r][c], -1 saves and overwrites in one tuple assignment.
- next(generator) returns the first match (the start cell).
- @functools.cache memoises f(cell, mask) automatically.
- divmod(cell, n) gives (row, col) from a flat index.
"""
