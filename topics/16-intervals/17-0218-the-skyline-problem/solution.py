"""
0218. The Skyline Problem  |  Hard  |  Intervals
Link: https://leetcode.com/problems/the-skyline-problem/

Problem: Buildings [left, right, height]; return the outline's key points
         [x, h] where the height changes.

Examples:
  [[2,9,10],[3,7,15],[5,12,12],[15,20,10],[19,24,8]]
                        -> [[2,10],[3,15],[7,12],[12,0],[15,10],[20,8],[24,0]]
  [[0,2,3],[2,5,3]]     -> [[0,3],[5,0]]
  [[1,2,1],[1,2,2],[1,2,3]]   -> [[1,3],[2,0]]
  [[1,5,3],[2,4,1]]     -> [[1,3],[5,0]]

Approaches:
  1. Height at every edge, brute force        O(n^2) time, O(n) space
  2. Sweep + max-heap with lazy removal  ⭐   O(n log n) time, O(n) space   <- go-to
"""

import heapq


def edges(buildings: list[list[int]]) -> list[int]:
    """Every left and right edge, sorted, unique."""
    return sorted({x for l, r, _ in buildings for x in (l, r)})


# ---------- Approach 1: Height at Every Edge, Brute Force ----------
def get_skyline_brute(buildings: list[list[int]]) -> list[list[int]]:
    res: list[list[int]] = []
    for x in edges(buildings):
        h = max((bh for l, r, bh in buildings if l <= x < r), default=0)  # right edge not included
        if not res or res[-1][1] != h:
            res.append([x, h])
    return res


# ---------- Approach 2: Sweep + Max-heap with Lazy Removal ⭐ ----------
def get_skyline(buildings: list[list[int]]) -> list[list[int]]:
    res: list[list[int]] = []
    heap: list[tuple[int, int]] = []  # (-height, right): tallest on top
    i = 0  # next building to push (input sorted by left)
    for x in edges(buildings):
        while i < len(buildings) and buildings[i][0] <= x:  # all starts at x before reading top
            heapq.heappush(heap, (-buildings[i][2], buildings[i][1]))
            i += 1
        while heap and heap[0][1] <= x:  # ended: lazy removal from the top
            heapq.heappop(heap)
        h = -heap[0][0] if heap else 0
        if not res or res[-1][1] != h:  # only on change
            res.append([x, h])
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[2, 9, 10], [3, 7, 15], [5, 12, 12], [15, 20, 10], [19, 24, 8]], [[0, 2, 3], [2, 5, 3]],
             [[1, 2, 1], [1, 2, 2], [1, 2, 3]], [[1, 5, 3], [2, 4, 1]]]
    for b in tests:
        print("brute:", get_skyline_brute(b))
        print("heap :", get_skyline(b))
        print("---")

"""
Syntax notes (Python):
- sorted({...}) dedupes with a set comprehension, then sorts.
- max(generator, default=0) handles "no building covers x".
- Push (-height, right) to use heapq as a max-heap on height.
"""
