"""
0370. Range Addition  |  Medium  |  Intervals  (Premium)
Link: https://leetcode.com/problems/range-addition/

Problem: Start with `length` zeros; each update [start, end, inc] adds inc to
         indices start..end (inclusive). Return the final array.

Examples:
  5,  [[1,3,2],[2,4,3],[0,2,-2]]     -> [-2,0,3,5,3]
  10, [[2,4,6],[5,6,8],[1,9,-4]]     -> [0,-4,2,2,2,4,4,-4,-4,-4]
  3,  []                             -> [0,0,0]
  1,  [[0,0,7],[0,0,-2]]             -> [5]

Approaches:
  1. Apply each update directly   O(n * k) time, O(1) extra
  2. Difference array  ⭐          O(n + k) time, O(n) space   <- go-to
"""

from itertools import accumulate


# ---------- Approach 1: Apply Each Update Directly ----------
def get_modified_array_brute(length: int, updates: list[list[int]]) -> list[int]:
    a = [0] * length
    for s, e, inc in updates:
        for i in range(s, e + 1):
            a[i] += inc
    return a


# ---------- Approach 2: Difference Array ⭐ ----------
def get_modified_array(length: int, updates: list[list[int]]) -> list[int]:
    diff = [0] * (length + 1)  # one spare slot for end + 1
    for s, e, inc in updates:
        diff[s] += inc
        diff[e + 1] -= inc  # stop adding after the inclusive end
    return list(accumulate(diff[:length]))


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(5, [[1, 3, 2], [2, 4, 3], [0, 2, -2]]), (10, [[2, 4, 6], [5, 6, 8], [1, 9, -4]]), (3, []),
             (1, [[0, 0, 7], [0, 0, -2]])]
    for n, ups in tests:
        print("brute:", get_modified_array_brute(n, ups))
        print("diff :", get_modified_array(n, ups))
        print("---")

"""
Syntax notes (Python):
- itertools.accumulate(xs) yields running sums; wrap in list() to materialise.
- for s, e, inc in updates unpacks each triple directly.
- diff[:length] drops the padding slot before the prefix pass.
"""
