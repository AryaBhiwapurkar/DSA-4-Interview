"""
0642. Design Search Autocomplete System  |  Hard  |  Tries  (Premium)
Link: https://leetcode.com/problems/design-search-autocomplete-system/

Problem: input(c): for a normal char, return the top 3 historical sentences
         with the typed prefix (count desc, then ASCII); for '#', store the
         typed sentence (+1 count), reset, return [].

Examples (operation replay):
  ["i love you","island","iroman","i love leetcode"], [5,3,2,2]; input i, ' ', a, #
    -> [null,["i love you","island","i love leetcode"],["i love you","i love leetcode"],[],[]]
  ["ab","ac"], [2,2]; input a, #, a
    -> [null,["ab","ac"],[],["ab","ac","a"]]
  ["abc"], [1]; input a, b, c, #, a, b
    -> [null,["abc"],["abc"],["abc"],[],["abc"],["abc"]]

Approaches:
  1. Hash map + scan                      O(N*L + N log N) per keystroke
  2. Trie + cursor + per-node counts  ⭐  O(S log S) per keystroke, O(L) per '#'   <- go-to
"""

from collections import defaultdict


def top3(counts: dict[str, int]) -> list[str]:
    return [s for _, s in sorted((-c, s) for s, c in counts.items())[:3]]  # count desc, text asc


# ---------- Approach 1: Hash Map + Scan ----------
class AutocompleteSystemScan:
    def __init__(self, sentences: list[str], times: list[int]) -> None:
        self.cnt: dict[str, int] = defaultdict(int)
        for s, t in zip(sentences, times):
            self.cnt[s] += t
        self.typed = ""

    def input(self, c: str) -> list[str]:
        if c == "#":
            self.cnt[self.typed] += 1
            self.typed = ""
            return []
        self.typed += c
        return top3({s: k for s, k in self.cnt.items() if s.startswith(self.typed)})


# ---------- Approach 2: Trie + Cursor + Per-node Counts ⭐ ----------
class Node:
    def __init__(self) -> None:
        self.next: dict[str, Node] = {}
        self.counts: dict[str, int] = defaultdict(int)  # every sentence passing through


class AutocompleteSystem:
    def __init__(self, sentences: list[str], times: list[int]) -> None:
        self.root = Node()
        self.cur: Node | None = self.root  # node of the typed prefix; None = dead
        self.typed = ""
        for s, t in zip(sentences, times):
            self._add(s, t)

    def _add(self, s: str, k: int) -> None:
        n = self.root
        for c in s:
            n = n.next.setdefault(c, Node())
            n.counts[s] += k

    def input(self, c: str) -> list[str]:
        if c == "#":
            self._add(self.typed, 1)
            self.typed, self.cur = "", self.root
            return []
        self.typed += c
        if self.cur:
            self.cur = self.cur.next.get(c)  # once dead, stays dead
        return top3(self.cur.counts) if self.cur else []


# ---------- Driver ----------
def replay(cls, sentences: list[str], times: list[int], keys: str) -> str:
    sys = cls(sentences, times)
    parts = ["null"] + ["[" + ",".join(f'"{s}"' for s in sys.input(c)) + "]" for c in keys]
    return "[" + ",".join(parts) + "]"


if __name__ == "__main__":
    tests = [(["i love you", "island", "iroman", "i love leetcode"], [5, 3, 2, 2], "i a#"),
             (["ab", "ac"], [2, 2], "a#a"), (["abc"], [1], "abc#ab")]
    for s, t, k in tests:
        print("scan:", replay(AutocompleteSystemScan, s, t, k))
        print("trie:", replay(AutocompleteSystem, s, t, k))
        print("---")

"""
Syntax notes (Python):
- sorted((-c, s) ...) orders by count desc, then text asc, using tuple comparison.
- dict.setdefault(c, Node()) creates the child only if missing (Node() is still built each call).
- Node | None (3.10+) types a pointer that can go dead.
"""
