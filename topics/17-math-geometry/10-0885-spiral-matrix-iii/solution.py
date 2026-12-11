"""
0885. Spiral Matrix III  |  Medium  |  Math & Geometry
Link: https://leetcode.com/problems/spiral-matrix-iii/

Problem: From (rStart, cStart) facing east, walk a clockwise outward spiral
         (it may leave the grid). Return grid cells in first-visit order.

Examples:
  1, 4, 0, 0   -> [[0,0],[0,1],[0,2],[0,3]]
  5, 6, 1, 4   -> [[1,4],[1,5],[2,5],[2,4],[2,3],[1,3],[0,3],[0,4],[0,5],[3,5],[3,4],[3,3],[3,2],[2,2],
                   [1,2],[0,2],[4,5],[4,4],[4,3],[4,2],[4,1],[3,1],[2,1],[1,1],[0,1],[4,0],[3,0],[2,0],[1,0],[0,0]]
  1, 1, 0, 0   -> [[0,0]]
  2, 2, 0, 0   -> [[0,0],[0,1],[1,1],[1,0]]
  3, 1, 2, 0   -> [[2,0],[1,0],[0,0]]

Approaches:
  1. Sort cells by spiral position   O(RC log RC) time, O(RC) space
  2. Walk the spiral  ⭐              O(max(R,C)^2) time, O(1) extra   <- go-to
"""


# ---------- Approach 1: Sort Cells by Spiral Position ----------
def spiral_key(r: int, c: int) -> int:
    """Position of offset (r, c) in the walk. Ring d starts at (-(d-1), d)."""
    d = max(abs(r), abs(c))
    if d == 0:
        return 0
    base = 1 + 4 * d * (d - 1)  # cells in rings 0..d-1 = (2d-1)^2
    if c == d and r > -d:  # right side
        off = r + d - 1
    elif r == d:  # bottom
        off = 2 * d - 1 + (d - c)
    elif c == -d:  # left side
        off = 4 * d - 1 + (d - r)
    else:  # top
        off = 6 * d - 1 + (c + d)
    return base + off


def spiral_matrix_iii_sort(rows: int, cols: int, r_start: int, c_start: int) -> list[list[int]]:
    cells = [[r, c] for r in range(rows) for c in range(cols)]
    return sorted(cells, key=lambda p: spiral_key(p[0] - r_start, p[1] - c_start))


# ---------- Approach 2: Walk the Spiral ⭐ ----------
def spiral_matrix_iii(rows: int, cols: int, r_start: int, c_start: int) -> list[list[int]]:
    dirs = ((0, 1), (1, 0), (0, -1), (-1, 0))  # E, S, W, N
    res = [[r_start, c_start]]
    r, c, d, length = r_start, c_start, 0, 1
    while len(res) < rows * cols:
        for _ in range(2):  # two runs per length: 1,1,2,2,3,3,...
            dr, dc = dirs[d]
            for _ in range(length):
                r, c = r + dr, c + dc
                if 0 <= r < rows and 0 <= c < cols:  # keep in-grid cells only
                    res.append([r, c])
            d = (d + 1) % 4
        length += 1
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(1, 4, 0, 0), (5, 6, 1, 4), (1, 1, 0, 0), (2, 2, 0, 0), (3, 1, 2, 0)]
    for t in tests:
        print("sort:", spiral_matrix_iii_sort(*t))
        print("walk:", spiral_matrix_iii(*t))
        print("---")

"""
Syntax notes (Python):
- sorted(cells, key=lambda p: ...) orders by a computed key without a comparator.
- dirs as a tuple of (dr, dc) pairs plus d = (d + 1) % 4 turns right.
- spiral_matrix_iii(*t) unpacks a tuple into positional arguments.
"""
