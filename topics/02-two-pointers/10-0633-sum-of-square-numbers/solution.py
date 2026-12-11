"""
0633. Sum of Square Numbers  |  Medium  |  Two Pointers
Link: https://leetcode.com/problems/sum-of-square-numbers/

Problem: Do integers a, b exist with a^2 + b^2 = c (c >= 0)?

Examples:
  c = 5            -> true   (1 + 4)
  c = 3            -> false
  c = 0            -> true   (0 + 0)
  c = 2            -> true   (1 + 1)
  c = 2147483647   -> false  (overflow test)
  c = 2147483600   -> true

Approaches:
  1. Fix a, check the rest is a square   O(sqrt c) time, O(1) space
  2. Two pointers  ⭐                    O(sqrt c) time, O(1) space   <- go-to
"""

from math import isqrt


# ---------- Approach 1: Fix a, Check the Rest Is a Square ----------
def judge_square_sum_check(c: int) -> bool:
    for a in range(isqrt(c) + 1):
        r = c - a * a
        if isqrt(r) ** 2 == r:
            return True
    return False


# ---------- Approach 2: Two Pointers ⭐ ----------
def judge_square_sum(c: int) -> bool:
    a, b = 0, isqrt(c)
    while a <= b:  # a == b allowed (c = 2)
        s = a * a + b * b
        if s == c:
            return True
        if s < c:
            a += 1
        else:
            b -= 1
    return False


# ---------- Driver ----------
if __name__ == "__main__":
    for c in [5, 3, 0, 2, 2147483647, 2147483600]:
        print("check  :", str(judge_square_sum_check(c)).lower())
        print("twoPtrs:", str(judge_square_sum(c)).lower())
        print("---")

"""
Syntax notes (Python):
- math.isqrt(n) is the exact integer floor square root (no float error).
- Python ints never overflow, so a * a + b * b is safe at any size.
- str(True).lower() prints "true" to match the C++ output.
"""
