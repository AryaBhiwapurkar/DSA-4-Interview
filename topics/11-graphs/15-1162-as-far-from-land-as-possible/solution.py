"""
1162. As Far from Land as Possible  |  Medium  |  Graphs
Link: https://leetcode.com/problems/as-far-from-land-as-possible/

Problem: n x n grid, 0 water, 1 land. Max over water cells of the Manhattan
         distance to the nearest land; -1 if there is no land or no water.

Examples:
  [[1,0,1],[0,0,0],[1,0,1]]   -> 2
  [[1,0,0],[0,0,0],[0,0,0]]   -> 4
  [[1,1],[1,1]]               -> -1
  [[0,0],[0,0]]               -> -1
  [[0,0,0],[0,1,0],[0,0,0]]   -> 2

Approaches:
  1. BFS from each water cell            O(n^4) time, O(n^2) space
  2. Multi-source BFS from all land  ⭐  O(n^2) time, O(n^2) space   <- go-to
"""

from collections import deque

DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


# ---------- Approach 1: BFS from Each Water Cell ----------
def max_distance_brute(grid: list[list[int]]) -> int:
    n, best = len(grid), -1
    for r in range(n):
        for c in range(n):
            if grid[r][c] != 0:
                continue
            seen, q, found = {(r, c)}, deque([(r, c, 0)]), -1
            while q:
                x, y, d = q.popleft()
                if grid[x][y] == 1:  # first land popped is the nearest
                    found = d
                    break
                for dx, dy in DIRS:
                    nx, ny = x + dx, y + dy
                    if 0 <= nx < n and 0 <= ny < n and (nx, ny) not in seen:
                        seen.add((nx, ny))
                        q.append((nx, ny, d + 1))
            if found == -1:  # no land anywhere
                return -1
            best = max(best, found)
    return best


# ---------- Approach 2: Multi-source BFS from All Land ⭐ ----------
def max_distance(grid: list[list[int]]) -> int:
    g = [row[:] for row in grid]
    n = len(g)
    q = deque((r, c) for r in range(n) for c in range(n) if g[r][c] == 1)
    if not q or len(q) == n * n:  # no land, or no water
        return -1
    layer = -1
    while q:
        layer += 1
        for _ in range(len(q)):
            x, y = q.popleft()
            for dx, dy in DIRS:
                nx, ny = x + dx, y + dy
                if 0 <= nx < n and 0 <= ny < n and g[nx][ny] == 0:
                    g[nx][ny] = 1  # mark on push
                    q.append((nx, ny))
    return layer  # depth of the last non-empty layer


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 0, 1], [0, 0, 0], [1, 0, 1]], [[1, 0, 0], [0, 0, 0], [0, 0, 0]],
             [[1, 1], [1, 1]], [[0, 0], [0, 0]], [[0, 0, 0], [0, 1, 0], [0, 0, 0]]]
    for g in tests:
        print("brute     :", max_distance_brute(g))
        print("multi-BFS :", max_distance(g))
        print("---")

"""
Syntax notes (Python):
- deque(generator) seeds a multi-source BFS in one expression.
- for _ in range(len(q)) fixes the layer size before new cells are appended.
- [row[:] for row in grid] copies the grid so marking doesn't touch the input.
"""
