"""
0132. Palindrome Partitioning II  |  Hard  |  1-D Dynamic Programming
Link: https://leetcode.com/problems/palindrome-partitioning-ii/

Problem: Minimum cuts so that every piece of s is a palindrome.

Examples:
  "aab"      -> 1
  "a"        -> 0
  "ab"       -> 1
  "abccbc"   -> 2
  "racecar"  -> 0

Approaches:
  1. Palindrome table + cuts DP  ⭐   O(n^2) time, O(n^2) space   <- go-to
  2. Expand around centres           O(n^2) time, O(n) space
"""


# ---------- Approach 1: Palindrome Table + Cuts DP ⭐ ----------
def min_cut(s: str) -> int:
    n = len(s)
    pal = [[False] * n for _ in range(n)]
    cuts = list(range(n))  # worst case: every char alone
    for i in range(n):
        for j in range(i + 1):
            if s[j] == s[i] and (i - j < 2 or pal[j + 1][i - 1]):
                pal[j][i] = True
                # s[j..i] is the last piece; a palindromic whole prefix needs 0 cuts
                cuts[i] = 0 if j == 0 else min(cuts[i], cuts[j - 1] + 1)
    return cuts[-1]


# ---------- Approach 2: Expand Around Centres ----------
def min_cut_centres(s: str) -> int:
    n = len(s)
    cuts = list(range(n))
    for c in range(n):
        for l, r in ((c, c), (c, c + 1)):  # odd and even centres
            while l >= 0 and r < n and s[l] == s[r]:
                cuts[r] = min(cuts[r], 0 if l == 0 else cuts[l - 1] + 1)  # cuts[l-1] is final
                l, r = l - 1, r + 1
    return cuts[-1]


# ---------- Driver ----------
if __name__ == "__main__":
    for s in ["aab", "a", "ab", "abccbc", "racecar"]:
        print("table  :", min_cut(s))
        print("centres:", min_cut_centres(s))
        print("---")

"""
Syntax notes (Python):
- list(range(n)) initialises cuts to the worst case 0, 1, ..., n-1 in one go.
- for l, r in ((c, c), (c, c + 1)) covers odd and even centres with one loop body.
- l, r = l - 1, r + 1 moves both ends in one statement.
"""
