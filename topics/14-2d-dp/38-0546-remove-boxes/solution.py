"""
0546. Remove Boxes  |  Hard  |  2-D Dynamic Programming
Link: https://leetcode.com/problems/remove-boxes/

Problem: Removing k adjacent boxes of one colour scores k*k. Max total score
         to empty the row.

Examples:
  [1,3,2,2,2,3,4,3,1]   -> 23
  [1,1,1]               -> 9
  [1]                   -> 1
  [1,2,1]               -> 5
  [1,2,1,2,1]           -> 11

Approaches:
  1. Brute force over board states (memo on the row)   exponential
  2. 3-D memo dp(i, j, k)  ⭐                          O(n^4) time, O(n^3) space   <- go-to
"""

import sys
from functools import cache
from itertools import groupby

sys.setrecursionlimit(10_000)


# ---------- Approach 1: Brute Force over Board States ----------
def remove_boxes_brute(boxes: list[int]) -> int:
    @cache
    def go(b: tuple[int, ...]) -> int:
        best, i = 0, 0
        for _, grp in groupby(b):  # remove each maximal run
            length = len(list(grp))
            best = max(best, length * length + go(b[:i] + b[i + length:]))
            i += length
        return best

    return go(tuple(boxes))


# ---------- Approach 2: 3-D Memo dp(i, j, k) ⭐ ----------
def remove_boxes(boxes: list[int]) -> int:
    @cache
    def dp(i: int, j: int, k: int) -> int:
        if i > j:
            return 0
        while i + 1 <= j and boxes[i + 1] == boxes[i]:  # absorb the equal run
            i += 1
            k += 1
        res = (k + 1) ** 2 + dp(i + 1, j, 0)  # remove box i with its friends now
        for mid in range(i + 1, j + 1):
            if boxes[mid] == boxes[i]:  # clear i+1..mid-1 first, then join box mid
                res = max(res, dp(i + 1, mid - 1, 0) + dp(mid, j, k + 1))
        return res

    return dp(0, len(boxes) - 1, 0)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[1, 3, 2, 2, 2, 3, 4, 3, 1], [1, 1, 1], [1], [1, 2, 1], [1, 2, 1, 2, 1]]
    for b in tests:
        print("brute:", remove_boxes_brute(b))
        print("dp3d :", remove_boxes(b))
        print("---")

"""
Syntax notes (Python):
- itertools.groupby(b) yields maximal runs of equal values; len(list(grp)) is the run length.
- @cache keys on the call's original arguments, so reassigning i and k inside is safe.
- Tuples are hashable, so a whole row can be a memo key (b[:i] + b[i + length:] builds the next row).
"""
