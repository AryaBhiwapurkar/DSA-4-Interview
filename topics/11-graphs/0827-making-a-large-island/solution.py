"""
0827. Making A Large Island  |  Hard  |  Graphs
Link: https://leetcode.com/problems/making-a-large-island/

Problem: Flip at most one 0 to 1; return the largest possible island.

Examples:
  [[1,0],[0,1]]                 -> 3
  [[1,1],[1,0]]                 -> 4
  [[1,1],[1,1]]                 -> 4
  [[0,0],[0,0]]                 -> 1
  [[1,0,1],[0,0,0],[1,1,0]]     -> 4

Approaches:
  1. Flip each 0 and flood-fill             O(n^4) time, O(n^2) space
  2. Label islands, evaluate each 0  ⭐     O(n^2) time, O(n^2) space   <- go-to
"""

DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


def fill(g: list[list[int]], r: int, c: int, frm: int, label: int) -> int:
    """Iterative flood fill: writes `label` into the island at (r, c); returns its size."""
    n, size, st = len(g), 0, [(r, c)]
    g[r][c] = label
    while st:
        x, y = st.pop()
        size += 1
        for dx, dy in DIRS:
            nx, ny = x + dx, y + dy
            if 0 <= nx < n and 0 <= ny < n and g[nx][ny] == frm:
                g[nx][ny] = label
                st.append((nx, ny))
    return size


# ---------- Approach 1: Flip Each 0 and Flood-fill ----------
def largest_island_brute(grid: list[list[int]]) -> int:
    n, best, any_zero = len(grid), 0, False
    for r in range(n):
        for c in range(n):
            if grid[r][c] == 0:
                any_zero = True
                g = [row[:] for row in grid]  # fresh copy per flip
                g[r][c] = 1
                best = max(best, fill(g, r, c, 1, 2))
    return best if any_zero else n * n


# ---------- Approach 2: Label Islands, Evaluate Each 0 ⭐ ----------
def largest_island(grid: list[list[int]]) -> int:
    g = [row[:] for row in grid]
    n = len(g)
    size = [0, 0]  # ids start at 2 (0 and 1 are cell values)
    for r in range(n):
        for c in range(n):
            if g[r][c] == 1:
                size.append(fill(g, r, c, 1, len(size)))
    best = max(size)  # no zero to flip
    for r in range(n):
        for c in range(n):
            if g[r][c] == 0:
                ids = {g[r + dr][c + dc] for dr, dc in DIRS  # distinct neighbouring islands only
                       if 0 <= r + dr < n and 0 <= c + dc < n and g[r + dr][c + dc] > 1}
                best = max(best, 1 + sum(size[i] for i in ids))
    return best


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 0], [0, 1]], [[1, 1], [1, 0]], [[1, 1], [1, 1]], [[0, 0], [0, 0]], [[1, 0, 1], [0, 0, 0], [1, 1, 0]]]
    for g in tests:
        print("brute:", largest_island_brute(g))
        print("label:", largest_island(g))
        print("---")

"""
Syntax notes (Python):
- A set comprehension over the 4 directions dedupes neighbour labels.
- size.append(fill(..., len(size))): the label equals the index its size will occupy.
- An explicit stack (list.append / pop) avoids RecursionError on large grids.
"""
