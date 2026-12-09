"""
0867. Transpose Matrix  |  Easy  |  Math & Geometry
Link: https://leetcode.com/problems/transpose-matrix/

Problem: Return the transpose (rows <-> columns) of an m x n matrix.

Examples:
  [[1,2,3],[4,5,6],[7,8,9]]   -> [[1,4,7],[2,5,8],[3,6,9]]
  [[1,2,3],[4,5,6]]           -> [[1,4],[2,5],[3,6]]
  [[5]]                       -> [[5]]
  [[1,2,3]]                   -> [[1],[2],[3]]

Approaches:
  1. Swap in place when square (else build new)   O(mn) time, O(1) extra if square
  2. Build a new n x m matrix  ⭐                  O(mn) time, O(mn) space   <- go-to
"""


# ---------- Approach 1: Swap In Place When Square ----------
def transpose_in_place(matrix: list[list[int]]) -> list[list[int]]:
    n = len(matrix)
    if n != len(matrix[0]):  # shape changes: in place is impossible
        return transpose(matrix)
    a = [row[:] for row in matrix]  # copy so the driver's input stays intact
    for r in range(n):
        for c in range(r + 1, n):  # upper triangle only
            a[r][c], a[c][r] = a[c][r], a[r][c]
    return a


# ---------- Approach 2: Build a New n x m Matrix ⭐ ----------
def transpose(matrix: list[list[int]]) -> list[list[int]]:
    m, n = len(matrix), len(matrix[0])
    return [[matrix[r][c] for r in range(m)] for c in range(n)]  # row c of result = column c of input


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 2, 3], [4, 5, 6], [7, 8, 9]], [[1, 2, 3], [4, 5, 6]], [[5]], [[1, 2, 3]]]
    for g in tests:
        print("inPlace:", transpose_in_place(g))
        print("newGrid:", transpose(g))
        print("---")

"""
Syntax notes (Python):
- [list(col) for col in zip(*matrix)] is the idiomatic one-line transpose.
- a[r][c], a[c][r] = a[c][r], a[r][c] swaps via tuple unpacking.
- [row[:] for row in matrix] is a shallow 2-D copy (each row copied).
"""
