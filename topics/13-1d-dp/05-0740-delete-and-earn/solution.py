"""
0740. Delete and Earn  |  Medium  |  1-D DP
Link: https://leetcode.com/problems/delete-and-earn/

Problem: Taking value v earns v but deletes every v-1 and v+1. Max total.

Examples:
  [3,4,2]          -> 6
  [2,2,3,3,3,4]    -> 9
  [5]              -> 5
  [1,3,5]          -> 9   (no conflicts)
  [1,1,1,2,4,5,5,5,6] -> 18  (three 1s + three 5s)

Approaches:
  1. Sorted distinct values + gap check   O(n log n) time, O(n) space
  2. Value buckets + House Robber  ⭐      O(n + maxV) time, O(maxV) space   <- go-to
"""

from collections import Counter


# ---------- Approach 1: Sorted Distinct Values + Gap Check ----------
def delete_and_earn_sorted(nums: list[int]) -> int:
    cnt = Counter(nums)
    prev2 = prev1 = 0
    last = None
    for v in sorted(cnt):
        pts = v * cnt[v]
        if last is not None and v == last + 1:  # conflicts with previous value
            cur = max(prev1, prev2 + pts)
        else:  # gap: no conflict, just add
            cur = prev1 + pts
        prev2, prev1, last = prev1, cur, v
    return prev1


# ---------- Approach 2: Value Buckets + House Robber ⭐ ----------
def delete_and_earn(nums: list[int]) -> int:
    points = [0] * (max(nums) + 1)
    for x in nums:
        points[x] += x  # taking v means taking every copy
    prev2 = prev1 = 0  # dp[v-2], dp[v-1]
    for p in points:
        prev2, prev1 = prev1, max(prev1, prev2 + p)  # House Robber over the value axis
    return prev1


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[3, 4, 2], [2, 2, 3, 3, 3, 4], [5], [1, 3, 5], [1, 1, 1, 2, 4, 5, 5, 5, 6]]
    for t in tests:
        print("sorted :", delete_and_earn_sorted(t))
        print("buckets:", delete_and_earn(t))
        print("---")

"""
Syntax notes (Python):
- Counter(nums) + sorted(cnt) gives distinct values in order with their counts.
- prev2, prev1 = prev1, max(...) rolls the DP in one simultaneous assignment.
- [0] * (max(nums) + 1) sizes the bucket array by value, not by length.
"""
