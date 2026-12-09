"""
0407. Trapping Rain Water II  |  Hard  |  Heap / Priority Queue
Link: https://leetcode.com/problems/trapping-rain-water-ii/

Problem: Water trapped on an m x n height grid (water spills off the border).

Examples:
  [[1,4,3,1,3,2],[3,2,1,3,2,4],[2,3,3,2,3,1]]                         -> 4
  [[3,3,3,3,3],[3,2,2,2,3],[3,2,1,2,3],[3,2,2,2,3],[3,3,3,3,3]]       -> 10
  [[5,5,5,5],[5,1,1,5],[5,1,5,5],[5,2,5,8]]                           -> 3
  [[1,1],[1,1]]                                                       -> 0

Approaches:
  1. Iterative relaxation           O((mn)^2) worst time, O(mn) space
  2. Min-heap from the border  ⭐   O(mn log mn) time, O(mn) space   <- go-to
"""

import heapq
from math import inf

DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


# ---------- Approach 1: Iterative Relaxation ----------
def trap_rain_water_relax(h: list[list[int]]) -> int:
    m, n = len(h), len(h[0])
    border = lambda r, c: r in (0, m - 1) or c in (0, n - 1)
    level = [[h[r][c] if border(r, c) else inf for c in range(n)] for r in range(m)]
    changed = True
    while changed:
        changed = False
        for r in range(1, m - 1):
            for c in range(1, n - 1):
                lowest = min(level[r + dr][c + dc] for dr, dc in DIRS)
                nl = max(h[r][c], lowest)  # spill over the lowest neighbour level
                if nl < level[r][c]:
                    level[r][c], changed = nl, True
    return sum(level[r][c] - h[r][c] for r in range(m) for c in range(n))


# ---------- Approach 2: Min-heap from the Border ⭐ ----------
def trap_rain_water(h: list[list[int]]) -> int:
    m, n = len(h), len(h[0])
    seen = [[False] * n for _ in range(m)]
    pq = []
    for r in range(m):
        for c in range(n):
            if r in (0, m - 1) or c in (0, n - 1):
                pq.append((h[r][c], r, c))
                seen[r][c] = True
    heapq.heapify(pq)
    water = 0
    while pq:
        lvl, r, c = heapq.heappop(pq)
        for dr, dc in DIRS:
            nr, nc = r + dr, c + dc
            if 0 <= nr < m and 0 <= nc < n and not seen[nr][nc]:
                seen[nr][nc] = True  # mark on push: each cell handled once
                water += max(0, lvl - h[nr][nc])  # lowest exit is lvl
                heapq.heappush(pq, (max(lvl, h[nr][nc]), nr, nc))
    return water


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 4, 3, 1, 3, 2], [3, 2, 1, 3, 2, 4], [2, 3, 3, 2, 3, 1]],
             [[3, 3, 3, 3, 3], [3, 2, 2, 2, 3], [3, 2, 1, 2, 3], [3, 2, 2, 2, 3], [3, 3, 3, 3, 3]],
             [[5, 5, 5, 5], [5, 1, 1, 5], [5, 1, 5, 5], [5, 2, 5, 8]], [[1, 1], [1, 1]]]
    for g in tests:
        print("relax:", trap_rain_water_relax(g))
        print("heap :", trap_rain_water(g))
        print("---")

"""
Syntax notes (Python):
- [[False] * n for _ in range(m)] builds independent rows ([[False]*n]*m would alias them).
- 0 <= nr < m and 0 <= nc < n: chained comparisons for bounds checks.
- heapq.heapify on the border list is O(mn) instead of mn pushes.
"""
