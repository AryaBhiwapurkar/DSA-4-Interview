"""
0646. Maximum Length of Pair Chain  |  Medium  |  Intervals
Link: https://leetcode.com/problems/maximum-length-of-pair-chain/

Problem: Longest chain of pairs where each next left > previous right
         (pairs may be reordered).

Examples:
  [[1,2],[2,3],[3,4]]                  -> 2
  [[1,2],[7,8],[4,5]]                  -> 3
  [[-10,-8],[8,9],[-5,0],[6,10],[-6,-4],[1,7],[9,10],[-4,7]]   -> 4
  [[1,5]]                              -> 1

Approaches:
  1. Sort by start + LIS-style DP    O(n^2) time, O(n) space
  2. Sort by end + greedy  ⭐        O(n log n) time, O(1) extra space   <- go-to
"""

from math import inf


# ---------- Approach 1: Sort by Start + LIS-style DP ----------
def find_longest_chain_dp(pairs: list[list[int]]) -> int:
    pairs = sorted(pairs)
    dp = [1] * len(pairs)  # dp[i] = longest chain ending with pair i
    for i in range(len(pairs)):
        for j in range(i):
            if pairs[j][1] < pairs[i][0]:
                dp[i] = max(dp[i], dp[j] + 1)
    return max(dp)


# ---------- Approach 2: Sort by End + Greedy ⭐ ----------
def find_longest_chain(pairs: list[list[int]]) -> int:
    cur, length = -inf, 0
    for left, right in sorted(pairs, key=lambda p: p[1]):
        if left > cur:  # strictly after the last chosen end
            cur = right  # earliest end leaves the most room
            length += 1
    return length


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 2], [2, 3], [3, 4]], [[1, 2], [7, 8], [4, 5]],
             [[-10, -8], [8, 9], [-5, 0], [6, 10], [-6, -4], [1, 7], [9, 10], [-4, 7]], [[1, 5]]]
    for t in tests:
        print("dp    :", find_longest_chain_dp(t))
        print("greedy:", find_longest_chain(t))
        print("---")

"""
Syntax notes (Python):
- sorted(pairs, key=lambda p: p[1]) sorts by end without mutating the input.
- pairs = sorted(pairs) rebinds the local name, leaving the caller's list alone.
- -inf (from math) compares below every int.
"""
