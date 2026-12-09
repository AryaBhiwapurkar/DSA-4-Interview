"""
0279. Perfect Squares  |  Medium  |  1-D DP
Link: https://leetcode.com/problems/perfect-squares/

Problem: Fewest perfect squares (1, 4, 9, ...) that sum to n.

Examples:
  n = 12  -> 3   (4 + 4 + 4)
  n = 13  -> 2   (4 + 9)
  n = 1   -> 1
  n = 7   -> 4   (4 + 1 + 1 + 1)
  n = 100 -> 1

Approaches:
  1. BFS over remainders     O(n sqrt n) time, O(n) space
  2. Bottom-up DP  ⭐        O(n sqrt n) time, O(n) space   <- go-to
"""

from math import isqrt


# ---------- Approach 1: BFS over Remainders ----------
def num_squares_bfs(n: int) -> int:
    squares = [j * j for j in range(1, isqrt(n) + 1)]
    level, frontier, seen = 0, {n}, {n}
    while frontier:
        level += 1
        nxt = set()
        for cur in frontier:
            for s in squares:
                if s > cur:
                    break
                if s == cur:  # first level to hit 0 is the fewest squares
                    return level
                if cur - s not in seen:
                    seen.add(cur - s)
                    nxt.add(cur - s)
        frontier = nxt
    return -1


# ---------- Approach 2: Bottom-up DP ⭐ ----------
def num_squares(n: int) -> int:
    squares = [j * j for j in range(1, isqrt(n) + 1)]
    dp = [0] + [n] * n  # n ones is always a valid upper bound
    for i in range(1, n + 1):
        for s in squares:
            if s > i:
                break
            dp[i] = min(dp[i], dp[i - s] + 1)  # last square used is s
    return dp[n]


# ---------- Driver ----------
if __name__ == "__main__":
    for n in (12, 13, 1, 7, 100):
        print("bfs:", num_squares_bfs(n))
        print("dp :", num_squares(n))
        print("---")

"""
Syntax notes (Python):
- math.isqrt(n) is the exact integer square root (no float rounding).
- [0] + [n] * n builds dp with a base case and an upper-bound fill.
- A set frontier per level is BFS without a deque when only the level count matters.
"""
