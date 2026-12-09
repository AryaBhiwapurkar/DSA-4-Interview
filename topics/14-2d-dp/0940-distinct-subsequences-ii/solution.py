"""
0940. Distinct Subsequences II  |  Hard  |  2-D Dynamic Programming
Link: https://leetcode.com/problems/distinct-subsequences-ii/

Problem: Number of distinct non-empty subsequences of s, mod 1e9+7.

Examples:
  "abc"   -> 7
  "aba"   -> 6
  "aaa"   -> 3
  "abab"  -> 11
  "z"     -> 1

Approaches:
  1. Generate all subsequences into a set   O(2^n * n) time, O(2^n * n) space
  2. Counts by last character  ⭐           O(26 n) time, O(1) space   <- go-to
"""

from itertools import combinations

MOD = 10**9 + 7


# ---------- Approach 1: Generate All Subsequences into a Set ----------
def distinct_subseq_ii_brute(s: str) -> int:
    seen = {"".join(c) for k in range(1, len(s) + 1) for c in combinations(s, k)}  # keeps order
    return len(seen) % MOD


# ---------- Approach 2: Counts by Last Character ⭐ ----------
def distinct_subseq_ii(s: str) -> int:
    end = [0] * 26  # distinct subsequences ending with each letter
    for ch in s:
        end[ord(ch) - ord("a")] = (sum(end) + 1) % MOD  # overwrite: old ones are re-created
    return sum(end) % MOD


# ---------- Driver ----------
if __name__ == "__main__":
    for s in ["abc", "aba", "aaa", "abab", "z"]:
        print("brute  :", distinct_subseq_ii_brute(s))
        print("byLast :", distinct_subseq_ii(s))
        print("---")

"""
Syntax notes (Python):
- itertools.combinations(s, k) yields index-ordered picks, i.e. subsequences of length k.
- ord(ch) - ord("a") maps a letter to 0..25.
- Python ints don't overflow, but take % MOD anyway to match the expected output.
"""
