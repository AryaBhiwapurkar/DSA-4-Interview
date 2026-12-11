"""
0044. Wildcard Matching  |  Hard  |  2-D DP
Link: https://leetcode.com/problems/wildcard-matching/

Problem: Does pattern p ('?' = any one char, '*' = any sequence) match all of s?

Examples:
  "aa", "a"            -> false
  "aa", "*"            -> true
  "cb", "?a"           -> false
  "adceb", "*a*b"      -> true
  "acdcb", "a*c?b"     -> false
  "", "***"            -> true
  "abc", ""            -> false

Approaches:
  1. Memoised recursion on (i, j)        O(mn) time, O(mn) space
  2. Bottom-up DP, two rows  ⭐          O(mn) time, O(n) space   <- go-to
  3. Greedy with star backtracking       O(mn) worst, O(1) space
"""

from functools import cache


# ---------- Approach 1: Memoised Recursion ----------
def is_match_memo(s: str, p: str) -> bool:
    m, n = len(s), len(p)

    @cache
    def f(i: int, j: int) -> bool:  # s[i:] vs p[j:]
        if j == n:
            return i == m
        if p[j] == "*":
            return f(i, j + 1) or (i < m and f(i + 1, j))  # empty, or eat one and stay
        return i < m and p[j] in ("?", s[i]) and f(i + 1, j + 1)

    return f(0, 0)


# ---------- Approach 2: Bottom-up DP, Two Rows ⭐ ----------
def is_match(s: str, p: str) -> bool:
    n = len(p)
    prev = [True] + [False] * n
    for j in range(1, n + 1):
        prev[j] = prev[j - 1] and p[j - 1] == "*"  # "" vs all-star prefix
    for ch in s:
        cur = [False] * (n + 1)  # non-empty s vs empty pattern is False
        for j in range(1, n + 1):
            if p[j - 1] == "*":
                cur[j] = cur[j - 1] or prev[j]  # star empty | star eats ch
            else:
                cur[j] = p[j - 1] in ("?", ch) and prev[j - 1]
        prev = cur
    return prev[n]


# ---------- Approach 3: Greedy with Star Backtracking ----------
def is_match_greedy(s: str, p: str) -> bool:
    i = j = 0
    star, mark = -1, 0  # last '*' in p, s index where it started
    while i < len(s):
        if j < len(p) and p[j] in ("?", s[i]):
            i, j = i + 1, j + 1
        elif j < len(p) and p[j] == "*":
            star, mark, j = j, i, j + 1  # try star = "" first
        elif star != -1:
            mark += 1  # star eats one more
            i, j = mark, star + 1
        else:
            return False
    while j < len(p) and p[j] == "*":  # trailing stars match ""
        j += 1
    return j == len(p)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [("aa", "a"), ("aa", "*"), ("cb", "?a"), ("adceb", "*a*b"), ("acdcb", "a*c?b"), ("", "***"), ("abc", "")]
    for s, p in tests:
        print("memo  :", str(is_match_memo(s, p)).lower())
        print("dp    :", str(is_match(s, p)).lower())
        print("greedy:", str(is_match_greedy(s, p)).lower())
        print("---")

"""
Syntax notes (Python):
- functools.cache is lru_cache(maxsize=None) with a shorter name (3.9+).
- p[j] in ("?", s[i]) checks "wildcard or same letter" in one test.
- [True] + [False] * n builds the base row: only the empty prefix matches "".
"""
