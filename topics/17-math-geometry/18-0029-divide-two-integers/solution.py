"""
0029. Divide Two Integers  |  Medium  |  Math & Geometry
Link: https://leetcode.com/problems/divide-two-integers/

Problem: Integer division (truncate toward zero) without *, /, %; clamp to 32-bit.

Examples:
  10 / 3                  -> 3
  7 / -3                  -> -2
  -2147483648 / -1        -> 2147483647   (clamped)
  -2147483648 / 1         -> -2147483648
  1 / 1                   -> 1
  -7 / 2                  -> -3

Approaches:
  1. Doubling (exponential search) subtraction   O(log^2 n) time, O(1) space
  2. Bit-shift long division  ⭐                 O(32) time, O(1) space   <- go-to
"""

INT_MAX, INT_MIN = 2**31 - 1, -(2**31)


# ---------- Approach 1: Doubling Subtraction ----------
def divide_doubling(dividend: int, divisor: int) -> int:
    if dividend == INT_MIN and divisor == -1:  # only overflow case
        return INT_MAX
    neg = (dividend < 0) != (divisor < 0)
    a, b, q = abs(dividend), abs(divisor), 0
    while a >= b:
        t, m = b, 1
        while (t << 1) <= a:  # biggest b * 2^k that fits
            t <<= 1
            m <<= 1
        a -= t
        q += m
    return -q if neg else q


# ---------- Approach 2: Bit-shift Long Division ⭐ ----------
def divide(dividend: int, divisor: int) -> int:
    if dividend == INT_MIN and divisor == -1:  # only overflow case
        return INT_MAX
    neg = (dividend < 0) != (divisor < 0)
    a, b, q = abs(dividend), abs(divisor), 0
    for i in range(31, -1, -1):
        if (a >> i) >= b:  # same check as C++, where b << i could overflow
            a -= b << i
            q += 1 << i
    return -q if neg else q


# ---------- Driver ----------
if __name__ == "__main__":
    for x, y in [(10, 3), (7, -3), (INT_MIN, -1), (INT_MIN, 1), (1, 1), (-7, 2)]:
        print("doubling:", divide_doubling(x, y))
        print("shifts  :", divide(x, y))
        print("---")

"""
Syntax notes (Python):
- Python ints never overflow, so the 32-bit clamp must be applied by hand.
- -7 // 2 == -4 (floor); compute on abs values and reapply the sign for truncation.
- 2**31 is exponentiation; 1 << i is the shift form used inside the loop.
"""
