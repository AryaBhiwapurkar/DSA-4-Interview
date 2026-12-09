"""
0477. Total Hamming Distance  |  Medium  |  Bit Manipulation
Link: https://leetcode.com/problems/total-hamming-distance/

Problem: Sum of Hamming distances over all unordered pairs.

Examples:
  [4,14,2]   -> 6
  [4,14,4]   -> 4
  [0]        -> 0
  [1,2,3]    -> 4

Approaches:
  1. All pairs + popcount             O(32 n^2) time, O(1) space
  2. Per-bit ones x zeros  ⭐         O(32 n) time, O(1) space   <- go-to
"""

from itertools import combinations


# ---------- Approach 1: All Pairs + Popcount ----------
def total_hamming_distance_pairs(nums: list[int]) -> int:
    return sum((a ^ b).bit_count() for a, b in combinations(nums, 2))


# ---------- Approach 2: Per-bit Ones x Zeros ⭐ ----------
def total_hamming_distance(nums: list[int]) -> int:
    n, total = len(nums), 0
    for b in range(32):
        ones = sum((x >> b) & 1 for x in nums)
        total += ones * (n - ones)  # pairs that differ at bit b
    return total


# ---------- Driver ----------
if __name__ == "__main__":
    for t in ([4, 14, 2], [4, 14, 4], [0], [1, 2, 3]):
        print("pairs :", total_hamming_distance_pairs(t))
        print("perBit:", total_hamming_distance(t))
        print("---")

"""
Syntax notes (Python):
- combinations(nums, 2) yields each unordered pair once.
- (a ^ b).bit_count() needs Python 3.10+.
- sum((x >> b) & 1 for x in nums) counts numbers with bit b set.
"""
