"""
0850. Rectangle Area II  |  Hard  |  Intervals
Link: https://leetcode.com/problems/rectangle-area-ii/

Problem: Total area covered by the union of axis-aligned rectangles
         [x1, y1, x2, y2], modulo 1e9 + 7.

Examples:
  [[0,0,2,2],[1,0,2,3],[1,0,3,1]]          -> 6
  [[0,0,1000000000,1000000000]]            -> 49
  [[0,0,1,1],[2,2,3,3]]                    -> 2
  [[0,0,3,3],[1,1,2,2]]                    -> 9
  [[0,0,0,5],[1,1,4,1]]                    -> 0

Approaches:
  1. Coordinate compression grid            O(n^3) time, O(n^2) space
  2. Sweep line with merged y-intervals  ⭐ O(n^2 log n) time, O(n) space   <- go-to
"""

from bisect import bisect_left

MOD = 10**9 + 7


# ---------- Approach 1: Coordinate Compression Grid ----------
def rectangle_area_grid(rects: list[list[int]]) -> int:
    xs = sorted({v for r in rects for v in (r[0], r[2])})
    ys = sorted({v for r in rects for v in (r[1], r[3])})
    cov = [[False] * len(ys) for _ in xs]
    for x1, y1, x2, y2 in rects:
        for i in range(bisect_left(xs, x1), bisect_left(xs, x2)):
            for j in range(bisect_left(ys, y1), bisect_left(ys, y2)):
                cov[i][j] = True
    area = sum((xs[i + 1] - xs[i]) * (ys[j + 1] - ys[j])
               for i in range(len(xs) - 1) for j in range(len(ys) - 1) if cov[i][j])
    return area % MOD


# ---------- Approach 2: Sweep Line with Merged y-Intervals ⭐ ----------
def union_length(iv: list[tuple[int, int]]) -> int:  # Merge Intervals on the active set
    total, cur_start, cur_end = 0, -1, -1
    for a, b in sorted(iv):
        if a > cur_end:
            total += cur_end - cur_start
            cur_start, cur_end = a, b
        else:
            cur_end = max(cur_end, b)
    return total + (cur_end - cur_start)


def rectangle_area(rectangles: list[list[int]]) -> int:
    events = []  # (x, 0 enter / 1 leave, y1, y2): enters sort first on ties
    for x1, y1, x2, y2 in rectangles:
        events += [(x1, 0, y1, y2), (x2, 1, y1, y2)]
    events.sort()
    active: list[tuple[int, int]] = []
    area, prev_x = 0, events[0][0]
    for x, typ, y1, y2 in events:
        area += (x - prev_x) * union_length(active)  # strip ending at x first
        if typ == 0:
            active.append((y1, y2))
        else:
            active.remove((y1, y2))  # removes one copy
        prev_x = x
    return area % MOD


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[0, 0, 2, 2], [1, 0, 2, 3], [1, 0, 3, 1]], [[0, 0, 1000000000, 1000000000]],
             [[0, 0, 1, 1], [2, 2, 3, 3]], [[0, 0, 3, 3], [1, 1, 2, 2]], [[0, 0, 0, 5], [1, 1, 4, 1]]]
    for t in tests:
        print("grid :", rectangle_area_grid(t))
        print("sweep:", rectangle_area(t))
        print("---")

"""
Syntax notes (Python):
- sorted({set comprehension}) deduplicates and sorts coordinates in one step.
- bisect_left(xs, x) maps a coordinate to its compressed index.
- list.remove(x) deletes the first equal element only (one copy).
- Python ints are unbounded, so the mod can wait until the end.
"""
