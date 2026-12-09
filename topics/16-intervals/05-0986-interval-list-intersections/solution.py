"""
0986. Interval List Intersections  |  Medium  |  Intervals
Link: https://leetcode.com/problems/interval-list-intersections/

Problem: Intersection of two sorted, disjoint lists of closed intervals.

Examples:
  [[0,2],[5,10],[13,23],[24,25]], [[1,5],[8,12],[15,24],[25,26]]
                                  -> [[1,2],[5,5],[8,10],[15,23],[24,24],[25,25]]
  [[1,3],[5,9]], []               -> []
  [[1,7]], [[3,10]]               -> [[3,7]]
  [[1,10]], [[2,3],[5,6],[9,12]]  -> [[2,3],[5,6],[9,10]]

Approaches:
  1. Compare every pair     O(m * n) time, O(1) extra space
  2. Two pointers  ⭐       O(m + n) time, O(1) extra space   <- go-to
"""


# ---------- Approach 1: Compare Every Pair ----------
def interval_intersection_brute(a_list: list[list[int]], b_list: list[list[int]]) -> list[list[int]]:
    res = []
    for a0, a1 in a_list:
        for b0, b1 in b_list:
            lo, hi = max(a0, b0), min(a1, b1)
            if lo <= hi:
                res.append([lo, hi])
    return res


# ---------- Approach 2: Two Pointers ⭐ ----------
def interval_intersection(first_list: list[list[int]], second_list: list[list[int]]) -> list[list[int]]:
    res = []
    i = j = 0
    while i < len(first_list) and j < len(second_list):
        lo = max(first_list[i][0], second_list[j][0])
        hi = min(first_list[i][1], second_list[j][1])
        if lo <= hi:  # closed: a single point counts
            res.append([lo, hi])
        if first_list[i][1] < second_list[j][1]:  # the one ending first is done
            i += 1
        else:
            j += 1
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([[0, 2], [5, 10], [13, 23], [24, 25]], [[1, 5], [8, 12], [15, 24], [25, 26]]), ([[1, 3], [5, 9]], []),
             ([[1, 7]], [[3, 10]]), ([[1, 10]], [[2, 3], [5, 6], [9, 12]])]
    for a, b in tests:
        print("brute   :", interval_intersection_brute(a, b))
        print("pointers:", interval_intersection(a, b))
        print("---")

"""
Syntax notes (Python):
- for a0, a1 in a_list unpacks each [start, end] pair.
- lo, hi = max(...), min(...) computes the overlap in one line.
- i = j = 0 is safe for ints (immutable); never do x = y = [] for lists.
"""
