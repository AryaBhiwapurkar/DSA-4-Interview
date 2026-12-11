"""
2305. Fair Distribution of Cookies  |  Medium  |  Backtracking
Link: https://leetcode.com/problems/fair-distribution-of-cookies/

Problem: Give every bag (whole) to one of k children; minimise the largest
         total any child receives.

Examples:
  [8,15,10,20,8], k=2            -> 31
  [6,1,3,2,2,4,1,2], k=3         -> 7
  [5,5,5], k=3                   -> 5
  [1,2,3,4,5,6,7,8], k=2         -> 18
  [10,1,1,1], k=2                -> 10

Approaches:
  1. Bitmask DP over subsets          O(k * 3^n) time, O(2^n) space
  2. Backtracking with pruning  ⭐    O(k^n) worst, O(k + n) space   <- go-to
"""

from math import inf


# ---------- Approach 1: Bitmask DP over Subsets ----------
def distribute_cookies_dp(c: list[int], k: int) -> int:
    n = len(c)
    full = (1 << n) - 1
    total = [0] * (1 << n)
    for mask in range(1, full + 1):
        low = (mask & -mask).bit_length() - 1  # index of the lowest set bit
        total[mask] = total[mask & (mask - 1)] + c[low]
    dp = total[:]  # one child takes everything in mask
    for _ in range(2, k + 1):
        nd = [inf] * (1 << n)
        for mask in range(full + 1):
            s = mask
            while True:  # every submask s goes to the new child
                nd[mask] = min(nd[mask], max(dp[mask ^ s], total[s]))
                if s == 0:
                    break
                s = (s - 1) & mask
        dp = nd
    return dp[full]


# ---------- Approach 2: Backtracking with Pruning ⭐ ----------
def distribute_cookies(cookies: list[int], k: int) -> int:
    kids = [0] * k
    best = inf

    def give(i: int) -> None:
        nonlocal best
        if i == len(cookies):
            best = min(best, max(kids))
            return
        for j in range(k):
            if kids[j] + cookies[i] >= best:  # can't beat the best answer
                if kids[j] == 0:  # later kids are empty too
                    break
                continue
            empty = kids[j] == 0
            kids[j] += cookies[i]
            give(i + 1)
            kids[j] -= cookies[i]
            if empty:  # other empty kids = same subtree
                break

    give(0)
    return best


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([8, 15, 10, 20, 8], 2), ([6, 1, 3, 2, 2, 4, 1, 2], 3), ([5, 5, 5], 3), ([1, 2, 3, 4, 5, 6, 7, 8], 2),
             ([10, 1, 1, 1], 2)]
    for c, k in tests:
        print("submaskDP:", distribute_cookies_dp(c, k))
        print("backtrack:", distribute_cookies(c, k))
        print("---")

"""
Syntax notes (Python):
- mask & -mask isolates the lowest set bit; .bit_length() - 1 turns it into an index.
- s = (s - 1) & mask steps to the next smaller submask; stop after s == 0.
- nonlocal best lets the nested function update the outer answer.
- total[:] copies a list (dp must not alias total).
"""
