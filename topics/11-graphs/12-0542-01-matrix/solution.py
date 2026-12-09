"""
0542. 01 Matrix  |  Medium  |  Graphs
Link: https://leetcode.com/problems/01-matrix/

Problem: For each cell, the 4-directional distance to the nearest 0.

Examples:
  [[0,0,0],[0,1,0],[0,0,0]]   -> [[0,0,0],[0,1,0],[0,0,0]]
  [[0,0,0],[0,1,0],[1,1,1]]   -> [[0,0,0],[0,1,0],[1,2,1]]
  [[1,1,1],[1,1,1],[1,1,0]]   -> [[4,3,2],[3,2,1],[2,1,0]]
  [[0]]                       -> [[0]]

Approaches:
  1. BFS from each 1             O((mn)^2) time, O(mn) space
  2. Multi-source BFS  ⭐        O(mn) time, O(mn) space   <- go-to
  3. Two-pass DP                 O(mn) time, O(1) extra
"""

from collections import deque

DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


# ---------- Approach 1: BFS from Each 1 ----------
def update_matrix_brute(mat: list[list[int]]) -> list[list[int]]:
    m, n = len(mat), len(mat[0])
    res = [[0] * n for _ in range(m)]
    for r in range(m):
        for c in range(n):
            if mat[r][c] == 0:
                continue
            seen, q = {(r, c)}, deque([(r, c, 0)])
            while q:
                x, y, d = q.popleft()
                if mat[x][y] == 0:  # first 0 reached is nearest
                    res[r][c] = d
                    break
                for dx, dy in DIRS:
                    nx, ny = x + dx, y + dy
                    if 0 <= nx < m and 0 <= ny < n and (nx, ny) not in seen:
                        seen.add((nx, ny))
                        q.append((nx, ny, d + 1))
    return res


# ---------- Approach 2: Multi-source BFS ⭐ ----------
def update_matrix(mat: list[list[int]]) -> list[list[int]]:
    m, n = len(mat), len(mat[0])
    dist = [[-1] * n for _ in range(m)]  # -1 = not reached yet (0 is a real distance)
    q = deque()
    for r in range(m):
        for c in range(n):
            if mat[r][c] == 0:  # every zero is a source
                dist[r][c] = 0
                q.append((r, c))
    while q:
        r, c = q.popleft()
        for dr, dc in DIRS:
            nr, nc = r + dr, c + dc
            if 0 <= nr < m and 0 <= nc < n and dist[nr][nc] == -1:
                dist[nr][nc] = dist[r][c] + 1  # first assignment is the shortest
                q.append((nr, nc))
    return dist


# ---------- Approach 3: Two-pass DP ----------
def update_matrix_dp(mat: list[list[int]]) -> list[list[int]]:
    m, n = len(mat), len(mat[0])
    d = [row[:] for row in mat]
    inf = m + n
    for r in range(m):
        for c in range(n):
            if d[r][c]:
                d[r][c] = min(inf, d[r - 1][c] + 1 if r else inf, d[r][c - 1] + 1 if c else inf)
    for r in range(m - 1, -1, -1):
        for c in range(n - 1, -1, -1):
            if r < m - 1:
                d[r][c] = min(d[r][c], d[r + 1][c] + 1)
            if c < n - 1:
                d[r][c] = min(d[r][c], d[r][c + 1] + 1)
    return d


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[0, 0, 0], [0, 1, 0], [0, 0, 0]], [[0, 0, 0], [0, 1, 0], [1, 1, 1]],
             [[1, 1, 1], [1, 1, 1], [1, 1, 0]], [[0]]]
    for g in tests:
        print("brute:", update_matrix_brute(g))
        print("bfs  :", update_matrix(g))
        print("dp   :", update_matrix_dp(g))
        print("---")

"""
Syntax notes (Python):
- [[-1] * n for _ in range(m)] makes independent rows.
- deque.popleft() is O(1); list.pop(0) would be O(n).
- `x if cond else inf` inside min() guards the first row / column.
"""
