"""
1102. Path With Maximum Minimum Value  |  Medium  |  Advanced Graphs  (Premium)
Link: https://leetcode.com/problems/path-with-maximum-minimum-value/

Problem: Max over paths (top-left -> bottom-right, 4-dir) of the min cell value.

Examples:
  [[5,4,5],[1,2,6],[7,4,6]]                                               -> 4
  [[2,2,1,2,2,2],[1,2,2,2,1,2]]                                           -> 2
  [[3,4,6,3,4],[0,2,1,1,7],[8,8,3,2,7],[3,2,4,9,8],[4,1,2,0,0],[4,6,5,4,3]] -> 3
  [[3,1],[4,2]]                                                           -> 2
  [[7]]                                                                   -> 7

Approaches:
  1. Binary search on the score + BFS   O(mn log V) time, O(mn) space
  2. Max-heap Dijkstra  ⭐              O(mn log mn) time, O(mn) space   <- go-to
"""

import heapq
from collections import deque

DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


# ---------- Approach 1: Binary Search on the Score + BFS ----------
def maximum_minimum_path_binary(g: list[list[int]]) -> int:
    m, n = len(g), len(g[0])

    def reachable(t: int) -> bool:  # can we cross using only cells >= t?
        if g[0][0] < t:
            return False
        seen, q = {(0, 0)}, deque([(0, 0)])
        while q:
            r, c = q.popleft()
            if (r, c) == (m - 1, n - 1):
                return True
            for dr, dc in DIRS:
                nr, nc = r + dr, c + dc
                if 0 <= nr < m and 0 <= nc < n and (nr, nc) not in seen and g[nr][nc] >= t:
                    seen.add((nr, nc))
                    q.append((nr, nc))
        return False

    lo, hi = 0, min(g[0][0], g[-1][-1])  # answer can't beat either endpoint
    while lo < hi:  # largest feasible threshold
        mid = (lo + hi + 1) // 2
        if reachable(mid):
            lo = mid
        else:
            hi = mid - 1
    return lo


# ---------- Approach 2: Max-heap Dijkstra ⭐ ----------
def maximum_minimum_path(grid: list[list[int]]) -> int:
    m, n = len(grid), len(grid[0])
    best = [[-1] * n for _ in range(m)]
    best[0][0] = grid[0][0]
    pq = [(-grid[0][0], 0, 0)]  # negate: heapq is a min-heap
    while pq:
        neg, r, c = heapq.heappop(pq)
        s = -neg
        if (r, c) == (m - 1, n - 1):  # first pop of the target is optimal
            return s
        if s < best[r][c]:  # stale entry
            continue
        for dr, dc in DIRS:
            nr, nc = r + dr, c + dc
            if 0 <= nr < m and 0 <= nc < n:
                ns = min(s, grid[nr][nc])  # bottleneck never increases
                if ns > best[nr][nc]:
                    best[nr][nc] = ns
                    heapq.heappush(pq, (-ns, nr, nc))
    return -1


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[5, 4, 5], [1, 2, 6], [7, 4, 6]], [[2, 2, 1, 2, 2, 2], [1, 2, 2, 2, 1, 2]],
             [[3, 4, 6, 3, 4], [0, 2, 1, 1, 7], [8, 8, 3, 2, 7], [3, 2, 4, 9, 8], [4, 1, 2, 0, 0], [4, 6, 5, 4, 3]],
             [[3, 1], [4, 2]], [[7]]]
    for g in tests:
        print("binary  :", maximum_minimum_path_binary(g))
        print("dijkstra:", maximum_minimum_path(g))
        print("---")

"""
Syntax notes (Python):
- Push (-score, r, c) so heapq pops the largest score first.
- g[-1][-1] is the bottom-right cell.
- (lo + hi + 1) // 2 rounds up, so "lo = mid" always makes progress.
"""
