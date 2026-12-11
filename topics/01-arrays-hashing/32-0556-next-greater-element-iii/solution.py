"""
0556. Next Greater Element III  |  Medium  |  Arrays & Hashing
Link: https://leetcode.com/problems/next-greater-element-iii/

Problem: Smallest integer > n using exactly n's digits; -1 if none or if it
         doesn't fit in a signed 32-bit integer.

Examples:
  12          -> 21
  21          -> -1
  230241      -> 230412
  2147483486  -> -1      (next would be 2147483648 > INT_MAX)
  1999999999  -> -1      (9199999999 overflows)
  12443322    -> 13222344
  7           -> -1

Approaches:
  1. Try every change point              O(d^3 log d) time, O(d) space
  2. Next permutation on digits  ⭐      O(d) time, O(d) space   <- go-to
"""

INT_MAX = 2**31 - 1


# ---------- Approach 1: Try Every Change Point ----------
def next_greater_element_brute(n: int) -> int:
    d = list(str(n))
    best = None
    for i in range(len(d)):
        for j in range(i + 1, len(d)):
            if d[j] > d[i]:
                rest = d[i:]
                rest.remove(d[j])  # one copy of the bigger digit moves to position i
                cand = int("".join(d[:i] + [d[j]] + sorted(rest)))
                if best is None or cand < best:
                    best = cand
    return best if best is not None and best <= INT_MAX else -1


# ---------- Approach 2: Next Permutation on Digits ⭐ ----------
def next_greater_element(n: int) -> int:
    d = list(str(n))
    i = len(d) - 2
    while i >= 0 and d[i] >= d[i + 1]:  # descending suffix is already maximal
        i -= 1
    if i < 0:
        return -1
    j = len(d) - 1
    while d[j] <= d[i]:  # rightmost digit bigger than the pivot
        j -= 1
    d[i], d[j] = d[j], d[i]
    d[i + 1:] = reversed(d[i + 1:])  # smallest arrangement of the suffix
    res = int("".join(d))
    return res if res <= INT_MAX else -1


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [12, 21, 230241, 2147483486, 1999999999, 12443322, 7]
    for n in tests:
        print("brute   :", next_greater_element_brute(n))
        print("nextperm:", next_greater_element(n))
        print("---")

"""
Syntax notes (Python):
- list(str(n)) splits a number into digit characters; single-digit chars compare like digits.
- d[i + 1:] = reversed(d[i + 1:]) reverses a suffix in place via slice assignment.
- list.remove(x) deletes the first occurrence only.
"""
