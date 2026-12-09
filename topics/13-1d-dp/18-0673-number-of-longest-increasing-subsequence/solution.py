"""
0673. Number of Longest Increasing Subsequence  |  Medium  |  1-D DP
Link: https://leetcode.com/problems/number-of-longest-increasing-subsequence/

Problem: How many strictly increasing subsequences have the maximum length?

Examples:
  [1,3,5,4,7]          -> 2
  [2,2,2,2,2]          -> 5
  [1,2,4,3,5,4,7,2]    -> 3
  [5]                  -> 1
  [3,2,1]              -> 3

Approaches:
  1. Enumerate subsequences          O(2^n * n) time, O(n) space
  2. O(n^2) DP with len + cnt  ⭐    O(n^2) time, O(n) space   <- go-to
"""

from itertools import combinations


# ---------- Approach 1: Enumerate Subsequences ----------
def find_number_of_lis_brute(a: list[int]) -> int:
    for k in range(len(a), 0, -1):  # longest length first
        ways = sum(all(x < y for x, y in zip(c, c[1:])) for c in combinations(a, k))
        if ways:
            return ways
    return 0


# ---------- Approach 2: O(n^2) DP with len + cnt ⭐ ----------
def find_number_of_lis(nums: list[int]) -> int:
    n = len(nums)
    length, cnt = [1] * n, [1] * n
    for i in range(n):
        for j in range(i):
            if nums[j] < nums[i]:
                if length[j] + 1 > length[i]:  # longer: replace
                    length[i], cnt[i] = length[j] + 1, cnt[j]
                elif length[j] + 1 == length[i]:  # tie: add
                    cnt[i] += cnt[j]
    best = max(length)
    return sum(c for l, c in zip(length, cnt) if l == best)  # longest may end anywhere


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[1, 3, 5, 4, 7], [2, 2, 2, 2, 2], [1, 2, 4, 3, 5, 4, 7, 2], [5], [3, 2, 1]]
    for t in tests:
        print("brute:", find_number_of_lis_brute(t))
        print("dp   :", find_number_of_lis(t))
        print("---")

"""
Syntax notes (Python):
- itertools.combinations(a, k) yields index-ordered k-subsequences (positions stay distinct).
- sum(bool_generator) counts the True values.
- length[i], cnt[i] = ..., ... updates two parallel arrays at once.
"""
