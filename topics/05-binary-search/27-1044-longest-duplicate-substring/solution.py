"""
1044. Longest Duplicate Substring  |  Hard  |  Binary Search
Link: https://leetcode.com/problems/longest-duplicate-substring/

Problem: Return a longest substring occurring at least twice (overlaps
         allowed), or "" if none. This code returns the first one found.

Examples:
  "banana"      -> "ana"
  "abcd"        -> ""
  "aa"          -> "a"
  "aaaaa"       -> "aaaa"
  "abcabcbb"    -> "abc"

Approaches:
  1. Brute force by length               O(n^3) worst time, O(n^2) space
  2. Binary search + Rabin-Karp  ⭐      O(n log n) expected, O(n) space   <- go-to
"""

from collections import defaultdict

MOD = (1 << 61) - 1  # Mersenne prime: few collisions, and we verify hits anyway
B = 131


# ---------- Approach 1: Brute Force by Length ----------
def longest_dup_substring_brute(s: str) -> str:
    n = len(s)
    for L in range(n - 1, 0, -1):
        seen = set()
        for i in range(n - L + 1):
            sub = s[i:i + L]
            if sub in seen:
                return sub
            seen.add(sub)
    return ""


# ---------- Approach 2: Binary Search + Rabin-Karp ⭐ ----------
def find_repeat(s: str, L: int) -> int:
    """Start index of a window of length L that appeared earlier, or -1."""
    h = 0
    for c in s[:L]:
        h = (h * B + ord(c)) % MOD
    pw = pow(B, L, MOD)
    seen = defaultdict(list)
    seen[h].append(0)
    for i in range(1, len(s) - L + 1):
        h = (h * B - ord(s[i - 1]) * pw + ord(s[i + L - 1])) % MOD  # drop left, add right
        for j in seen[h]:
            if s[j:j + L] == s[i:i + L]:  # real match, not a collision
                return i
        seen[h].append(i)
    return -1


def longest_dup_substring(s: str) -> str:
    lo, hi, start = 0, len(s) - 1, 0  # lo is always 0 or a length that was found
    while lo < hi:
        mid = (lo + hi + 1) // 2  # upper midpoint: largest feasible length
        at = find_repeat(s, mid)
        if at != -1:
            lo, start = mid, at
        else:
            hi = mid - 1
    return s[start:start + lo]


# ---------- Driver ----------
if __name__ == "__main__":
    for s in ["banana", "abcd", "aa", "aaaaa", "abcabcbb"]:
        print(f'brute: "{longest_dup_substring_brute(s)}"')
        print(f'hash : "{longest_dup_substring(s)}"')
        print("---")

"""
Syntax notes (Python):
- pow(B, L, MOD) is fast modular exponentiation built into Python.
- Python's % always returns a non-negative result, so the rolling subtraction needs no fix-up.
- defaultdict(list) lets seen[h] be read and appended without a key check.
"""
