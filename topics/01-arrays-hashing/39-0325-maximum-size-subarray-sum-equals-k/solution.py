"""
0325. Maximum Size Subarray Sum Equals k  |  Medium  |  Arrays & Hashing  (Premium)
Link: https://leetcode.com/problems/maximum-size-subarray-sum-equals-k/

Problem: Length of the longest subarray with sum exactly k (0 if none).

Examples:
  [1,-1,5,-2,3],  k = 3   -> 4
  [-2,-1,2,1],    k = 1   -> 2
  [1,2,3],        k = 10  -> 0
  [1,1,0],        k = 1   -> 2
  [3,-3,3],       k = 3   -> 3

Approaches:
  1. All subarrays, running sum           O(n^2) time, O(1) space
  2. Prefix sum + first-index map  ⭐     O(n) time, O(n) space   <- go-to
"""


# ---------- Approach 1: All Subarrays with Running Sum ----------
def max_sub_array_len_brute(nums: list[int], k: int) -> int:
    best = 0
    for i in range(len(nums)):
        total = 0
        for j in range(i, len(nums)):
            total += nums[j]
            if total == k:
                best = max(best, j - i + 1)
    return best


# ---------- Approach 2: Prefix Sum + First-index Map ⭐ ----------
def max_sub_array_len(nums: list[int], k: int) -> int:
    first = {0: -1}  # prefix value -> earliest index
    p = best = 0
    for j, x in enumerate(nums):
        p += x
        if p - k in first:
            best = max(best, j - first[p - k])
        first.setdefault(p, j)  # never overwrite: the first index wins
    return best


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([1, -1, 5, -2, 3], 3), ([-2, -1, 2, 1], 1), ([1, 2, 3], 10), ([1, 1, 0], 1), ([3, -3, 3], 3)]
    for nums, k in tests:
        print("brute :", max_sub_array_len_brute(nums, k))
        print("prefix:", max_sub_array_len(nums, k))
        print("---")

"""
Syntax notes (Python):
- d.setdefault(key, val) inserts only when key is missing, keeping the earliest index.
- p = best = 0 initialises two names in one statement.
- `p - k in first` is an O(1) membership test on dict keys.
"""
