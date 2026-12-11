"""
0714. Best Time to Buy and Sell Stock with Transaction Fee  |  Medium  |  2-D DP
Link: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-transaction-fee/

Problem: Unlimited trades, one share at a time, pay `fee` per completed trade. Max profit.

Examples:
  [1,3,2,8,4,9], fee 2      -> 8
  [1,3,7,5,10,3], fee 3     -> 6
  [5], fee 1                -> 0
  [9,7,5,3], fee 0          -> 0

Approaches:
  1. Memoised recursion on (day, holding)   O(n) time, O(n) space
  2. Hold/free state machine  ⭐             O(n) time, O(1) space   <- go-to
"""

import sys
from functools import lru_cache

sys.setrecursionlimit(10**6)


# ---------- Approach 1: Memoised Recursion ----------
def max_profit_memo(p: list[int], fee: int) -> int:
    n = len(p)

    @lru_cache(maxsize=None)
    def f(i: int, h: int) -> int:
        if i == n:
            return 0
        skip = f(i + 1, h)
        act = p[i] - fee + f(i + 1, 0) if h else -p[i] + f(i + 1, 1)  # sell pays the fee
        return max(skip, act)

    return f(0, 0)


# ---------- Approach 2: Hold/Free State Machine ⭐ ----------
def max_profit(prices: list[int], fee: int) -> int:
    hold, free = -prices[0], 0
    for p in prices[1:]:
        free = max(free, hold + p - fee)  # sell today
        hold = max(hold, free - p)  # buy today
    return free


# ---------- Driver ----------
if __name__ == "__main__":
    for p, fee in [([1, 3, 2, 8, 4, 9], 2), ([1, 3, 7, 5, 10, 3], 3), ([5], 1), ([9, 7, 5, 3], 0)]:
        print("memo :", max_profit_memo(p, fee))
        print("state:", max_profit(p, fee))
        print("---")

"""
Syntax notes (Python):
- @lru_cache(maxsize=None) memoises f(i, h) on its arguments.
- prices[1:] iterates from day 1 (a copy; fine for O(n)).
- `x if cond else y` picks sell vs buy in one expression.
"""
