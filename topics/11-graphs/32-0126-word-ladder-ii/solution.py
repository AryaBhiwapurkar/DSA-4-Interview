"""
0126. Word Ladder II  |  Hard  |  Graphs
Link: https://leetcode.com/problems/word-ladder-ii/

Problem: All shortest one-letter-change sequences from beginWord to endWord,
         every intermediate word in the list. [] if none.

Examples (paths printed sorted):
  "hit" -> "cog", [hot,dot,dog,lot,log,cog]  -> [[hit,hot,dot,dog,cog],[hit,hot,lot,log,cog]]
  "hit" -> "cog", [hot,dot,dog,lot,log]      -> []
  "a"   -> "c",   [a,b,c]                    -> [[a,c]]
  "red" -> "tax", [ted,tex,red,tax,tad,den,rex,pee]
       -> [[red,rex,tex,tax],[red,ted,tad,tax],[red,ted,tex,tax]]

Approaches:
  1. BFS of whole paths                       O(N*L*26*P) time, O(P*L) space
  2. Level BFS + parents map + backtrack  ⭐  O(N*L*26 + output) time, O(N*L) space   <- go-to
"""

from collections import defaultdict
from string import ascii_lowercase


def neighbours(w: str):
    for i in range(len(w)):
        for c in ascii_lowercase:
            if c != w[i]:
                yield w[:i] + c + w[i + 1:]


# ---------- Approach 1: BFS of Whole Paths ----------
def find_ladders_paths(begin_word: str, end_word: str, word_list: list[str]) -> list[list[str]]:
    words = set(word_list)
    if end_word not in words:
        return []
    words.discard(begin_word)
    level, res = [[begin_word]], []
    while level and not res:
        used, nxt = set(), []
        for path in level:
            for w in neighbours(path[-1]):
                if w in words:
                    (res if w == end_word else nxt).append(path + [w])
                    used.add(w)
        words -= used  # remove only after the whole level
        level = nxt
    return sorted(res)


# ---------- Approach 2: Level BFS + Parents Map + Backtrack ⭐ ----------
def find_ladders(begin_word: str, end_word: str, word_list: list[str]) -> list[list[str]]:
    words = set(word_list)
    if end_word not in words:
        return []
    parents: defaultdict[str, list[str]] = defaultdict(list)
    level, found = {begin_word}, False
    while level and not found:
        words -= level  # this level is settled; next level stays open
        nxt = set()
        for word in level:
            for w in neighbours(word):
                if w in words:
                    parents[w].append(word)  # may collect several parents
                    nxt.add(w)
                    found |= w == end_word
        level = nxt
    if not found:
        return []
    res, path = [], [end_word]

    def dfs(w: str) -> None:
        if w == begin_word:
            res.append(path[::-1])  # path was built end -> begin
            return
        for p in parents[w]:
            path.append(p)
            dfs(p)
            path.pop()

    dfs(end_word)
    return sorted(res)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [("hit", "cog", ["hot", "dot", "dog", "lot", "log", "cog"]),
             ("hit", "cog", ["hot", "dot", "dog", "lot", "log"]),
             ("a", "c", ["a", "b", "c"]),
             ("red", "tax", ["ted", "tex", "red", "tax", "tad", "den", "rex", "pee"])]
    for b, e, ws in tests:
        print("paths  :", find_ladders_paths(b, e, ws))
        print("parents:", find_ladders(b, e, ws))
        print("---")

"""
Syntax notes (Python):
- A generator (yield) produces neighbour words lazily, shared by both approaches.
- words -= level removes a whole set at once (in-place set difference).
- (res if cond else nxt).append(x) picks the target list inline.
- path[::-1] returns a reversed copy.
"""
