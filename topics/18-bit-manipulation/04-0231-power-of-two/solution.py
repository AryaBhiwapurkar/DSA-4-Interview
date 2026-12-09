"""
0231. Power of Two  |  Easy  |  Bit Manipulation
Link: https://leetcode.com/problems/power-of-two/

Problem: Is n equal to 2^x for some x >= 0?

Examples:
  1             -> true
  16            -> true
  3             -> false
  0             -> false
  -16           -> false
  1073741824    -> true    (2^30)
  -2147483648   -> false

Approaches:
  1. Divide by 2 while even        O(log n) time, O(1) space
  2. n > 0 && n & (n-1) == 0  ⭐   O(1) time, O(1) space   <- go-to
"""


# ---------- Approach 1: Divide by 2 While Even ----------
def is_power_of_two_loop(n: int) -> bool:
    if n <= 0:
        return False
    while n % 2 == 0:
        n //= 2
    return n == 1


# ---------- Approach 2: n & (n - 1) ⭐ ----------
def is_power_of_two(n: int) -> bool:
    return n > 0 and n & (n - 1) == 0  # one set bit, and positive


# ---------- Driver ----------
if __name__ == "__main__":
    for n in (1, 16, 3, 0, -16, 1073741824, -(2**31)):
        print("loop :", str(is_power_of_two_loop(n)).lower())
        print("bits :", str(is_power_of_two(n)).lower())
        print("---")

"""
Syntax notes (Python):
- In Python, & binds tighter than ==, so n & (n - 1) == 0 works without extra parens (unlike C++).
- n.bit_count() == 1 (3.10+) is another one-liner for positive n.
- Negative ints act as infinite two's complement, so the n > 0 guard is still needed.
"""
