"""
0930. Binary Subarrays With Sum  |  Medium  |  Sliding Window
Link: https://leetcode.com/problems/binary-subarrays-with-sum/

Problem: Count subarrays of a binary array whose sum equals goal.

Examples:
  [1,0,1,0,1], goal=2    -> 4
  [0,0,0,0,0], goal=0    -> 15
  [0,1,1,0], goal=1      -> 4
  [1,1,1], goal=4        -> 0

Approaches:
  1. Brute force                           O(n^2) time, O(1) space
  2. Prefix sum + count map                O(n) time, O(n) space
  3. atMost(goal) - atMost(goal-1)  ⭐     O(n) time, O(1) space   <- go-to
"""

from collections import Counter


# ---------- Approach 1: Brute Force ----------
def num_subarrays_with_sum_brute(nums: list[int], goal: int) -> int:
    cnt = 0
    for i in range(len(nums)):
        s = 0
        for j in range(i, len(nums)):
            s += nums[j]
            if s == goal:
                cnt += 1
            elif s > goal:  # sums only grow
                break
    return cnt


# ---------- Approach 2: Prefix Sum + Count Map ----------
def num_subarrays_with_sum_prefix(nums: list[int], goal: int) -> int:
    freq = Counter({0: 1})  # empty prefix
    cnt = s = 0
    for x in nums:
        s += x
        cnt += freq[s - goal]
        freq[s] += 1
    return cnt


# ---------- Approach 3: atMost(goal) - atMost(goal-1) ⭐ ----------
def num_subarrays_with_sum(nums: list[int], goal: int) -> int:
    def at_most(g: int) -> int:
        if g < 0:  # no subarray has a negative sum
            return 0
        cnt = l = s = 0
        for r, x in enumerate(nums):
            s += x
            while s > g:
                s -= nums[l]
                l += 1
            cnt += r - l + 1
        return cnt

    return at_most(goal) - at_most(goal - 1)


# ---------- Driver ----------
if __name__ == "__main__":
    for v, g in [([1, 0, 1, 0, 1], 2), ([0, 0, 0, 0, 0], 0), ([0, 1, 1, 0], 1), ([1, 1, 1], 4)]:
        print("brute :", num_subarrays_with_sum_brute(v, g))
        print("prefix:", num_subarrays_with_sum_prefix(v, g))
        print("atMost:", num_subarrays_with_sum(v, g))
        print("---")

"""
Syntax notes (Python):
- Counter lookups of missing keys return 0, so freq[s - goal] needs no guard.
- `cnt = l = s = 0` chains one value into three names.
- enumerate(nums) yields (index, value) pairs for the right edge.
"""
