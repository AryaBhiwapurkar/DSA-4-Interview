"""
0259. 3Sum Smaller  |  Medium  |  Two Pointers  (Premium)
Link: https://leetcode.com/problems/3sum-smaller/

Problem: Count index triplets i < j < k with nums[i] + nums[j] + nums[k] < target.

Examples:
  [-2,0,1,3], target 2   -> 2
  [],         target 0   -> 0
  [0],        target 0   -> 0
  [3,1,0,-2], target 4   -> 3
  [1,1,1,1],  target 4   -> 4

Approaches:
  1. Brute force                  O(n^3) time, O(1) space
  2. Sort + two pointers  ⭐      O(n^2) time, O(1) extra space   <- go-to
"""

from itertools import combinations


# ---------- Approach 1: Brute Force ----------
def three_sum_smaller_brute(nums: list[int], target: int) -> int:
    return sum(1 for a, b, c in combinations(nums, 3) if a + b + c < target)


# ---------- Approach 2: Sort + Two Pointers ⭐ ----------
def three_sum_smaller(nums: list[int], target: int) -> int:
    nums = sorted(nums)  # the count doesn't depend on order
    n, cnt = len(nums), 0
    for i in range(n - 2):
        l, r = i + 1, n - 1
        while l < r:
            if nums[i] + nums[l] + nums[r] < target:
                cnt += r - l  # every r' in (l, r] works with this l
                l += 1
            else:
                r -= 1
    return cnt


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([-2, 0, 1, 3], 2), ([], 0), ([0], 0), ([3, 1, 0, -2], 4), ([1, 1, 1, 1], 4)]
    for a, t in tests:
        print("brute :", three_sum_smaller_brute(a, t))
        print("twoPtr:", three_sum_smaller(a, t))
        print("---")

"""
Syntax notes (Python):
- itertools.combinations(nums, 3) yields every index triplet i < j < k once.
- nums = sorted(nums) sorts a copy and leaves the caller's list alone.
- range(n - 2) is empty when n < 3, so no special case is needed.
"""
