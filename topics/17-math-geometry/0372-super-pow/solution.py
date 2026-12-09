"""
0372. Super Pow  |  Medium  |  Math & Geometry
Link: https://leetcode.com/problems/super-pow/

Problem: a^b mod 1337, where b is a huge number given as a digit array.

Examples:
  a = 2,          b = [3]             -> 8
  a = 2,          b = [1,0]           -> 1024
  a = 1,          b = [4,3,3,8,5,2]   -> 1
  a = 2147483647, b = [2,0,0]         -> 1198
  a = 2,          b = [1,1]           -> 711   (2048 mod 1337)
  a = 1337,       b = [5]             -> 0

Approaches:
  1. Right-to-left digits (base^10 each step)   O(len b) time, O(1) space
  2. Left-to-right digits (Horner)  ⭐          O(len b) time, O(1) space   <- go-to
"""

MOD = 1337


# ---------- Approach 1: Right-to-left Digits ----------
def super_pow_right_to_left(a: int, b: list[int]) -> int:
    res, base = 1, a % MOD  # base = a^(10^k) for the k-th digit from the right
    for d in reversed(b):
        res = res * pow(base, d, MOD) % MOD
        base = pow(base, 10, MOD)
    return res


# ---------- Approach 2: Left-to-right Digits (Horner) ⭐ ----------
def super_pow(a: int, b: list[int]) -> int:
    res, a = 1, a % MOD  # reduce first so products stay small
    for d in b:
        res = pow(res, 10, MOD) * pow(a, d, MOD) % MOD  # a^(10e+d) = (a^e)^10 * a^d
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(2, [3]), (2, [1, 0]), (1, [4, 3, 3, 8, 5, 2]), (2147483647, [2, 0, 0]), (2, [1, 1]), (1337, [5])]
    for a, b in tests:
        print("rightToLeft:", super_pow_right_to_left(a, b))
        print("horner     :", super_pow(a, b))
        print("---")

"""
Syntax notes (Python):
- pow(x, e, m) is built-in fast modular exponentiation.
- reversed(b) iterates the digit list from least significant without copying.
- res, a = 1, a % MOD assigns both from the old values in one statement.
"""
