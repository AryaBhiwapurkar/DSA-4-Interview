"""
0140. Word Break II  |  Hard  |  1-D Dynamic Programming
Link: https://leetcode.com/problems/word-break-ii/

Problem: All ways to split s into dictionary words (reusable), as space-joined sentences.

Examples (printed sorted):
  "catsanddog", [cat,cats,and,sand,dog]                 -> [cat sand dog, cats and dog]
  "pineapplepenapple", [apple,pen,applepen,pine,pineapple]
                        -> [pine apple pen apple, pine applepen apple, pineapple pen apple]
  "catsandog", [cats,dog,sand,and,cat]                  -> []
  "aaa", [a,aa]                                         -> [a a a, a aa, aa a]

Approaches:
  1. Plain backtracking          O(2^n * n) time, O(n) extra space
  2. Memoized DFS on index  ⭐   O(n^2 + output) splits, O(output) space   <- go-to
"""

from functools import cache


# ---------- Approach 1: Plain Backtracking ----------
def word_break_backtrack(s: str, word_dict: list[str]) -> list[str]:
    words, out, path = set(word_dict), [], []

    def bt(i: int) -> None:
        if i == len(s):
            out.append(" ".join(path))
            return
        for j in range(i + 1, len(s) + 1):
            if s[i:j] in words:
                path.append(s[i:j])
                bt(j)
                path.pop()

    bt(0)
    return out


# ---------- Approach 2: Memoized DFS on the Index ⭐ ----------
def word_break(s: str, word_dict: list[str]) -> list[str]:
    words, n = set(word_dict), len(s)

    @cache
    def solve(i: int) -> list[str]:
        if i == n:
            return [""]  # one empty sentence, not none
        res = []
        for j in range(i + 1, n + 1):
            w = s[i:j]
            if w in words:
                res += [w + " " + t if t else w for t in solve(j)]
        return res  # failures are cached too

    return solve(0)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [("catsanddog", ["cat", "cats", "and", "sand", "dog"]),
             ("pineapplepenapple", ["apple", "pen", "applepen", "pine", "pineapple"]),
             ("catsandog", ["cats", "dog", "sand", "and", "cat"]), ("aaa", ["a", "aa"])]
    for s, d in tests:
        print("backtrack: [" + ", ".join(sorted(word_break_backtrack(s, d))) + "]")
        print("memo     : [" + ", ".join(sorted(word_break(s, d))) + "]")
        print("---")

"""
Syntax notes (Python):
- @functools.cache memoises a nested function keyed on its arguments.
- [w + " " + t if t else w for t in ...] avoids a trailing space at the end of the string.
- " ".join(path) builds a sentence from the current path in one call.
"""
