"""
1254. Number of Closed Islands  |  Medium  |  Graphs
Link: https://leetcode.com/problems/number-of-closed-islands/

Problem: 0 = land, 1 = water. Count islands of 0s that touch no grid edge.

Examples:
  [[1,1,1,1,1,1,1,0],[1,0,0,0,0,1,1,0],[1,0,1,0,1,1,1,0],[1,0,0,0,0,1,0,1],[1,1,1,1,1,1,1,0]]   -> 2
  [[0,0,1,0,0],[0,1,0,1,0],[0,1,1,1,0]]                                                       -> 1
  [[1,1,1,1,1,1,1],[1,0,0,0,0,0,1],[1,0,1,1,1,0,1],[1,0,1,0,1,0,1],[1,0,1,1,1,0,1],[1,0,0,0,0,0,1],[1,1,1,1,1,1,1]]   -> 2
  [[0,0],[0,0]]                                                                               -> 0
  [[1,1,1,1],[1,0,1,0],[1,1,1,1]]                                                             -> 1

Approaches:
  1. Flood each island, track border contact   O(mn) time, O(mn) space
  2. Border flood, then count  ⭐               O(mn) time, O(mn) space   <- go-to
"""

DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


def flood(g: list[list[int]], r: int, c: int) -> bool:
    """Iterative flood: turns the land region at (r, c) into water; True if it touched the border."""
    m, n = len(g), len(g[0])
    border, stack = False, [(r, c)]
    g[r][c] = 1
    while stack:
        x, y = stack.pop()
        if x in (0, m - 1) or y in (0, n - 1):
            border = True
        for dx, dy in DIRS:
            nx, ny = x + dx, y + dy
            if 0 <= nx < m and 0 <= ny < n and g[nx][ny] == 0:
                g[nx][ny] = 1
                stack.append((nx, ny))
    return border


# ---------- Approach 1: Flood Each Island, Track Border Contact ----------
def closed_island_flag(grid: list[list[int]]) -> int:
    g = [row[:] for row in grid]
    count = 0
    for r in range(len(g)):
        for c in range(len(g[0])):
            if g[r][c] == 0 and not flood(g, r, c):  # flood always finishes the whole island
                count += 1
    return count


# ---------- Approach 2: Border Flood, Then Count ⭐ ----------
def closed_island(grid: list[list[int]]) -> int:
    g = [row[:] for row in grid]
    m, n = len(g), len(g[0])
    for r in range(m):
        for c in range(n):
            if (r in (0, m - 1) or c in (0, n - 1)) and g[r][c] == 0:
                flood(g, r, c)  # erase open land
    count = 0
    for r in range(m):
        for c in range(n):
            if g[r][c] == 0:
                flood(g, r, c)
                count += 1
    return count


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [
        [[1, 1, 1, 1, 1, 1, 1, 0], [1, 0, 0, 0, 0, 1, 1, 0], [1, 0, 1, 0, 1, 1, 1, 0], [1, 0, 0, 0, 0, 1, 0, 1], [1, 1, 1, 1, 1, 1, 1, 0]],
        [[0, 0, 1, 0, 0], [0, 1, 0, 1, 0], [0, 1, 1, 1, 0]],
        [[1, 1, 1, 1, 1, 1, 1], [1, 0, 0, 0, 0, 0, 1], [1, 0, 1, 1, 1, 0, 1], [1, 0, 1, 0, 1, 0, 1], [1, 0, 1, 1, 1, 0, 1], [1, 0, 0, 0, 0, 0, 1], [1, 1, 1, 1, 1, 1, 1]],
        [[0, 0], [0, 0]],
        [[1, 1, 1, 1], [1, 0, 1, 0], [1, 1, 1, 1]]]
    for g in tests:
        print("flag  :", closed_island_flag(g))
        print("border:", closed_island(g))
        print("---")

"""
Syntax notes (Python):
- x in (0, m - 1) is a compact "is on the first or last row" test.
- [row[:] for row in grid] copies the grid so each approach floods its own version.
- An explicit list used as a stack (append/pop) avoids the recursion limit.
"""
