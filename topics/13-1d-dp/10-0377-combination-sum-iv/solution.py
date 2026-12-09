"""
0377. Combination Sum IV  |  Medium  |  1-D DP
Link: https://leetcode.com/problems/combination-sum-iv/

Problem: Count ORDERED sequences of nums (reusable) that sum to target.

Examples:
  [1,2,3], 4        -> 7
  [9], 3            -> 0
  [1], 5            -> 1
  [2,3,5], 8        -> 6   (2222, 233, 323, 332, 35, 53)
  [3,33,333], 10000 -> 0   (not a multiple of 3; intermediates overflow 32 bits)

Approaches:
  1. Top-down memo        O(target * n) time, O(target) space
  2. Bottom-up DP  ⭐     O(target * n) time, O(target) space   <- go-to
"""

from functools import cache


# ---------- Approach 1: Top-down Memo ----------
def combination_sum4_memo(nums: list[int], target: int) -> int:
    @cache
    def ways(t: int) -> int:
        if t == 0:
            return 1
        return sum(ways(t - x) for x in nums if x <= t)  # last number is x

    for t in range(target + 1):  # warm the cache bottom-up to keep recursion shallow
        ways(t)
    return ways(target)


# ---------- Approach 2: Bottom-up DP ⭐ ----------
def combination_sum4(nums: list[int], target: int) -> int:
    dp = [1] + [0] * target
    for t in range(1, target + 1):  # target OUTSIDE -> order matters
        dp[t] = sum(dp[t - x] for x in nums if x <= t)
    return dp[target]


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([1, 2, 3], 4), ([9], 3), ([1], 5), ([2, 3, 5], 8), ([3, 33, 333], 10000)]
    for nums, target in tests:
        print("memo  :", combination_sum4_memo(nums, target))
        print("bottom:", combination_sum4(nums, target))
        print("---")

"""
Syntax notes (Python):
- @functools.cache memoises a pure function of hashable args.
- Calling a cached function for increasing t first avoids deep recursion.
- Python ints never overflow, so no wrap-around trick is needed.
"""
