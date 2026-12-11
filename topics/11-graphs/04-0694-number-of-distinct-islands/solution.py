"""
0694. Number of Distinct Islands  |  Medium  |  Graphs  (Premium)
Link: https://leetcode.com/problems/number-of-distinct-islands/

Problem: Count islands with distinct shapes (translation only, no rotation/reflection).

Examples:
  [[1,1,0,0,0],[1,1,0,0,0],[0,0,0,1,1],[0,0,0,1,1]]   -> 1
  [[1,1,0,1,1],[1,0,0,0,0],[0,0,0,0,1],[1,1,0,1,1]]   -> 3
  [[1,0,1],[1,0,1]]                                   -> 1
  [[1,1,0,1,0],[0,1,0,1,1]]                           -> 2   (mirror images differ)
  [[0,0],[0,0]]                                       -> 0

Approaches:
  1. DFS path signature                      O(mn) time, O(mn) space
  2. Relative coordinates in a set  ⭐       O(mn log mn) time, O(mn) space   <- go-to
"""

import sys

sys.setrecursionlimit(10_000)  # recursive signature DFS on up to 50 x 50 cells

DIRS = ((1, 0, "d"), (-1, 0, "u"), (0, 1, "r"), (0, -1, "l"))


# ---------- Approach 1: DFS Path Signature ----------
def num_distinct_islands_signature(grid: list[list[int]]) -> int:
    g = [row[:] for row in grid]
    m, n = len(g), len(g[0])

    def walk(r: int, c: int, sig: list[str]) -> None:
        g[r][c] = 0
        for dr, dc, ch in DIRS:
            nr, nc = r + dr, c + dc
            if 0 <= nr < m and 0 <= nc < n and g[nr][nc] == 1:
                sig.append(ch)
                walk(nr, nc, sig)
        sig.append("b")  # "back" marker keeps different shapes apart

    shapes = set()
    for r in range(m):
        for c in range(n):
            if g[r][c] == 1:
                sig = ["o"]
                walk(r, c, sig)
                shapes.add("".join(sig))
    return len(shapes)


# ---------- Approach 2: Relative Coordinates in a Set ⭐ ----------
def num_distinct_islands(grid: list[list[int]]) -> int:
    g = [row[:] for row in grid]
    m, n = len(g), len(g[0])
    shapes = set()
    for r in range(m):
        for c in range(n):
            if g[r][c] != 1:
                continue
            cells, stack = [], [(r, c)]
            g[r][c] = 0
            while stack:
                x, y = stack.pop()
                cells.append((x - r, y - c))  # offset from the anchor (first in scan order)
                for dr, dc, _ in DIRS:
                    nx, ny = x + dr, y + dc
                    if 0 <= nx < m and 0 <= ny < n and g[nx][ny] == 1:
                        g[nx][ny] = 0
                        stack.append((nx, ny))
            shapes.add(tuple(sorted(cells)))  # sorted tuple is hashable and canonical
    return len(shapes)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 1, 0, 0, 0], [1, 1, 0, 0, 0], [0, 0, 0, 1, 1], [0, 0, 0, 1, 1]],
             [[1, 1, 0, 1, 1], [1, 0, 0, 0, 0], [0, 0, 0, 0, 1], [1, 1, 0, 1, 1]],
             [[1, 0, 1], [1, 0, 1]],
             [[1, 1, 0, 1, 0], [0, 1, 0, 1, 1]],
             [[0, 0], [0, 0]]]
    for g in tests:
        print("signature:", num_distinct_islands_signature(g))
        print("relative :", num_distinct_islands(g))
        print("---")

"""
Syntax notes (Python):
- tuple(sorted(cells)) turns a list of (dr, dc) pairs into a hashable set key.
- [row[:] for row in grid] copies a grid so the caller's input isn't marked.
- Building the signature in a list and "".join-ing once avoids quadratic string concatenation.
"""
