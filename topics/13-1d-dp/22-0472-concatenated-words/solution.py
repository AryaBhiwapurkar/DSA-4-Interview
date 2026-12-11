"""
0472. Concatenated Words  |  Hard  |  1-D Dynamic Programming
Link: https://leetcode.com/problems/concatenated-words/

Problem: Words that are a concatenation of >= 2 shorter words from the same list.

Examples (printed sorted):
  [cat,cats,catsdogcats,dog,dogcatsdog,hippopotamuses,rat,ratcatdogcat]
                                       -> [catsdogcats, dogcatsdog, ratcatdogcat]
  [cat,dog,catdog]                     -> [catdog]
  [a,aa,aaa,b]                         -> [aa, aaa]
  [abc,def]                            -> []

Approaches:
  1. Word Break against all other words    O(n * L^3) time, O(n * L) space
  2. Sort by length + Word Break  ⭐       O(n log n + n * L^3) time, O(n * L) space   <- go-to
"""


def can_split(w: str, words: set[str], forbid_whole: bool) -> bool:
    """dp[i] = w[:i] splits into words; if forbid_whole, w itself is not a valid single piece."""
    n = len(w)
    if n == 0:
        return False
    dp = [True] + [False] * n
    for i in range(1, n + 1):
        dp[i] = any(dp[j] and w[j:i] in words
                    for j in range(i) if not (forbid_whole and j == 0 and i == n))  # need >= 2 pieces
    return dp[n]


# ---------- Approach 1: Word Break Against All Other Words ----------
def find_all_concatenated_words_all(words: list[str]) -> list[str]:
    s = set(words)
    return [w for w in words if can_split(w, s, True)]


# ---------- Approach 2: Sort by Length + Word Break ⭐ ----------
def find_all_concatenated_words_in_a_dict(words: list[str]) -> list[str]:
    seen, res = set(), []
    for w in sorted(words, key=len):
        if can_split(w, seen, False):  # seen never contains w itself
            res.append(w)
        seen.add(w)
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [["cat", "cats", "catsdogcats", "dog", "dogcatsdog", "hippopotamuses", "rat", "ratcatdogcat"],
             ["cat", "dog", "catdog"], ["a", "aa", "aaa", "b"], ["abc", "def"]]
    for w in tests:
        print("allWords: [" + ", ".join(sorted(find_all_concatenated_words_all(w))) + "]")
        print("sorted  : [" + ", ".join(sorted(find_all_concatenated_words_in_a_dict(w))) + "]")
        print("---")

"""
Syntax notes (Python):
- sorted(words, key=len) orders by length without touching the input list.
- any(... for j in range(i) if cond) short-circuits at the first valid split.
- [True] + [False] * n builds the dp array with dp[0] = True.
"""
