"""
0953. Verifying an Alien Dictionary  |  Easy  |  Advanced Graphs
Link: https://leetcode.com/problems/verifying-an-alien-dictionary/

Problem: Are the words sorted under the given alien alphabet order?

Examples:
  ["hello","leetcode"],      "hlabcdefgijkmnopqrstuvwxyz"   -> true
  ["word","world","row"],    "worldabcefghijkmnpqstuvxyz"   -> false
  ["apple","app"],           "abcdefghijklmnopqrstuvwxyz"   -> false
  ["app","apple"],           "abcdefghijklmnopqrstuvwxyz"   -> true
  ["a"],                     "zyxwvutsrqponmlkjihgfedcba"   -> true

Approaches:
  1. Translate to normal letters, then compare   O(total) time, O(total) space
  2. Adjacent-pair comparison  ⭐                O(total) time, O(1) space   <- go-to
"""


# ---------- Approach 1: Translate to Normal Letters, Then Compare ----------
def is_alien_sorted_translate(words: list[str], order: str) -> bool:
    rank = {c: i for i, c in enumerate(order)}
    keys = [[rank[c] for c in w] for w in words]  # lists compare lexicographically, prefix first
    return all(a <= b for a, b in zip(keys, keys[1:]))


# ---------- Approach 2: Adjacent-pair Comparison ⭐ ----------
def is_alien_sorted(words: list[str], order: str) -> bool:
    rank = {c: i for i, c in enumerate(order)}
    for a, b in zip(words, words[1:]):
        for x, y in zip(a, b):
            if x != y:
                if rank[x] > rank[y]:  # first differing letter decides
                    return False
                break
        else:  # no difference found in the overlap
            if len(a) > len(b):  # longer word can't precede its prefix
                return False
    return True


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(["hello", "leetcode"], "hlabcdefgijkmnopqrstuvwxyz"),
             (["word", "world", "row"], "worldabcefghijkmnpqstuvxyz"),
             (["apple", "app"], "abcdefghijklmnopqrstuvwxyz"), (["app", "apple"], "abcdefghijklmnopqrstuvwxyz"),
             (["a"], "zyxwvutsrqponmlkjihgfedcba")]
    for w, o in tests:
        print("translate:", str(is_alien_sorted_translate(w, o)).lower())
        print("pairs    :", str(is_alien_sorted(w, o)).lower())
        print("---")

"""
Syntax notes (Python):
- for ... else: the else runs only if the loop finished without `break` (no differing letter).
- zip(a, b) stops at the shorter word, which is exactly the overlap.
- Lists of ranks compare lexicographically, with a prefix ranking first, like strings.
"""
