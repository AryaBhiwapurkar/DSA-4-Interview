"""
1000. Minimum Cost to Merge Stones  |  Hard  |  2-D Dynamic Programming
Link: https://leetcode.com/problems/minimum-cost-to-merge-stones/

Problem: Merge exactly k consecutive piles at a time (cost = their sum) until
         one pile remains. Min total cost, or -1 if impossible.

Examples:
  [3,2,4,1], k=2     -> 20
  [3,2,4,1], k=3     -> -1
  [3,5,1,2,6], k=3   -> 25
  [6,4,4,6], k=2     -> 40
  [7], k=3           -> 0

Approaches:
  1. 3-D memo on (i, j, piles)      O(n^3 * k) time, O(n^2 * k) space
  2. 2-D interval DP  ⭐            O(n^3 / k) time, O(n^2) space   <- go-to
"""

from functools import cache
from itertools import accumulate
from math import inf


# ---------- Approach 1: 3-D Memo on (i, j, piles) ----------
def merge_stones_memo(stones: list[int], k: int) -> int:
    n = len(stones)
    pre = list(accumulate(stones, initial=0))

    @cache
    def f(i: int, j: int, p: int) -> float:
        length = j - i + 1
        if p > length or (length - p) % (k - 1):  # can't reach exactly p piles
            return inf
        if i == j:
            return 0
        if p == 1:
            return f(i, j, k) + pre[j + 1] - pre[i]  # final merge of k piles
        return min(f(i, mid, 1) + f(mid + 1, j, p - 1) for mid in range(i, j))  # left part = 1 pile

    r = f(0, n - 1, 1)
    return -1 if r == inf else int(r)


# ---------- Approach 2: 2-D Interval DP ⭐ ----------
def merge_stones(stones: list[int], k: int) -> int:
    n = len(stones)
    if (n - 1) % (k - 1):  # piles drop by k-1 per merge
        return -1
    pre = list(accumulate(stones, initial=0))
    dp = [[0] * n for _ in range(n)]  # shorter than k: no merge possible
    for length in range(k, n + 1):
        for i in range(n - length + 1):
            j = i + length - 1
            dp[i][j] = min(dp[i][mid] + dp[mid + 1][j] for mid in range(i, j, k - 1))  # left = one pile
            if (j - i) % (k - 1) == 0:  # range ends as one pile
                dp[i][j] += pre[j + 1] - pre[i]
    return dp[0][n - 1]


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([3, 2, 4, 1], 2), ([3, 2, 4, 1], 3), ([3, 5, 1, 2, 6], 3), ([6, 4, 4, 6], 2), ([7], 3)]
    for s, k in tests:
        print("memo3d:", merge_stones_memo(s, k))
        print("dp2d  :", merge_stones(s, k))
        print("---")

"""
Syntax notes (Python):
- accumulate(stones, initial=0) builds prefix sums with a leading 0.
- range(i, j, k - 1) steps the split point so the left part is one pile.
- math.inf propagates through + and min, so impossible states need no special casing.
"""
