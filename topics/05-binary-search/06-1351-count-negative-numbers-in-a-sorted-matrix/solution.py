"""
1351. Count Negative Numbers in a Sorted Matrix  |  Easy  |  Binary Search
Link: https://leetcode.com/problems/count-negative-numbers-in-a-sorted-matrix/

Problem: Rows and columns are non-increasing. Count the negative cells.

Examples:
  [[4,3,2,-1],[3,2,1,-1],[1,1,-1,-2],[-1,-1,-2,-3]]   -> 8
  [[3,2],[1,0]]                                       -> 0
  [[-1]]                                              -> 1
  [[5,1,0],[-5,-5,-5]]                                -> 3
  [[3,-1],[-1,-2]]                                    -> 3

Approaches:
  1. Brute force                O(m*n) time, O(1) space
  2. Binary search per row      O(m log n) time, O(1) space
  3. Staircase walk  ⭐         O(m + n) time, O(1) space   <- go-to
"""


# ---------- Approach 1: Brute Force ----------
def count_negatives_brute(g: list[list[int]]) -> int:
    return sum(v < 0 for row in g for v in row)


# ---------- Approach 2: Binary Search per Row ----------
def count_negatives_binary(g: list[list[int]]) -> int:
    n, cnt = len(g[0]), 0
    for row in g:
        lo, hi = 0, n  # first index with row[i] < 0, or n
        while lo < hi:
            mid = (lo + hi) // 2
            if row[mid] < 0:
                hi = mid
            else:
                lo = mid + 1
        cnt += n - lo
    return cnt


# ---------- Approach 3: Staircase Walk ⭐ ----------
def count_negatives(grid: list[list[int]]) -> int:
    n = len(grid[0])
    c, cnt = n, 0  # c = first negative column so far
    for row in grid:
        while c > 0 and row[c - 1] < 0:  # boundary only moves left going down
            c -= 1
        cnt += n - c
    return cnt


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[4, 3, 2, -1], [3, 2, 1, -1], [1, 1, -1, -2], [-1, -1, -2, -3]],
             [[3, 2], [1, 0]], [[-1]], [[5, 1, 0], [-5, -5, -5]], [[3, -1], [-1, -2]]]
    for g in tests:
        print("brute    :", count_negatives_brute(g))
        print("binary   :", count_negatives_binary(g))
        print("staircase:", count_negatives(g))
        print("---")

"""
Syntax notes (Python):
- sum(v < 0 for ...) counts booleans, since True == 1.
- A key-less bisect needs reversed order here; a hand-written loop is clearer for descending rows.
- The pointer c persists across rows, which keeps the walk O(m + n).
"""
