"""
0963. Minimum Area Rectangle II  |  Medium  |  Math & Geometry
Link: https://leetcode.com/problems/minimum-area-rectangle-ii/

Problem: Minimum area of a rectangle (any orientation) with corners among the
         given distinct points; 0 if none. Printed with 5 decimals.

Examples:
  [[1,2],[2,1],[1,0],[0,1]]                  -> 2.00000
  [[0,1],[2,1],[1,1],[1,0],[2,0]]            -> 1.00000
  [[0,3],[1,2],[3,1],[1,3],[2,1]]            -> 0.00000
  [[0,0],[0,1],[1,0],[1,1],[3,3]]            -> 1.00000
  [[1,0],[3,1],[2,3],[0,2],[5,5]]            -> 5.00000
  [[0,0]]                                    -> 0.00000

Approaches:
  1. Fix a corner and a right angle   O(n^3) time, O(n) space
  2. Diagonal grouping  ⭐             O(n^2 + sum bucket^2) time, O(n^2) space   <- go-to
"""

from collections import defaultdict
from itertools import combinations
from math import dist


# ---------- Approach 1: Fix a Corner and a Right Angle ----------
def min_area_free_rect_corner(pts: list[list[int]]) -> float:
    have = {tuple(p) for p in pts}
    best = 0.0
    for p in pts:
        others = [q for q in pts if q is not p]
        for q, r in combinations(others, 2):
            if (q[0] - p[0]) * (r[0] - p[0]) + (q[1] - p[1]) * (r[1] - p[1]) != 0:
                continue  # need a right angle at p
            if (q[0] + r[0] - p[0], q[1] + r[1] - p[1]) not in have:
                continue  # fourth corner missing
            area = dist(p, q) * dist(p, r)
            if best == 0 or area < best:
                best = area
    return best


# ---------- Approach 2: Diagonal Grouping ⭐ ----------
def min_area_free_rect(points: list[list[int]]) -> float:
    buckets: defaultdict[tuple[int, int, int], list[tuple[list[int], list[int]]]] = defaultdict(list)
    for p, q in combinations(points, 2):
        key = (p[0] + q[0], p[1] + q[1], (p[0] - q[0]) ** 2 + (p[1] - q[1]) ** 2)  # (2·mid, len²)
        buckets[key].append((p, q))
    best = 0.0
    for prs in buckets.values():
        for (p1, _), (p3, p4) in combinations(prs, 2):  # equal diagonals, shared midpoint
            area = dist(p1, p3) * dist(p1, p4)
            if best == 0 or area < best:
                best = area
    return best


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 2], [2, 1], [1, 0], [0, 1]], [[0, 1], [2, 1], [1, 1], [1, 0], [2, 0]],
             [[0, 3], [1, 2], [3, 1], [1, 3], [2, 1]], [[0, 0], [0, 1], [1, 0], [1, 1], [3, 3]],
             [[1, 0], [3, 1], [2, 3], [0, 2], [5, 5]], [[0, 0]]]
    for t in tests:
        print(f"corner  : {min_area_free_rect_corner(t):.5f}")
        print(f"diagonal: {min_area_free_rect(t):.5f}")
        print("---")

"""
Syntax notes (Python):
- itertools.combinations(xs, 2) yields each unordered pair once.
- math.dist(p, q) is the Euclidean distance between two points (Python 3.8+).
- Tuple keys (ints only) in a defaultdict(list) group pairs exactly, with no float rounding.
"""
