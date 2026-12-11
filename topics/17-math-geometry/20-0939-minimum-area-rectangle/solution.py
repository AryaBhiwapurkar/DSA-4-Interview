"""
0939. Minimum Area Rectangle  |  Medium  |  Math & Geometry
Link: https://leetcode.com/problems/minimum-area-rectangle/

Problem: Min area of an axis-aligned rectangle with all 4 corners in the point set; 0 if none.

Examples:
  [[1,1],[1,3],[3,1],[3,3],[2,2]]             -> 4
  [[1,1],[1,3],[3,1],[3,3],[4,1],[4,3]]       -> 2
  [[1,1],[2,2],[3,3]]                         -> 0
  [[0,0],[0,5],[7,0],[7,5],[0,2],[7,2]]       -> 14

Approaches:
  1. Diagonal pairs + point set  ⭐                  O(n^2) time, O(n) space   <- go-to
  2. Group by column, last x per y-pair             O(sum k^2) time, O(n^2) space
"""

from collections import defaultdict
from itertools import combinations
from math import inf


# ---------- Approach 1: Diagonal Pairs + Point Set ⭐ ----------
def min_area_rect(points: list[list[int]]) -> int:
    pts = {(x, y) for x, y in points}
    best = inf
    for (x1, y1), (x2, y2) in combinations(points, 2):
        if x1 != x2 and y1 != y2 and (x1, y2) in pts and (x2, y1) in pts:  # diagonal with both other corners
            best = min(best, abs(x1 - x2) * abs(y1 - y2))
    return 0 if best == inf else best


# ---------- Approach 2: Group by Column, Last x per y-pair ----------
def min_area_rect_columns(points: list[list[int]]) -> int:
    cols = defaultdict(list)
    for x, y in points:
        cols[x].append(y)
    last, best = {}, inf  # (y1, y2) -> last x where both appeared
    for x in sorted(cols):
        for yp in combinations(sorted(cols[x]), 2):
            if yp in last:
                best = min(best, (x - last[yp]) * (yp[1] - yp[0]))
            last[yp] = x  # nearest earlier column gives the narrowest width
    return 0 if best == inf else best


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 1], [1, 3], [3, 1], [3, 3], [2, 2]], [[1, 1], [1, 3], [3, 1], [3, 3], [4, 1], [4, 3]],
             [[1, 1], [2, 2], [3, 3]], [[0, 0], [0, 5], [7, 0], [7, 5], [0, 2], [7, 2]]]
    for p in tests:
        print("diagonal:", min_area_rect(p))
        print("columns :", min_area_rect_columns(p))
        print("---")

"""
Syntax notes (Python):
- itertools.combinations(seq, 2) yields each unordered pair once.
- Tuples are hashable, so a set of (x, y) gives O(1) corner lookups.
- 0 if best == inf else best converts the "not found" sentinel.
"""
