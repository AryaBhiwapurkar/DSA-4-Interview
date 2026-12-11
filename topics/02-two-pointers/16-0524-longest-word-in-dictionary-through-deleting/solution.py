"""
0524. Longest Word in Dictionary through Deleting  |  Medium  |  Two Pointers
Link: https://leetcode.com/problems/longest-word-in-dictionary-through-deleting/

Problem: Longest dictionary word that is a subsequence of s; ties -> smallest; none -> "".

Examples:
  "abpcplea", ["ale","apple","monkey","plea"]   -> "apple"
  "abpcplea", ["a","b","c"]                     -> "a"
  "bab",      ["ba","ab","a","b"]               -> "ab"
  "abc",      ["abd","x"]                       -> ""

Approaches:
  1. Sort, then take the first match     O(n log n * L + n * |s|) time
  2. One pass with a running best  ⭐    O(n * (|s| + L)) time, O(1) extra   <- go-to
"""


def is_subseq(w: str, s: str) -> bool:
    it = iter(s)
    return all(ch in it for ch in w)  # `in` consumes the iterator, so order is enforced


# ---------- Approach 1: Sort, Then Take the First Match ----------
def find_longest_word_sorted(s: str, dictionary: list[str]) -> str:
    for w in sorted(dictionary, key=lambda w: (-len(w), w)):  # longer first, then smaller
        if is_subseq(w, s):
            return w
    return ""


# ---------- Approach 2: One Pass with a Running Best ⭐ ----------
def find_longest_word(s: str, dictionary: list[str]) -> str:
    best = ""
    for w in dictionary:
        better = len(w) > len(best) or (len(w) == len(best) and w < best)
        if better and is_subseq(w, s):  # cheap tie-break first, then the O(|s|) check
            best = w
    return best


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [("abpcplea", ["ale", "apple", "monkey", "plea"]), ("abpcplea", ["a", "b", "c"]),
             ("bab", ["ba", "ab", "a", "b"]), ("abc", ["abd", "x"])]
    for s, d in tests:
        print(f'sorted : "{find_longest_word_sorted(s, d)}"')
        print(f'oneBest: "{find_longest_word(s, d)}"')
        print("---")

"""
Syntax notes (Python):
- it = iter(s); all(ch in it for ch in w) is the idiomatic subsequence check.
- key=lambda w: (-len(w), w) sorts by length descending, then alphabetically.
- f'...' with double quotes inside prints the result in quotes.
"""
