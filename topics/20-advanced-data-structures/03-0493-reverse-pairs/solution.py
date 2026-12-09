"""
0493. Reverse Pairs  |  Hard  |  Advanced Data Structures
Link: https://leetcode.com/problems/reverse-pairs/

Problem: Count pairs i < j with nums[i] > 2 * nums[j].

Examples:
  [1,3,2,3,1]            -> 2
  [2,4,3,5,1]            -> 3
  [5,4,3,2,1]            -> 4
  [-5,-5]                -> 1
  [INT_MAX x 6]          -> 0

Approaches:
  1. Brute force                         O(n^2) time, O(1) space
  2. Merge sort counting  ⭐             O(n log n) time, O(n) space   <- go-to
  3. Fenwick tree over compressed 2x     O(n log n) time, O(n) space
"""

from bisect import bisect_left
from heapq import merge


# ---------- Approach 1: Brute Force ----------
def reverse_pairs_brute(nums: list[int]) -> int:
    n = len(nums)
    return sum(nums[i] > 2 * nums[j] for i in range(n) for j in range(i + 1, n))


# ---------- Approach 2: Merge Sort Counting ⭐ ----------
def reverse_pairs(nums: list[int]) -> int:
    def sort_count(a: list[int]) -> tuple[list[int], int]:
        if len(a) <= 1:
            return a, 0
        left, x = sort_count(a[:len(a) // 2])
        right, y = sort_count(a[len(a) // 2:])
        cnt, j = x + y, 0
        for v in left:  # both halves sorted: j only moves forward
            while j < len(right) and v > 2 * right[j]:
                j += 1
            cnt += j
        return list(merge(left, right)), cnt  # count first, then merge

    return sort_count(nums)[1]


# ---------- Approach 3: Fenwick Tree over Compressed 2x ----------
def reverse_pairs_bit(nums: list[int]) -> int:
    dbl = sorted(set(2 * x for x in nums))
    k, cnt = len(dbl), 0
    t = [0] * (k + 1)
    for x in reversed(nums):
        j = bisect_left(dbl, x)  # number of distinct 2y values < x
        while j > 0:
            cnt += t[j]
            j -= j & -j
        j = bisect_left(dbl, 2 * x) + 1
        while j <= k:
            t[j] += 1
            j += j & -j
    return cnt


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[1, 3, 2, 3, 1], [2, 4, 3, 5, 1], [5, 4, 3, 2, 1], [-5, -5], [2**31 - 1] * 6]
    for t in tests:
        print("brute    :", reverse_pairs_brute(t))
        print("mergesort:", reverse_pairs(t))
        print("fenwick  :", reverse_pairs_bit(t))
        print("---")

"""
Syntax notes (Python):
- heapq.merge(left, right) lazily merges sorted iterables; wrap in list().
- Python ints don't overflow, so 2 * x is safe (C++ needs 2LL).
- bisect_left(sorted_list, x) = number of elements strictly less than x.
"""
