"""
0632. Smallest Range Covering Elements from K Lists  |  Hard  |  Heap / Priority Queue
Link: https://leetcode.com/problems/smallest-range-covering-elements-from-k-lists/

Problem: Smallest [a, b] containing at least one number from each of k
         sorted lists (smaller width wins; equal width -> smaller a).

Examples:
  [[4,10,15,24,26],[0,9,12,20],[5,18,22,30]]   -> [20,24]
  [[1,2,3],[1,2,3],[1,2,3]]                    -> [1,1]
  [[1,5],[3]]                                  -> [1,3]
  [[10]]                                       -> [10,10]
  [[1,9],[4,12]]                               -> [1,4]

Approaches:
  1. Merge + sliding window          O(N log N) time, O(N) space
  2. Min-heap + running max  ⭐      O(N log k) time, O(k) space   <- go-to
"""

import heapq
from math import inf


# ---------- Approach 1: Merge + Sliding Window ----------
def smallest_range_window(nums: list[list[int]]) -> list[int]:
    k = len(nums)
    allv = sorted((v, i) for i, row in enumerate(nums) for v in row)
    cnt, covered, l = [0] * k, 0, 0
    a, b = 0, inf
    for r, (vr, ir) in enumerate(allv):
        if cnt[ir] == 0:
            covered += 1
        cnt[ir] += 1
        while covered == k:  # shrink while every list is still present
            vl, il = allv[l]
            if vr - vl < b - a:
                a, b = vl, vr
            cnt[il] -= 1
            if cnt[il] == 0:
                covered -= 1
            l += 1
    return [a, int(b)]


# ---------- Approach 2: Min-heap + Running Max ⭐ ----------
def smallest_range(nums: list[list[int]]) -> list[int]:
    pq = [(row[0], i, 0) for i, row in enumerate(nums)]  # (value, list, idx)
    heapq.heapify(pq)
    hi = max(row[0] for row in nums)
    a, b = 0, inf
    while True:
        lo, i, j = heapq.heappop(pq)
        if hi - lo < b - a:  # strict: keeps the smaller start on ties
            a, b = lo, hi
        if j + 1 == len(nums[i]):  # list i exhausted: can't cover anymore
            break
        heapq.heappush(pq, (nums[i][j + 1], i, j + 1))
        hi = max(hi, nums[i][j + 1])  # max only grows
    return [a, int(b)]


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[4, 10, 15, 24, 26], [0, 9, 12, 20], [5, 18, 22, 30]], [[1, 2, 3], [1, 2, 3], [1, 2, 3]],
             [[1, 5], [3]], [[10]], [[1, 9], [4, 12]]]
    for t in tests:
        print("window:", smallest_range_window(t))
        print("heap  :", smallest_range(t))
        print("---")

"""
Syntax notes (Python):
- heapq.heapify(list) turns a list into a heap in O(k).
- (value, list, idx) tuples sort by value first; the extra fields only break ties.
- math.inf as an initial width makes the first real range always smaller.
"""
