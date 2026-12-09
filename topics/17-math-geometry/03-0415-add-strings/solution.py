"""
0415. Add Strings  |  Easy  |  Math & Geometry
Link: https://leetcode.com/problems/add-strings/

Problem: Sum two non-negative decimal strings without big-int conversion.

Examples:
  "11"  + "123"   -> "134"
  "456" + "77"    -> "533"
  "0"   + "0"     -> "0"
  "999" + "1"     -> "1000"
  "5"   + "5"     -> "10"

Approaches:
  1. Reverse, add by index, reverse back   O(max(m,n)) time, O(max(m,n)) space
  2. Two pointers from the right  ⭐       O(max(m,n)) time, O(max(m,n)) space   <- go-to
"""

from itertools import zip_longest


# ---------- Approach 1: Reverse, Add Index by Index, Reverse Back ----------
def add_strings_reverse(a: str, b: str) -> str:
    res, carry = [], 0
    for x, y in zip_longest(reversed(a), reversed(b), fillvalue="0"):  # index k = 10^k digit
        s = carry + int(x) + int(y)
        res.append(str(s % 10))
        carry = s // 10
    if carry:
        res.append("1")
    return "".join(reversed(res))


# ---------- Approach 2: Two Pointers from the Right ⭐ ----------
def add_strings(num1: str, num2: str) -> str:
    i, j, carry, res = len(num1) - 1, len(num2) - 1, 0, []
    while i >= 0 or j >= 0 or carry:  # carry keeps the loop alive for "999"+"1"
        s = carry
        if i >= 0:
            s += ord(num1[i]) - ord("0")
            i -= 1
        if j >= 0:
            s += ord(num2[j]) - ord("0")
            j -= 1
        res.append(chr(ord("0") + s % 10))
        carry = s // 10
    return "".join(reversed(res))  # appended least significant first


# ---------- Driver ----------
if __name__ == "__main__":
    for a, b in [("11", "123"), ("456", "77"), ("0", "0"), ("999", "1"), ("5", "5")]:
        print("reverse :", add_strings_reverse(a, b))
        print("pointers:", add_strings(a, b))
        print("---")

"""
Syntax notes (Python):
- zip_longest(..., fillvalue="0") pads the shorter sequence.
- ord(ch) - ord("0") / chr(ord("0") + d) convert digit chars without int().
- Collect characters in a list and "".join once; += on str in a loop is quadratic in the worst case.
"""
