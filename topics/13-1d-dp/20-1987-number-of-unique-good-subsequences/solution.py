"""
1987. Number of Unique Good Subsequences  |  Hard  |  1-D Dynamic Programming
Link: https://leetcode.com/problems/number-of-unique-good-subsequences/

Problem: Count distinct non-empty subsequences of a binary string with no
         leading zero ("0" itself is allowed), mod 1e9+7.

Examples:
  "001"    -> 2
  "11"     -> 2
  "101"    -> 5
  "0"      -> 1
  "1100"   -> 7

Approaches:
  1. Brute force with a set              O(2^n * n) time, O(2^n * n) space
  2. Two counters by last character  ⭐   O(n) time, O(1) space   <- go-to
"""

from itertools import combinations

MOD = 10**9 + 7


# ---------- Approach 1: Brute Force with a Set ----------
def number_of_unique_good_subsequences_brute(s: str) -> int:
    good = set()
    for k in range(1, len(s) + 1):
        for idx in combinations(range(len(s)), k):
            t = "".join(s[i] for i in idx)
            if t == "0" or t[0] == "1":
                good.add(t)
    return len(good)


# ---------- Approach 2: Two Counters by Last Character ⭐ ----------
def number_of_unique_good_subsequences(binary: str) -> int:
    end0 = end1 = 0  # distinct good subsequences ending in 0 / 1
    for c in binary:
        if c == "1":
            end1 = (end0 + end1 + 1) % MOD  # every one so far + '1', plus "1": overwrite
        else:
            end0 = (end0 + end1) % MOD
    return (end0 + end1 + ("0" in binary)) % MOD  # the lone "0" counts once


# ---------- Driver ----------
if __name__ == "__main__":
    for s in ["001", "11", "101", "0", "1100"]:
        print("brute   :", number_of_unique_good_subsequences_brute(s))
        print("counters:", number_of_unique_good_subsequences(s))
        print("---")

"""
Syntax notes (Python):
- itertools.combinations(range(n), k) yields index tuples in increasing order (subsequences).
- ("0" in binary) is a bool, which adds as 0 or 1.
- end0 = end1 = 0 initialises two names in one statement (safe for immutable ints).
"""
