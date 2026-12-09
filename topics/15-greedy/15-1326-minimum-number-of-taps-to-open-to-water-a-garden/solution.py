"""
1326. Minimum Number of Taps to Open to Water a Garden  |  Hard  |  Greedy
Link: https://leetcode.com/problems/minimum-number-of-taps-to-open-to-water-a-garden/

Problem: Tap i waters [i - ranges[i], i + ranges[i]]. Min taps to water the
         whole segment [0, n]; -1 if impossible.

Examples:
  n=5, [3,4,1,1,0,0]          -> 1
  n=3, [0,0,0,0]              -> -1
  n=7, [1,2,1,0,2,1,0,1]      -> 3
  n=8, [4,0,0,0,0,0,0,0,4]    -> 2
  n=8, [4,0,0,0,4,0,0,0,4]    -> 1

Approaches:
  1. DP over positions               O(n * R) time, O(n) space
  2. Reach array + jump sweep  ⭐    O(n) time, O(n) space   <- go-to
"""

from math import inf


# ---------- Approach 1: DP over Positions ----------
def min_taps_dp(n: int, ranges: list[int]) -> int:
    dp = [0] + [inf] * n  # dp[x] = min taps watering [0, x]
    taps = sorted((max(0, i - r), min(n, i + r)) for i, r in enumerate(ranges))  # by left end
    for l, r in taps:
        for x in range(l + 1, r + 1):
            dp[x] = min(dp[x], dp[l] + 1)
    return -1 if dp[n] == inf else int(dp[n])


# ---------- Approach 2: Reach Array + Jump Sweep ⭐ ----------
def min_taps(n: int, ranges: list[int]) -> int:
    reach = [0] * (n + 1)  # reach[l] = farthest right end from left end l
    for i, r in enumerate(ranges):
        l = max(0, i - r)
        reach[l] = max(reach[l], min(n, i + r))
    taps = end = far = 0
    for i in range(n):
        far = max(far, reach[i])
        if i == end:  # coverage ends here: open another tap
            if far <= i:  # nothing waters past i
                return -1
            taps += 1
            end = far
            if end >= n:
                break
    return taps


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(5, [3, 4, 1, 1, 0, 0]), (3, [0, 0, 0, 0]), (7, [1, 2, 1, 0, 2, 1, 0, 1]),
             (8, [4, 0, 0, 0, 0, 0, 0, 0, 4]), (8, [4, 0, 0, 0, 4, 0, 0, 0, 4])]
    for n, r in tests:
        print("dp    :", min_taps_dp(n, r))
        print("greedy:", min_taps(n, r))
        print("---")

"""
Syntax notes (Python):
- sorted(generator of tuples) sorts by the first item, then the second.
- inf + 1 is still inf, so the DP needs no reachability check.
- int(dp[n]) turns the stored value back into an int for printing.
"""
