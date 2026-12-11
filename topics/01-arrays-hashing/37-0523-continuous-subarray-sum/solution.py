"""
0523. Continuous Subarray Sum  |  Medium  |  Arrays & Hashing
Link: https://leetcode.com/problems/continuous-subarray-sum/

Problem: Is there a subarray of length >= 2 whose sum is a multiple of k?

Examples:
  [23,2,4,6,7],  k = 6   -> true
  [23,2,6,4,7],  k = 6   -> true
  [23,2,6,4,7],  k = 13  -> false
  [5,0,0,0],     k = 3   -> true
  [1,2,12],      k = 6   -> false
  [0],           k = 1   -> false

Approaches:
  1. All subarrays, running sum          O(n^2) time, O(1) space
  2. Prefix mod + first-index map  ⭐    O(n) time, O(min(n,k)) space   <- go-to
"""


# ---------- Approach 1: All Subarrays with Running Sum ----------
def check_subarray_sum_brute(nums: list[int], k: int) -> bool:
    n = len(nums)
    for i in range(n):
        total = nums[i]
        for j in range(i + 1, n):
            total += nums[j]
            if total % k == 0:  # length j - i + 1 >= 2
                return True
    return False


# ---------- Approach 2: Prefix Mod + First-index Map ⭐ ----------
def check_subarray_sum(nums: list[int], k: int) -> bool:
    first = {0: -1}  # remainder -> earliest prefix index
    r = 0
    for i, x in enumerate(nums):
        r = (r + x) % k
        if r not in first:
            first[r] = i  # keep only the first index
        elif i - first[r] >= 2:
            return True
    return False


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([23, 2, 4, 6, 7], 6), ([23, 2, 6, 4, 7], 6), ([23, 2, 6, 4, 7], 13),
             ([5, 0, 0, 0], 3), ([1, 2, 12], 6), ([0], 1)]
    for nums, k in tests:
        print("brute :", str(check_subarray_sum_brute(nums, k)).lower())
        print("prefix:", str(check_subarray_sum(nums, k)).lower())
        print("---")

"""
Syntax notes (Python):
- first = {0: -1} seeds the "empty prefix" before index 0.
- if r not in first / elif ...: inserts only on first sight, otherwise checks the distance.
- Python ints never overflow, so no widening is needed.
"""
