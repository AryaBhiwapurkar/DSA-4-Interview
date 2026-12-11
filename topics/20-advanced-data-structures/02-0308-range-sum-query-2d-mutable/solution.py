"""
0308. Range Sum Query 2D - Mutable  |  Hard  |  Advanced Data Structures  (Premium)
Link: https://leetcode.com/problems/range-sum-query-2d-mutable/

Problem: Support update(r, c, val) (set a cell) and sumRegion(r1, c1, r2, c2)
         (inclusive rectangle sum), interleaved.

Examples (operation replay):
  [[3,0,1,4,2],[5,6,3,2,1],[1,2,0,1,5],[4,1,0,1,7],[1,0,3,0,5]]
    sumRegion(2,1,4,3), update(3,2,2), sumRegion(2,1,4,3)        -> [null,8,null,10]
  [[1,2],[3,4]]
    sumRegion(0,0,1,1), update(1,0,0), sumRegion(1,0,1,1), sumRegion(0,1,1,1)
                                                                  -> [null,10,null,4,6]
  [[1]]  sumRegion(0,0,0,0), update(0,0,-5), sumRegion(0,0,0,0)   -> [null,1,null,-5]

Approaches:
  1. Plain matrix                O(1) update, O(mn) query
  2. Row prefix sums             O(n) update, O(m) query
  3. 2-D Fenwick tree  ⭐        O(log m * log n) both   <- go-to
"""

from itertools import accumulate


# ---------- Approach 1: Plain Matrix ----------
class NumMatrixPlain:
    def __init__(self, matrix: list[list[int]]) -> None:
        self.a = [row[:] for row in matrix]

    def update(self, r: int, c: int, v: int) -> None:
        self.a[r][c] = v

    def sumRegion(self, r1: int, c1: int, r2: int, c2: int) -> int:
        return sum(sum(self.a[r][c1:c2 + 1]) for r in range(r1, r2 + 1))


# ---------- Approach 2: Row Prefix Sums ----------
class NumMatrixRows:
    def __init__(self, matrix: list[list[int]]) -> None:
        self.a = [row[:] for row in matrix]
        self.pre = [list(accumulate(row, initial=0)) for row in matrix]  # pre[r][c+1] = sum a[r][..c]

    def update(self, r: int, c: int, v: int) -> None:
        d, self.a[r][c] = v - self.a[r][c], v
        for k in range(c + 1, len(self.pre[r])):  # rest of one row
            self.pre[r][k] += d

    def sumRegion(self, r1: int, c1: int, r2: int, c2: int) -> int:
        return sum(self.pre[r][c2 + 1] - self.pre[r][c1] for r in range(r1, r2 + 1))


# ---------- Approach 3: 2-D Fenwick Tree ⭐ ----------
class NumMatrix:
    def __init__(self, matrix: list[list[int]]) -> None:
        self.m, self.n = len(matrix), len(matrix[0])
        self.a = [[0] * self.n for _ in range(self.m)]
        self.bit = [[0] * (self.n + 1) for _ in range(self.m + 1)]  # 1-indexed
        for r in range(self.m):
            for c in range(self.n):
                self.update(r, c, matrix[r][c])

    def _add(self, r: int, c: int, d: int) -> None:
        i = r + 1
        while i <= self.m:
            j = c + 1
            while j <= self.n:
                self.bit[i][j] += d
                j += j & -j
            i += i & -i

    def _prefix(self, r: int, c: int) -> int:
        """Sum of (0,0)..(r,c); 0 if r or c is -1."""
        s, i = 0, r + 1
        while i > 0:
            j = c + 1
            while j > 0:
                s += self.bit[i][j]
                j -= j & -j
            i -= i & -i
        return s

    def update(self, row: int, col: int, val: int) -> None:
        self._add(row, col, val - self.a[row][col])  # update sets, so push the delta
        self.a[row][col] = val

    def sumRegion(self, r1: int, c1: int, r2: int, c2: int) -> int:
        p = self._prefix
        return p(r2, c2) - p(r1 - 1, c2) - p(r2, c1 - 1) + p(r1 - 1, c1 - 1)


# ---------- Driver ----------
def replay(cls, grid: list[list[int]], ops: list[tuple[str, list[int]]]) -> str:
    obj, out = cls(grid), ["null"]
    for kind, args in ops:
        if kind == "u":
            obj.update(*args)
            out.append("null")
        else:
            out.append(str(obj.sumRegion(*args)))
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    tests = [([[3, 0, 1, 4, 2], [5, 6, 3, 2, 1], [1, 2, 0, 1, 5], [4, 1, 0, 1, 7], [1, 0, 3, 0, 5]],
              [("s", [2, 1, 4, 3]), ("u", [3, 2, 2]), ("s", [2, 1, 4, 3])]),
             ([[1, 2], [3, 4]], [("s", [0, 0, 1, 1]), ("u", [1, 0, 0]), ("s", [1, 0, 1, 1]), ("s", [0, 1, 1, 1])]),
             ([[1]], [("s", [0, 0, 0, 0]), ("u", [0, 0, -5]), ("s", [0, 0, 0, 0])])]
    for g, ops in tests:
        print("plain  :", replay(NumMatrixPlain, g, ops))
        print("rows   :", replay(NumMatrixRows, g, ops))
        print("fenwick:", replay(NumMatrix, g, ops))
        print("---")

"""
Syntax notes (Python):
- accumulate(row, initial=0) builds a prefix array with a leading 0 in one call.
- d, self.a[r][c] = v - self.a[r][c], v evaluates the right side first, so d uses the old value.
- obj.update(*args) unpacks a list into positional arguments for the replay.
"""
