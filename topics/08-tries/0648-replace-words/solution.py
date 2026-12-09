"""
0648. Replace Words  |  Medium  |  Tries
Link: https://leetcode.com/problems/replace-words/

Problem: Replace each word of a sentence by its shortest prefix that is in
         the dictionary of roots (words without a root stay unchanged).

Examples:
  ["cat","bat","rat"], "the cattle was rattled by the battery"  -> "the cat was rat by the bat"
  ["a","b","c"], "aadsfasf absbs bbab cadsfafs"                 -> "a a b c"
  ["a","aa","aaa"], "aaaa aa"                                   -> "a a"
  ["cat"], "ca cat"                                             -> "ca cat"

Approaches:
  1. Hash set of roots, test each prefix   O(sum L * min(L, R)) time, O(D) space
  2. Trie  ⭐                              O(D + S) time, O(D) space   <- go-to
"""


# ---------- Approach 1: Hash Set of Roots, Test Each Prefix ----------
def replace_words_set(dictionary: list[str], sentence: str) -> str:
    roots = set(dictionary)
    max_len = max(map(len, dictionary))
    out = []
    for w in sentence.split():
        rep = w
        for k in range(1, min(len(w), max_len) + 1):  # shortest first
            if w[:k] in roots:
                rep = w[:k]
                break
        out.append(rep)
    return " ".join(out)


# ---------- Approach 2: Trie ⭐ ----------
END = "$"  # key marking "a root ends here"


def replace_words(dictionary: list[str], sentence: str) -> str:
    root: dict = {}
    for r in dictionary:
        n = root
        for c in r:
            n = n.setdefault(c, {})
        n[END] = True
    out = []
    for w in sentence.split():
        n, rep = root, w
        for i, c in enumerate(w):
            if c not in n:  # no root matches: keep the word
                break
            n = n[c]
            if END in n:  # first mark = shortest root
                rep = w[: i + 1]
                break
        out.append(rep)
    return " ".join(out)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [
        (["cat", "bat", "rat"], "the cattle was rattled by the battery"),
        (["a", "b", "c"], "aadsfasf absbs bbab cadsfafs"),
        (["a", "aa", "aaa"], "aaaa aa"),
        (["cat"], "ca cat"),
    ]
    for d, s in tests:
        print("set :", replace_words_set(d, s))
        print("trie:", replace_words(d, s))
        print("---")

"""
Syntax notes (Python):
- Nested dicts make a quick trie: n = n.setdefault(c, {}); a sentinel key marks word ends.
- " ".join(list) builds the sentence in O(total length).
- max(map(len, words)) gives the longest root length.
"""
