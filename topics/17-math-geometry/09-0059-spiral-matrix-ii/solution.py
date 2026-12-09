"""
0059. Spiral Matrix II  |  Medium  |  Math & Geometry
Link: https://leetcode.com/problems/spiral-matrix-ii/

Problem: Build an n x n matrix holding 1..n^2 in clockwise spiral order.

Examples:
  n = 3   -> [[1,2,3],[8,9,4],[7,6,5]]
  n = 1   -> [[1]]
  n = 4   -> [[1,2,3,4],[12,13,14,5],[11,16,15,6],[10,9,8,7]]
  n = 2   -> [[1,2],[4,3]]

Approaches:
  1. Direction vector, turn when blocked   O(n^2) time, O(1) extra
  2. Four shrinking bounds  ⭐             O(n^2) time, O(1) extra   <- go-to
"""


# ---------- Approach 1: Direction Vector, Turn When Blocked ----------
def generate_matrix_turn(n: int) -> list[list[int]]:
    m = [[0] * n for _ in range(n)]
    dirs = ((0, 1), (1, 0), (0, -1), (-1, 0))  # right, down, left, up
    r = c = d = 0
    for v in range(1, n * n + 1):
        m[r][c] = v
        nr, nc = r + dirs[d][0], c + dirs[d][1]
        if not (0 <= nr < n and 0 <= nc < n) or m[nr][nc]:  # blocked: turn clockwise
            d = (d + 1) % 4
            nr, nc = r + dirs[d][0], c + dirs[d][1]
        r, c = nr, nc
    return m


# ---------- Approach 2: Four Shrinking Bounds ⭐ ----------
def generate_matrix(n: int) -> list[list[int]]:
    m = [[0] * n for _ in range(n)]
    top, bottom, left, right, v = 0, n - 1, 0, n - 1, 1
    while v <= n * n:
        for c in range(left, right + 1):
            m[top][c] = v
            v += 1
        top += 1
        for r in range(top, bottom + 1):
            m[r][right] = v
            v += 1
        right -= 1
        for c in range(right, left - 1, -1):  # square: no extra guard needed
            m[bottom][c] = v
            v += 1
        bottom -= 1
        for r in range(bottom, top - 1, -1):
            m[r][left] = v
            v += 1
        left += 1
    return m


# ---------- Driver ----------
if __name__ == "__main__":
    for n in (3, 1, 4, 2):
        print("turn  :", generate_matrix_turn(n))
        print("bounds:", generate_matrix(n))
        print("---")

"""
Syntax notes (Python):
- [[0] * n for _ in range(n)] makes independent rows ([[0] * n] * n would alias them).
- range(right, left - 1, -1) walks backwards inclusive of left.
- r = c = d = 0 chains assignment of immutable ints safely.
"""
