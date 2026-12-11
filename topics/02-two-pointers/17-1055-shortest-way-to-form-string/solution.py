"""
1055. Shortest Way to Form String  |  Medium  |  Two Pointers  (Premium)
Link: https://leetcode.com/problems/shortest-way-to-form-string/

Problem: Fewest subsequences of source concatenating to target (-1 if impossible).

Examples:
  "abc", "abcbc"   -> 2
  "abc", "acdbc"   -> -1
  "xyz", "xzyxz"   -> 3
  "abc", "abc"     -> 1
  "a",   "aaaa"    -> 4

Approaches:
  1. Greedy passes  ⭐            O(|source| * |target|) time, O(1) space   <- go-to
  2. Next-occurrence table        O(26 |source| + |target|) time, O(26 |source|) space
"""


# ---------- Approach 1: Greedy Passes ⭐ ----------
def shortest_way(source: str, target: str) -> int:
    passes, j = 0, 0
    while j < len(target):
        before = j
        for c in source:
            if j < len(target) and c == target[j]:  # take every match greedily
                j += 1
        if j == before:  # no progress: target[j] not in source
            return -1
        passes += 1
    return passes


# ---------- Approach 2: Next-occurrence Table ----------
def shortest_way_table(source: str, target: str) -> int:
    n = len(source)
    nxt = [[-1] * 26 for _ in range(n + 1)]
    for i in range(n - 1, -1, -1):  # nxt[i][c] = first index >= i holding c
        nxt[i] = nxt[i + 1][:]
        nxt[i][ord(source[i]) - 97] = i
    passes, i = 1, 0
    for ch in target:
        c = ord(ch) - 97
        if nxt[0][c] == -1:  # letter absent from source
            return -1
        if nxt[i][c] == -1:  # start a new pass
            passes, i = passes + 1, 0
        i = nxt[i][c] + 1
    return passes


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [("abc", "abcbc"), ("abc", "acdbc"), ("xyz", "xzyxz"), ("abc", "abc"), ("a", "aaaa")]
    for s, t in tests:
        print("greedy:", shortest_way(s, t))
        print("table :", shortest_way_table(s, t))
        print("---")

"""
Syntax notes (Python):
- nxt[i + 1][:] copies a row; plain assignment would alias the same list.
- ord(ch) - 97 maps 'a'..'z' to 0..25.
- range(n - 1, -1, -1) walks indices backwards down to 0.
"""
