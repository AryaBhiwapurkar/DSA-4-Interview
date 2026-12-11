"""
0454. 4Sum II  |  Medium  |  Arrays & Hashing
Link: https://leetcode.com/problems/4sum-ii/

Problem: Count index tuples (i, j, k, l) with
         nums1[i] + nums2[j] + nums3[k] + nums4[l] == 0.

Examples:
  [1,2], [-2,-1], [-1,2], [0,2]       -> 2
  [0], [0], [0], [0]                  -> 1
  [-1,-1], [-1,1], [-1,1], [1,-1]     -> 6
  [0,0], [0,0], [0,0], [0,0]          -> 16
  [1], [1], [1], [1]                  -> 0

Approaches:
  1. Brute force              O(n^4) time, O(1) space
  2. Pair-sum hashmap  ⭐     O(n^2) time, O(n^2) space   <- go-to
"""

from collections import Counter


# ---------- Approach 1: Brute Force ----------
def four_sum_count_brute(a: list[int], b: list[int], c: list[int], d: list[int]) -> int:
    return sum(1 for w in a for x in b for y in c for z in d if w + x + y + z == 0)


# ---------- Approach 2: Pair-sum Hashmap ⭐ ----------
def four_sum_count(nums1: list[int], nums2: list[int], nums3: list[int], nums4: list[int]) -> int:
    cnt = Counter(a + b for a in nums1 for b in nums2)
    return sum(cnt[-(c + d)] for c in nums3 for d in nums4)  # Counter returns 0 for misses


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([1, 2], [-2, -1], [-1, 2], [0, 2]), ([0], [0], [0], [0]),
             ([-1, -1], [-1, 1], [-1, 1], [1, -1]), ([0, 0], [0, 0], [0, 0], [0, 0]), ([1], [1], [1], [1])]
    for t in tests:
        print("brute  :", four_sum_count_brute(*t))
        print("hashmap:", four_sum_count(*t))
        print("---")

"""
Syntax notes (Python):
- Counter(generator) counts every pair sum in one line.
- Counter[missing] returns 0 without inserting the key.
- f(*t) unpacks a tuple into positional arguments.
"""
