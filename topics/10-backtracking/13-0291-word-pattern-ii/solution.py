"""
0291. Word Pattern II  |  Medium  |  Backtracking  (Premium)
Link: https://leetcode.com/problems/word-pattern-ii/

Problem: Can s be split into non-empty words so that pattern letters map
         one-to-one onto words?

Examples:
  "abab", "redblueredblue"   -> true
  "aaaa", "asdasdasdasd"     -> true
  "aabb", "xyzabcxzyabc"     -> false
  "ab",   "aa"               -> false
  "a",    "x"                -> true
  "abba", "dogcatcatdog"     -> true

Approaches:
  1. Try every cut, then verify            O(C(n-1, m-1) * n) time, O(m + n) space
  2. Backtracking with map + used set  ⭐  exponential worst, O(m + n) space   <- go-to
"""


# ---------- Approach 1: Try Every Cut, Then Verify ----------
def word_pattern_match_cuts(pattern: str, s: str) -> bool:
    pieces: list[str] = []

    def bijective() -> bool:
        pairs = set(zip(pattern, pieces))
        return len(pairs) == len(set(pattern)) == len(set(pieces))

    def cuts(j: int) -> bool:
        if len(pieces) == len(pattern):
            return j == len(s) and bijective()
        for e in range(j + 1, len(s) + 1):
            pieces.append(s[j:e])
            if cuts(e):
                return True
            pieces.pop()
        return False

    return cuts(0)


# ---------- Approach 2: Backtracking with Map + Used Set ⭐ ----------
def word_pattern_match(pattern: str, s: str) -> bool:
    word: dict[str, str] = {}
    used: set[str] = set()

    def bt(i: int, j: int) -> bool:
        if i == len(pattern):
            return j == len(s)
        c = pattern[i]
        if c in word:  # mapped: s must continue with it
            w = word[c]
            return s.startswith(w, j) and bt(i + 1, j + len(w))
        letters_left = len(pattern) - i - 1  # each needs at least 1 char
        for e in range(j + 1, len(s) - letters_left + 1):
            w = s[j:e]
            if w in used:  # another letter owns this word
                continue
            word[c] = w
            used.add(w)
            if bt(i + 1, e):
                return True
            del word[c]  # undo both sides
            used.remove(w)
        return False

    return bt(0, 0)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [("abab", "redblueredblue"), ("aaaa", "asdasdasdasd"), ("aabb", "xyzabcxzyabc"), ("ab", "aa"),
             ("a", "x"), ("abba", "dogcatcatdog")]
    for p, s in tests:
        print("cuts:", str(word_pattern_match_cuts(p, s)).lower())
        print("bt  :", str(word_pattern_match(p, s)).lower())
        print("---")

"""
Syntax notes (Python):
- s.startswith(w, j) checks for w at position j without slicing.
- Bijection test: the set of (letter, word) pairs has the same size as both distinct sets.
- len(a) == len(b) == len(c) chains two equality checks.
"""
