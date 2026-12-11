"""
1568. Minimum Number of Days to Disconnect Island  |  Hard  |  Advanced Graphs
Link: https://leetcode.com/problems/minimum-number-of-days-to-disconnect-island/

Problem: Each day turn one land cell to water. Min days until the grid does
         not have exactly one island (4-directional).

Examples:
  [[0,1,1,0],[0,1,1,0],[0,0,0,0]]                        -> 2
  [[1,1]]                                                -> 2
  [[1]]                                                  -> 1
  [[0,0]]                                                -> 0
  [[1,0,1]]                                              -> 0
  [[1,1,1]]                                              -> 1
  [[1,1,1],[1,0,1],[1,1,1]]                              -> 2
  [[1,1,0,1,1],[1,1,1,1,1],[1,1,0,1,1],[1,1,0,1,1]]      -> 1

Approaches:
  1. Try removing each land cell  ⭐     O((mn)^2) time, O(mn) space   <- go-to
  2. Articulation points (Tarjan)       O(mn) time, O(mn) space
"""

import sys

sys.setrecursionlimit(10_000)  # Tarjan DFS can go 900 cells deep
DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


def count_islands(g: list[list[int]]) -> int:
    m, n = len(g), len(g[0])
    seen, count = set(), 0
    for r in range(m):
        for c in range(n):
            if g[r][c] and (r, c) not in seen:
                count += 1
                seen.add((r, c))
                stack = [(r, c)]  # iterative flood fill
                while stack:
                    x, y = stack.pop()
                    for dx, dy in DIRS:
                        nx, ny = x + dx, y + dy
                        if 0 <= nx < m and 0 <= ny < n and g[nx][ny] and (nx, ny) not in seen:
                            seen.add((nx, ny))
                            stack.append((nx, ny))
    return count


# ---------- Approach 1: Try Removing Each Land Cell ⭐ ----------
def min_days(grid: list[list[int]]) -> int:
    g = [row[:] for row in grid]  # work on a copy
    if count_islands(g) != 1:
        return 0
    for r, row in enumerate(g):
        for c, v in enumerate(row):
            if v:
                g[r][c] = 0
                broken = count_islands(g) != 1
                g[r][c] = 1  # restore
                if broken:
                    return 1
    return 2  # the answer is never more than 2


# ---------- Approach 2: Articulation Points (Tarjan) ----------
def min_days_tarjan(g: list[list[int]]) -> int:
    if count_islands(g) != 1:
        return 0
    m, n = len(g), len(g[0])
    land = [(r, c) for r in range(m) for c in range(n) if g[r][c]]
    if len(land) == 1:  # removing it leaves zero islands
        return 1
    disc, low = {}, {}
    cut = False

    def dfs(u: tuple[int, int], parent: tuple[int, int] | None) -> None:
        nonlocal cut
        disc[u] = low[u] = len(disc)
        children = 0
        for dx, dy in DIRS:
            v = (u[0] + dx, u[1] + dy)
            if not (0 <= v[0] < m and 0 <= v[1] < n and g[v[0]][v[1]]) or v == parent:
                continue
            if v not in disc:
                children += 1
                dfs(v, u)
                low[u] = min(low[u], low[v])
                if parent is not None and low[v] >= disc[u]:  # v's subtree can't bypass u
                    cut = True
            else:
                low[u] = min(low[u], disc[v])  # back edge
        if parent is None and children > 1:  # root rule
            cut = True

    dfs(land[0], None)
    return 1 if cut else 2


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[0, 1, 1, 0], [0, 1, 1, 0], [0, 0, 0, 0]], [[1, 1]], [[1]], [[0, 0]], [[1, 0, 1]], [[1, 1, 1]],
             [[1, 1, 1], [1, 0, 1], [1, 1, 1]], [[1, 1, 0, 1, 1], [1, 1, 1, 1, 1], [1, 1, 0, 1, 1], [1, 1, 0, 1, 1]]]
    for g in tests:
        print("tryEach:", min_days(g))
        print("tarjan :", min_days_tarjan(g))
        print("---")

"""
Syntax notes (Python):
- [row[:] for row in grid] copies a 2-D list one level deep (rows are new lists).
- disc[u] = low[u] = len(disc) uses the dict size as the DFS clock (len is read before the insert).
- `nonlocal cut` lets the nested DFS set a flag in the enclosing function.
"""
