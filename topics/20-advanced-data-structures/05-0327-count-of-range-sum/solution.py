"""
0327. Count of Range Sum  |  Hard  |  Advanced Data Structures
Link: https://leetcode.com/problems/count-of-range-sum/

Problem: Count subarrays whose sum lies in [lower, upper].

Examples:
  nums=[-2,5,-1], lower=-2, upper=2                              -> 3
  nums=[0], lower=0, upper=0                                     -> 1
  nums=[1,1,1], lower=2, upper=2                                 -> 2
  nums=[-2147483647,0,-2147483647,2147483647], lower=-564, upper=3864   -> 3

Approaches:
  1. Brute force over pairs                O(n^2) time, O(n) space
  2. Merge sort counting  ⭐               O(n log n) time, O(n) space   <- go-to
  3. Fenwick over compressed prefixes      O(n log n) time, O(n) space
"""

from bisect import bisect_left, bisect_right
from itertools import accumulate


def prefix_sums(nums: list[int]) -> list[int]:
    return list(accumulate(nums, initial=0))  # P[0] = 0 so subarrays can start at index 0


# ---------- Approach 1: Brute Force over Pairs ----------
def count_range_sum_brute(nums: list[int], lower: int, upper: int) -> int:
    P = prefix_sums(nums)
    return sum(lower <= P[j] - P[i] <= upper for i in range(len(P)) for j in range(i + 1, len(P)))


# ---------- Approach 2: Merge Sort Counting ⭐ ----------
def count_range_sum(nums: list[int], lower: int, upper: int) -> int:
    P = prefix_sums(nums)

    def sort_count(lo: int, hi: int) -> int:  # range [lo, hi)
        if hi - lo <= 1:
            return 0
        mid = (lo + hi) // 2
        cnt = sort_count(lo, mid) + sort_count(mid, hi)
        a = b = mid  # both only move forward as P[i] grows
        for i in range(lo, mid):
            while a < hi and P[a] - P[i] < lower:
                a += 1
            while b < hi and P[b] - P[i] <= upper:
                b += 1
            cnt += b - a  # right-half block with difference in range
        P[lo:hi] = sorted(P[lo:hi])  # count first, then merge (sorted() merges runs in O(n))
        return cnt

    return sort_count(0, len(P))


# ---------- Approach 3: Fenwick over Compressed Prefixes ----------
def count_range_sum_bit(nums: list[int], lower: int, upper: int) -> int:
    P = prefix_sums(nums)
    vals = sorted(set(P))
    bit = [0] * (len(vals) + 1)

    def add(i: int) -> None:
        i += 1
        while i < len(bit):
            bit[i] += 1
            i += i & -i

    def total(i: int) -> int:  # count of inserted ranks < i
        s = 0
        while i > 0:
            s += bit[i]
            i -= i & -i
        return s

    cnt = 0
    for p in P:
        cnt += total(bisect_right(vals, p - lower)) - total(bisect_left(vals, p - upper))  # earlier in window
        add(bisect_left(vals, p))
    return cnt


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([-2, 5, -1], -2, 2), ([0], 0, 0), ([1, 1, 1], 2, 2),
             ([-2147483647, 0, -2147483647, 2147483647], -564, 3864)]
    for nums, lo, hi in tests:
        print("brute  :", count_range_sum_brute(nums, lo, hi))
        print("merge  :", count_range_sum(nums, lo, hi))
        print("fenwick:", count_range_sum_bit(nums, lo, hi))
        print("---")

"""
Syntax notes (Python):
- accumulate(nums, initial=0) gives prefix sums with the leading 0; Python ints never overflow.
- P[lo:hi] = sorted(P[lo:hi]) replaces a slice in place; Timsort merges the two sorted runs in linear time.
- lower <= x <= upper is a chained comparison, summed as booleans.
"""
