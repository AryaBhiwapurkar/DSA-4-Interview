"""
0354. Russian Doll Envelopes  |  Hard  |  1-D DP
Link: https://leetcode.com/problems/russian-doll-envelopes/

Problem: Max number of envelopes nested (both dimensions strictly smaller).

Examples:
  [[5,4],[6,4],[6,7],[2,3]]                     -> 3
  [[1,1],[1,1],[1,1]]                           -> 1
  [[4,5],[4,6],[6,7],[2,3],[1,1]]               -> 4
  [[1,3],[3,5],[6,7],[6,8],[8,4],[9,5]]         -> 3
  [[7,7]]                                       -> 1

Approaches:
  1. Sort + O(n^2) DP                              O(n^2) time, O(n) space
  2. Sort (w asc, h desc) + LIS binary search  ⭐  O(n log n) time, O(n) space   <- go-to
"""

from bisect import bisect_left


# ---------- Approach 1: Sort + O(n^2) DP ----------
def max_envelopes_quadratic(env: list[list[int]]) -> int:
    env = sorted(env)
    dp = [1] * len(env)
    for i, (w, h) in enumerate(env):
        for j in range(i):
            if env[j][0] < w and env[j][1] < h:
                dp[i] = max(dp[i], dp[j] + 1)
    return max(dp)


# ---------- Approach 2: Sort (w asc, h desc) + LIS with Binary Search ⭐ ----------
def max_envelopes(envelopes: list[list[int]]) -> int:
    envelopes = sorted(envelopes, key=lambda e: (e[0], -e[1]))  # equal widths: taller first
    tails: list[int] = []  # tails[k] = smallest end height of a chain of length k+1
    for _, h in envelopes:
        k = bisect_left(tails, h)  # bisect_left -> strictly increasing
        if k == len(tails):
            tails.append(h)
        else:
            tails[k] = h
    return len(tails)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[5, 4], [6, 4], [6, 7], [2, 3]], [[1, 1], [1, 1], [1, 1]], [[4, 5], [4, 6], [6, 7], [2, 3], [1, 1]],
             [[1, 3], [3, 5], [6, 7], [6, 8], [8, 4], [9, 5]], [[7, 7]]]
    for t in tests:
        print("quadratic:", max_envelopes_quadratic(t))
        print("lis      :", max_envelopes(t))
        print("---")

"""
Syntax notes (Python):
- key=lambda e: (e[0], -e[1]) sorts asc by width, desc by height (negate for descending).
- bisect_left = C++ lower_bound; bisect_right = upper_bound.
- sorted(...) returns a new list, so the caller's input is not mutated.
"""
