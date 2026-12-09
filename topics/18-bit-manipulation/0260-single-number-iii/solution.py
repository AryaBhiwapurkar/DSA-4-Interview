"""
0260. Single Number III  |  Medium  |  Bit Manipulation
Link: https://leetcode.com/problems/single-number-iii/

Problem: All values appear twice except two; return those two (printed sorted).

Examples:
  [1,2,1,3,2,5]              -> [3,5]
  [-1,0]                     -> [-1,0]
  [0,1]                      -> [0,1]   (LeetCode shows [1,0]; any order)
  [0,-2147483648,3,3]        -> [-2147483648,0]

Approaches:
  1. Hash map counts                         O(n) time, O(n) space
  2. XOR + split by lowest set bit  ⭐       O(n) time, O(1) space   <- go-to
"""

from collections import Counter
from functools import reduce
from operator import xor


# ---------- Approach 1: Hash Map Counts ----------
def single_number_map(nums: list[int]) -> list[int]:
    return sorted(v for v, c in Counter(nums).items() if c == 1)


# ---------- Approach 2: XOR + Split by Lowest Set Bit ⭐ ----------
def single_number(nums: list[int]) -> list[int]:
    x = reduce(xor, nums)  # pairs cancel: x = a ^ b
    d = x & -x  # lowest differing bit (Python ints: no overflow)
    a = b = 0
    for v in nums:
        if v & d:  # a and b fall in different groups
            a ^= v
        else:
            b ^= v
    return sorted([a, b])


# ---------- Driver ----------
if __name__ == "__main__":
    for t in ([1, 2, 1, 3, 2, 5], [-1, 0], [0, 1], [0, -(2**31), 3, 3]):
        print("map:", single_number_map(t))
        print("xor:", single_number(t))
        print("---")

"""
Syntax notes (Python):
- reduce(operator.xor, nums) XORs the whole list.
- x & -x isolates the lowest set bit, also for negative Python ints.
- Counter(nums).items() gives (value, count) pairs.
"""
