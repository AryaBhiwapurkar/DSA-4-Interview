"""
0463. Island Perimeter  |  Easy  |  Graphs
Link: https://leetcode.com/problems/island-perimeter/

Problem: Perimeter of the single island (1s) in a grid.

Examples:
  [[0,1,0,0],[1,1,1,0],[0,1,0,0],[1,1,0,0]]   -> 16
  [[1]]                                       -> 4
  [[1,0]]                                     -> 4
  [[1,1],[1,0]]                               -> 8
  [[1,1,1]]                                   -> 8

Approaches:
  1. DFS counting boundary crossings   O(mn) time, O(mn) space
  2. Count per cell  ⭐                O(mn) time, O(1) space   <- go-to
"""

DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


# ---------- Approach 1: DFS Counting Boundary Crossings ----------
def island_perimeter_dfs(g: list[list[int]]) -> int:
    m, n = len(g), len(g[0])
    seen = set()

    def dfs(r: int, c: int) -> int:
        if not (0 <= r < m and 0 <= c < n) or not g[r][c]:  # crossed an edge
            return 1
        if (r, c) in seen:
            return 0
        seen.add((r, c))
        return sum(dfs(r + dr, c + dc) for dr, dc in DIRS)

    for r in range(m):
        for c in range(n):
            if g[r][c]:  # exactly one island
                return dfs(r, c)
    return 0


# ---------- Approach 2: Count Per Cell ⭐ ----------
def island_perimeter(grid: list[list[int]]) -> int:
    p = 0
    for r, row in enumerate(grid):
        for c, v in enumerate(row):
            if v:
                p += 4
                if r and grid[r - 1][c]:  # shared edge with the cell above
                    p -= 2
                if c and row[c - 1]:  # shared edge with the cell to the left
                    p -= 2
    return p


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[0, 1, 0, 0], [1, 1, 1, 0], [0, 1, 0, 0], [1, 1, 0, 0]], [[1]], [[1, 0]], [[1, 1], [1, 0]], [[1, 1, 1]]]
    for g in tests:
        print("dfs  :", island_perimeter_dfs(g))
        print("count:", island_perimeter(g))
        print("---")

"""
Syntax notes (Python):
- `if r and grid[r - 1][c]` skips row 0 (r == 0 is falsy) before indexing; grid[-1] would wrap.
- enumerate on rows and on each row gives indices and values together.
- not (0 <= r < m and 0 <= c < n) is the out-of-bounds test.
"""
