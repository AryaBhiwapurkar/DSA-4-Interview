"""
0639. Decode Ways II  |  Hard  |  1-D Dynamic Programming
Link: https://leetcode.com/problems/decode-ways-ii/

Problem: Count decodings (A=1..Z=26) of digits plus '*' (= any of 1-9), mod 1e9+7.

Examples:
  "*"     -> 9
  "1*"    -> 18
  "2*"    -> 15
  "**"    -> 96
  "*1"    -> 11
  "*0"    -> 2
  "0"     -> 0

Approaches:
  1. Memoized recursion on index       O(n) time, O(n) space
  2. Rolling two-variable DP  ⭐       O(n) time, O(1) space   <- go-to
"""

from functools import cache

MOD = 10**9 + 7


def one(c: str) -> int:
    """Ways to read c as a single letter."""
    return 9 if c == "*" else 0 if c == "0" else 1


def two(a: str, b: str) -> int:
    """Ways to read 'ab' as a letter 10..26."""
    if a == "*" and b == "*":
        return 15  # 11-19, 21-26
    if a == "*":
        return 2 if b <= "6" else 1  # 1b and 2b, or only 1b
    if b == "*":
        return {"1": 9, "2": 6}.get(a, 0)
    return 1 if 10 <= int(a + b) <= 26 else 0


# ---------- Approach 1: Memoized Recursion on the Index ----------
def num_decodings_memo(s: str) -> int:
    n = len(s)

    @cache
    def ways(i: int) -> int:
        if i == n:
            return 1
        r = one(s[i]) * ways(i + 1)
        if i + 1 < n:
            r += two(s[i], s[i + 1]) * ways(i + 2)
        return r % MOD

    return ways(0)


# ---------- Approach 2: Rolling Two-variable DP ⭐ ----------
def num_decodings(s: str) -> int:
    prev2, prev1 = 1, one(s[0])  # dp[0], dp[1]
    for i in range(1, len(s)):
        prev2, prev1 = prev1, (one(s[i]) * prev1 + two(s[i - 1], s[i]) * prev2) % MOD
    return prev1


# ---------- Driver ----------
if __name__ == "__main__":
    for s in ["*", "1*", "2*", "**", "*1", "*0", "0"]:
        print("memo   :", num_decodings_memo(s))
        print("rolling:", num_decodings(s))
        print("---")

"""
Syntax notes (Python):
- {"1": 9, "2": 6}.get(a, 0) is a compact case table with a default.
- prev2, prev1 = prev1, new rolls the window in one statement.
- Comparing single characters ("6" <= b) works because digits are ordered in ASCII.
"""
