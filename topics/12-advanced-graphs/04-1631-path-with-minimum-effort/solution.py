"""
1631. Path With Minimum Effort  |  Medium  |  Advanced Graphs
Link: https://leetcode.com/problems/path-with-minimum-effort/

Problem: Min over paths (top-left -> bottom-right) of the max |height step|.

Examples:
  [[1,2,2],[3,8,2],[5,3,5]]                                             -> 2
  [[1,2,3],[3,8,4],[5,3,5]]                                             -> 1
  [[1,2,1,1,1],[1,2,1,2,1],[1,2,1,2,1],[1,2,1,2,1],[1,1,1,2,1]]         -> 0
  [[5]]                                                                 -> 0
  [[1,10],[2,3]]                                                        -> 1

Approaches:
  1. Binary search on effort + BFS   O(mn log H) time, O(mn) space
  2. Dijkstra (minimax)  ⭐          O(mn log mn) time, O(mn) space   <- go-to
"""

import heapq
from collections import deque
from math import inf

DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


# ---------- Approach 1: Binary Search on Effort + BFS ----------
def minimum_effort_path_binary(h: list[list[int]]) -> int:
    m, n = len(h), len(h[0])

    def connects(limit: int) -> bool:  # can we cross using steps <= limit?
        seen, q = {(0, 0)}, deque([(0, 0)])
        while q:
            r, c = q.popleft()
            if (r, c) == (m - 1, n - 1):
                return True
            for dr, dc in DIRS:
                nr, nc = r + dr, c + dc
                if 0 <= nr < m and 0 <= nc < n and (nr, nc) not in seen and abs(h[nr][nc] - h[r][c]) <= limit:
                    seen.add((nr, nc))
                    q.append((nr, nc))
        return False

    lo, hi = 0, 10**6
    while lo < hi:  # smallest limit that connects the corners
        mid = (lo + hi) // 2
        if connects(mid):
            hi = mid
        else:
            lo = mid + 1
    return lo


# ---------- Approach 2: Dijkstra (Minimax) ⭐ ----------
def minimum_effort_path(heights: list[list[int]]) -> int:
    m, n = len(heights), len(heights[0])
    best = [[inf] * n for _ in range(m)]
    best[0][0] = 0
    pq = [(0, 0, 0)]  # (effort, r, c)
    while pq:
        e, r, c = heapq.heappop(pq)
        if (r, c) == (m - 1, n - 1):  # first pop of the target is optimal
            return e
        if e > best[r][c]:  # stale heap entry
            continue
        for dr, dc in DIRS:
            nr, nc = r + dr, c + dc
            if 0 <= nr < m and 0 <= nc < n:
                ne = max(e, abs(heights[nr][nc] - heights[r][c]))  # max, not +
                if ne < best[nr][nc]:
                    best[nr][nc] = ne
                    heapq.heappush(pq, (ne, nr, nc))
    return 0


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 2, 2], [3, 8, 2], [5, 3, 5]], [[1, 2, 3], [3, 8, 4], [5, 3, 5]],
             [[1, 2, 1, 1, 1], [1, 2, 1, 2, 1], [1, 2, 1, 2, 1], [1, 2, 1, 2, 1], [1, 1, 1, 2, 1]],
             [[5]], [[1, 10], [2, 3]]]
    for g in tests:
        print("binary  :", minimum_effort_path_binary(g))
        print("dijkstra:", minimum_effort_path(g))
        print("---")

"""
Syntax notes (Python):
- (r, c) == (m - 1, n - 1) compares tuples in one go.
- 10**6 is an int power; math.inf is a float sentinel that compares with ints.
- heapq with (effort, r, c) tuples pops the smallest effort first.
"""
