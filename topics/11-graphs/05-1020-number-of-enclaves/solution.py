"""
1020. Number of Enclaves  |  Medium  |  Graphs
Link: https://leetcode.com/problems/number-of-enclaves/

Problem: Count land cells that cannot reach the grid border through land.

Examples:
  [[0,0,0,0],[1,0,1,0],[0,1,1,0],[0,0,0,0]]   -> 3
  [[0,1,1,0],[0,0,1,0],[0,0,1,0],[0,0,0,0]]   -> 0
  [[1,1,1],[1,0,1],[1,1,1]]                   -> 0
  [[0,0,0],[0,1,0],[0,0,0]]                   -> 1

Approaches:
  1. Flood each island, check border   O(mn) time, O(mn) space
  2. Flood from the border  ⭐         O(mn) time, O(mn) space   <- go-to
"""

DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


# ---------- Approach 1: Flood Each Island, Check Border ----------
def num_enclaves_per_island(grid: list[list[int]]) -> int:
    g = [row[:] for row in grid]
    m, n, total = len(g), len(g[0]), 0
    for r in range(m):
        for c in range(n):
            if g[r][c] != 1:
                continue
            size, touches, st = 0, False, [(r, c)]
            g[r][c] = 2  # visited
            while st:
                x, y = st.pop()
                size += 1
                touches |= x in (0, m - 1) or y in (0, n - 1)
                for dx, dy in DIRS:
                    nx, ny = x + dx, y + dy
                    if 0 <= nx < m and 0 <= ny < n and g[nx][ny] == 1:
                        g[nx][ny] = 2
                        st.append((nx, ny))
            if not touches:
                total += size
    return total


# ---------- Approach 2: Flood from the Border ⭐ ----------
def num_enclaves(grid: list[list[int]]) -> int:
    g = [row[:] for row in grid]
    m, n = len(g), len(g[0])
    st = [(r, c) for r in range(m) for c in range(n) if (r in (0, m - 1) or c in (0, n - 1)) and g[r][c] == 1]
    for r, c in st:
        g[r][c] = 0  # border land escapes: sink it
    while st:  # sink everything connected to the border
        x, y = st.pop()
        for dx, dy in DIRS:
            nx, ny = x + dx, y + dy
            if 0 <= nx < m and 0 <= ny < n and g[nx][ny] == 1:
                g[nx][ny] = 0
                st.append((nx, ny))
    return sum(map(sum, g))


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[0, 0, 0, 0], [1, 0, 1, 0], [0, 1, 1, 0], [0, 0, 0, 0]],
             [[0, 1, 1, 0], [0, 0, 1, 0], [0, 0, 1, 0], [0, 0, 0, 0]],
             [[1, 1, 1], [1, 0, 1], [1, 1, 1]], [[0, 0, 0], [0, 1, 0], [0, 0, 0]]]
    for g in tests:
        print("perIsland:", num_enclaves_per_island(g))
        print("border   :", num_enclaves(g))
        print("---")

"""
Syntax notes (Python):
- x in (0, m - 1) is a compact "first or last row" test.
- touches |= cond accumulates a boolean flag.
- sum(map(sum, g)) totals a 2-D list of 0/1.
"""
