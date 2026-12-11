"""
0164. Maximum Gap  |  Medium  |  Arrays & Hashing
Link: https://leetcode.com/problems/maximum-gap/

Problem: Largest difference between neighbours in sorted order (0 if n < 2),
         in linear time and space.

Examples:
  [3,6,9,1]        -> 3
  [10]             -> 0
  [1,1,1,1]        -> 0
  [1,10000000]     -> 9999999
  [1,3,100]        -> 97
  [100,3,2,1]      -> 97

Approaches:
  1. Sort and scan                 O(n log n) time, O(n) space
  2. Pigeonhole buckets  ⭐        O(n) time, O(n) space   <- go-to
"""


# ---------- Approach 1: Sort and Scan ----------
def maximum_gap_sort(nums: list[int]) -> int:
    a = sorted(nums)
    return max((b - x for x, b in zip(a, a[1:])), default=0)


# ---------- Approach 2: Pigeonhole Buckets ⭐ ----------
def maximum_gap(nums: list[int]) -> int:
    n = len(nums)
    if n < 2:
        return 0
    lo, hi = min(nums), max(nums)
    if lo == hi:
        return 0
    width = max(1, (hi - lo) // (n - 1))  # never 0
    count = (hi - lo) // width + 1
    bmin = [None] * count
    bmax = [None] * count
    for x in nums:
        b = (x - lo) // width
        bmin[b] = x if bmin[b] is None else min(bmin[b], x)
        bmax[b] = x if bmax[b] is None else max(bmax[b], x)
    best, prev = 0, bmax[0]  # bucket 0 always holds lo
    for b in range(1, count):
        if bmin[b] is None:
            continue  # empty buckets are skipped
        best = max(best, bmin[b] - prev)  # the gap is always between buckets
        prev = bmax[b]
    return best


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[3, 6, 9, 1], [10], [1, 1, 1, 1], [1, 10000000], [1, 3, 100], [100, 3, 2, 1]]
    for nums in tests:
        print("sort   :", maximum_gap_sort(nums))
        print("buckets:", maximum_gap(nums))
        print("---")

"""
Syntax notes (Python):
- max(generator, default=0) handles the n < 2 case without a special branch.
- [None] * count marks empty buckets; test with `is None`.
- zip(a, a[1:]) walks adjacent pairs of a list.
"""
