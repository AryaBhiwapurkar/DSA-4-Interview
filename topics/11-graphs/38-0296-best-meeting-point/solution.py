"""
0296. Best Meeting Point  |  Hard  |  Graphs  (Premium)
Link: https://leetcode.com/problems/best-meeting-point/

Problem: 1s are friends' homes. Min total Manhattan distance to one meeting cell.

Examples:
  [[1,0,0,0,1],[0,0,0,0,0],[0,0,1,0,0]]   -> 6
  [[1,1]]                                 -> 1
  [[1,0,1,0,1]]                           -> 4
  [[0,1],[1,0],[0,1]]                     -> 3

Approaches:
  1. Try every cell          O(mn * k) time, O(k) space
  2. Medians per axis  ⭐    O(mn) time, O(k) space   <- go-to
"""


# ---------- Approach 1: Try Every Cell ----------
def min_total_distance_brute(g: list[list[int]]) -> int:
    homes = [(r, c) for r, row in enumerate(g) for c, v in enumerate(row) if v]
    return min(sum(abs(hr - r) + abs(hc - c) for hr, hc in homes)
               for r in range(len(g)) for c in range(len(g[0])))


# ---------- Approach 2: Medians per Axis ⭐ ----------
def spread(a: list[int]) -> int:
    """Sum of |a[i] - median| for sorted a, via outer pairs."""
    return sum(a[-1 - i] - a[i] for i in range(len(a) // 2))


def min_total_distance(grid: list[list[int]]) -> int:
    m, n = len(grid), len(grid[0])
    rows = [r for r in range(m) for c in range(n) if grid[r][c]]  # row-major: sorted
    cols = [c for c in range(n) for r in range(m) if grid[r][c]]  # column-major: sorted
    return spread(rows) + spread(cols)  # axes are independent


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 0, 0, 0, 1], [0, 0, 0, 0, 0], [0, 0, 1, 0, 0]], [[1, 1]], [[1, 0, 1, 0, 1]], [[0, 1], [1, 0], [0, 1]]]
    for g in tests:
        print("brute  :", min_total_distance_brute(g))
        print("medians:", min_total_distance(g))
        print("---")

"""
Syntax notes (Python):
- Loop order inside a comprehension sets the scan order: `for c ... for r ...` is column-major.
- a[-1 - i] indexes from the end, pairing the i-th smallest with the i-th largest.
- min(generator) over a nested generator scans all cells without building a list.
"""
