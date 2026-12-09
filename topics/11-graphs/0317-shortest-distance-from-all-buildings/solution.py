"""
0317. Shortest Distance from All Buildings  |  Hard  |  Graphs  (Premium)
Link: https://leetcode.com/problems/shortest-distance-from-all-buildings/

Problem: 0 empty, 1 building, 2 obstacle. Min total walking distance from an
         empty cell to all buildings (through empty cells only); -1 if none.

Examples:
  [[1,0,2,0,1],[0,0,0,0,0],[0,0,1,0,0]]   -> 7
  [[1,0]]                                 -> 1
  [[1]]                                   -> -1
  [[1,2,0]]                               -> -1
  [[1,0,1]]                               -> 2

Approaches:
  1. BFS from each empty cell        O(E * mn) time, O(mn) space
  2. BFS from each building  ⭐      O(B * mn) time, O(mn) space   <- go-to
"""

from collections import deque
from typing import Callable

DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


def bfs(g: list[list[int]], sr: int, sc: int, visit: Callable[[int, int, int], None]) -> None:
    """BFS through empty cells; calls visit(r, c, d) for every cell reached at distance d."""
    m, n = len(g), len(g[0])
    seen, q = {(sr, sc)}, deque([(sr, sc, 0)])
    while q:
        r, c, d = q.popleft()
        for dr, dc in DIRS:
            nr, nc = r + dr, c + dc
            if 0 <= nr < m and 0 <= nc < n and (nr, nc) not in seen:
                seen.add((nr, nc))
                visit(nr, nc, d + 1)
                if g[nr][nc] == 0:  # only empty land is walkable
                    q.append((nr, nc, d + 1))


# ---------- Approach 1: BFS from Each Empty Cell ----------
def shortest_distance_from_empty(g: list[list[int]]) -> int:
    buildings = sum(row.count(1) for row in g)
    best = -1
    for r, row in enumerate(g):
        for c, v in enumerate(row):
            if v != 0:
                continue
            acc = [0, 0]  # [sum, buildings seen]

            def visit(x: int, y: int, d: int) -> None:
                if g[x][y] == 1:  # buildings are endpoints
                    acc[0] += d
                    acc[1] += 1

            bfs(g, r, c, visit)
            if acc[1] == buildings and (best == -1 or acc[0] < best):
                best = acc[0]
    return best


# ---------- Approach 2: BFS from Each Building ⭐ ----------
def shortest_distance(grid: list[list[int]]) -> int:
    m, n = len(grid), len(grid[0])
    total = [[0] * n for _ in range(m)]
    reach = [[0] * n for _ in range(m)]
    buildings = 0

    def visit(x: int, y: int, d: int) -> None:
        if grid[x][y] == 0:
            total[x][y] += d
            reach[x][y] += 1

    for r in range(m):
        for c in range(n):
            if grid[r][c] == 1:
                buildings += 1
                bfs(grid, r, c, visit)
    cands = [total[r][c] for r in range(m) for c in range(n)
             if grid[r][c] == 0 and reach[r][c] == buildings]  # must reach all
    return min(cands, default=-1)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 0, 2, 0, 1], [0, 0, 0, 0, 0], [0, 0, 1, 0, 0]], [[1, 0]], [[1]], [[1, 2, 0]], [[1, 0, 1]]]
    for g in tests:
        print("fromEmpty   :", shortest_distance_from_empty(g))
        print("fromBuilding:", shortest_distance(g))
        print("---")

"""
Syntax notes (Python):
- Passing a callback (visit) lets one BFS helper serve both approaches.
- min(list, default=-1) handles "no valid cell" without a special case.
- A mutable list (acc) lets a nested function update outer counters without nonlocal.
"""
