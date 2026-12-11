"""
0773. Sliding Puzzle  |  Hard  |  Graphs
Link: https://leetcode.com/problems/sliding-puzzle/

Problem: 2x3 board with tiles 1-5 and blank 0; min swaps of the blank with an
         adjacent tile to reach [[1,2,3],[4,5,0]], or -1.

Examples:
  [[1,2,3],[4,0,5]]   -> 1
  [[1,2,3],[5,4,0]]   -> -1
  [[4,1,2],[5,0,3]]   -> 5
  [[1,2,3],[4,5,0]]   -> 0
  [[3,2,4],[1,5,0]]   -> 14

Approaches:
  1. BFS on string states  ⭐          O(6! * 6) time, O(6!) space   <- go-to
  2. A* with Manhattan heuristic       O(6! log 6!) time, O(6!) space
"""

import heapq
from collections import deque

GOAL = "123450"
ADJ = ((1, 3), (0, 2, 4), (1, 5), (0, 4), (1, 3, 5), (2, 4))  # index -> neighbours


def encode(board: list[list[int]]) -> str:
    return "".join(str(v) for row in board for v in row)


def moves(s: str):
    z = s.index("0")
    for nb in ADJ[z]:
        t = list(s)
        t[z], t[nb] = t[nb], t[z]  # slide that tile into the blank
        yield "".join(t)


# ---------- Approach 1: BFS on String States ⭐ ----------
def sliding_puzzle(board: list[list[int]]) -> int:
    start = encode(board)
    seen, q = {start}, deque([(start, 0)])
    while q:
        s, d = q.popleft()
        if s == GOAL:
            return d
        for t in moves(s):
            if t not in seen:
                seen.add(t)
                q.append((t, d + 1))
    return -1  # goal unreachable (odd permutation)


# ---------- Approach 2: A* with Manhattan Heuristic ----------
def manhattan(s: str) -> int:
    h = 0
    for i, ch in enumerate(s):
        if ch != "0":
            g = int(ch) - 1  # goal index of this tile
            h += abs(i // 3 - g // 3) + abs(i % 3 - g % 3)
    return h


def sliding_puzzle_astar(board: list[list[int]]) -> int:
    start = encode(board)
    best = {start: 0}
    pq = [(manhattan(start), 0, start)]  # (f, g, state)
    while pq:
        _, g, s = heapq.heappop(pq)
        if s == GOAL:  # admissible heuristic: first pop is optimal
            return g
        if g > best[s]:  # stale entry
            continue
        for t in moves(s):
            if g + 1 < best.get(t, float("inf")):
                best[t] = g + 1
                heapq.heappush(pq, (g + 1 + manhattan(t), g + 1, t))
    return -1


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 2, 3], [4, 0, 5]], [[1, 2, 3], [5, 4, 0]], [[4, 1, 2], [5, 0, 3]], [[1, 2, 3], [4, 5, 0]], [[3, 2, 4], [1, 5, 0]]]
    for b in tests:
        print("bfs  :", sliding_puzzle(b))
        print("astar:", sliding_puzzle_astar(b))
        print("---")

"""
Syntax notes (Python):
- Strings are immutable: convert to a list, swap, then "".join back.
- best.get(t, float("inf")) treats unseen states as infinitely far.
- heapq orders (f, g, state) tuples element-wise, so ties on f break on g.
"""
