"""
0752. Open the Lock  |  Medium  |  Graphs
Link: https://leetcode.com/problems/open-the-lock/

Problem: Fewest single-wheel turns from "0000" to target, avoiding deadends; -1 if impossible.

Examples:
  ["0201","0101","0102","1212","2002"], "0202"                            -> 6
  ["8888"], "0009"                                                        -> 1
  ["8887","8889","8878","8898","8788","8988","7888","9888"], "8888"       -> -1
  ["0000"], "8888"                                                        -> -1
  [], "0000"                                                              -> 0

Approaches:
  1. BFS  ⭐                 O(10^4 * 8 * 4) time, O(10^4) space   <- go-to
  2. Bidirectional BFS       same worst case, far fewer states in practice
"""

from collections import deque


def neighbours(s: str) -> list[str]:
    out = []
    for i in range(4):
        d = int(s[i])
        for nd in ((d + 1) % 10, (d + 9) % 10):  # +1 and -1 with wraparound
            out.append(s[:i] + str(nd) + s[i + 1 :])
    return out


# ---------- Approach 1: BFS ⭐ ----------
def open_lock(deadends: list[str], target: str) -> int:
    seen = set(deadends)  # deadends count as visited
    if "0000" in seen:
        return -1
    seen.add("0000")
    q, depth = deque(["0000"]), 0
    while q:
        for _ in range(len(q)):  # one BFS level
            s = q.popleft()
            if s == target:
                return depth
            for t in neighbours(s):
                if t not in seen:
                    seen.add(t)
                    q.append(t)
        depth += 1
    return -1


# ---------- Approach 2: Bidirectional BFS ----------
def open_lock_bidirectional(deadends: list[str], target: str) -> int:
    dead = set(deadends)
    if "0000" in dead or target in dead:
        return -1
    if target == "0000":
        return 0
    a, b, seen, depth = {"0000"}, {target}, {"0000", target}, 0
    while a and b:
        depth += 1
        if len(a) > len(b):  # always expand the smaller frontier
            a, b = b, a
        nxt = set()
        for s in a:
            for t in neighbours(s):
                if t in b:  # frontiers meet
                    return depth
                if t not in dead and t not in seen:
                    seen.add(t)
                    nxt.add(t)
        a = nxt
    return -1


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(["0201", "0101", "0102", "1212", "2002"], "0202"), (["8888"], "0009"),
             (["8887", "8889", "8878", "8898", "8788", "8988", "7888", "9888"], "8888"),
             (["0000"], "8888"), ([], "0000")]
    for dead, target in tests:
        print("bfs :", open_lock(dead, target))
        print("bi  :", open_lock_bidirectional(dead, target))
        print("---")

"""
Syntax notes (Python):
- s[:i] + str(nd) + s[i + 1:] replaces one character of an immutable string.
- for _ in range(len(q)) snapshots the level size before children are appended.
- a, b = b, a swaps the frontiers without a temp variable.
"""
