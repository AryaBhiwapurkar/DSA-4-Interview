"""
0168. Excel Sheet Column Title  |  Easy  |  Math & Geometry
Link: https://leetcode.com/problems/excel-sheet-column-title/

Problem: Column number -> spreadsheet column letters (1 = A, 26 = Z, 27 = AA).

Examples:
  1            -> "A"
  28           -> "AB"
  701          -> "ZY"
  26           -> "Z"
  52           -> "AZ"
  2147483647   -> "FXSHRXW"

Approaches:
  1. Mod 26 with a Z fix-up             O(log n) time, O(1) extra
  2. Decrement before each digit  ⭐    O(log n) time, O(1) extra   <- go-to
"""


# ---------- Approach 1: Mod 26 with a Z Fix-up ----------
def convert_to_title_fixup(n: int) -> str:
    out = []
    while n > 0:
        r = n % 26
        if r == 0:  # Z = 26: borrow one from the next place
            out.append("Z")
            n = n // 26 - 1
        else:
            out.append(chr(ord("A") + r - 1))
            n //= 26
    return "".join(reversed(out))


# ---------- Approach 2: Decrement Before Each Digit ⭐ ----------
def convert_to_title(column_number: int) -> str:
    out = []
    while column_number > 0:
        column_number, r = divmod(column_number - 1, 26)  # digits 1..26 -> 0..25
        out.append(chr(ord("A") + r))
    return "".join(reversed(out))  # built least significant first


# ---------- Driver ----------
if __name__ == "__main__":
    for n in (1, 28, 701, 26, 52, 2**31 - 1):
        print("fixup    :", convert_to_title_fixup(n))
        print("decrement:", convert_to_title(n))
        print("---")

"""
Syntax notes (Python):
- divmod(x, 26) returns (quotient, remainder) in one call.
- chr(ord("A") + k) maps 0..25 to A..Z.
- "".join(reversed(list)) builds the final string once.
"""
