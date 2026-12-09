"""
0037. Sudoku Solver  |  Hard  |  Backtracking
Link: https://leetcode.com/problems/sudoku-solver/

Problem: Fill a 9x9 sudoku in place (unique solution guaranteed).

Examples:
  53..7.... 6..195... .98....6. 8...6...3 4..8.3..1 7...2...6 .6....28. ...419..5 ....8..79
    -> 534678912 672195348 198342567 859761423 426853791 713924856 961537284 287419635 345286179
  the same solution with the main diagonal blanked   -> the same solution
  an already solved board                            -> unchanged

Approaches:
  1. Backtracking, scan to validate   O(9^E * 27) time, O(E) space
  2. Backtracking with bitmasks  ⭐   O(9^E) worst time, O(E) space   <- go-to
"""

Board = list[list[str]]


# ---------- Approach 1: Backtracking, Scan to Validate ----------
def solve_sudoku_scan(b: Board) -> None:
    def ok(r: int, c: int, d: str) -> bool:
        for i in range(9):
            if b[r][i] == d or b[i][c] == d:
                return False
            if b[r // 3 * 3 + i // 3][c // 3 * 3 + i % 3] == d:  # i-th cell of the box
                return False
        return True

    def solve() -> bool:
        for r in range(9):
            for c in range(9):
                if b[r][c] != ".":
                    continue
                for d in "123456789":
                    if ok(r, c, d):
                        b[r][c] = d
                        if solve():
                            return True
                        b[r][c] = "."
                return False  # no digit fits this cell
        return True  # no empty cell left

    solve()


# ---------- Approach 2: Backtracking with Bitmasks ⭐ ----------
def solve_sudoku(board: Board) -> None:
    rows, cols, boxes = [0] * 9, [0] * 9, [0] * 9  # bit d set = digit d used
    empties = []

    def flip(r: int, c: int, d: int) -> None:  # toggles digit d in all three masks
        rows[r] ^= 1 << d
        cols[c] ^= 1 << d
        boxes[r // 3 * 3 + c // 3] ^= 1 << d

    for r in range(9):
        for c in range(9):
            if board[r][c] == ".":
                empties.append((r, c))
            else:
                flip(r, c, int(board[r][c]))

    def dfs(i: int) -> bool:
        if i == len(empties):
            return True
        r, c = empties[i]
        used = rows[r] | cols[c] | boxes[r // 3 * 3 + c // 3]
        for d in range(1, 10):
            if used >> d & 1:
                continue
            flip(r, c, d)
            board[r][c] = str(d)
            if dfs(i + 1):  # stop at the first (unique) solution
                return True
            flip(r, c, d)  # undo
            board[r][c] = "."
        return False

    dfs(0)


# ---------- Driver ----------
def parse(rows: list[str]) -> Board:
    return [list(s) for s in rows]


def fmt(b: Board) -> str:
    return " ".join("".join(row) for row in b) + " "


if __name__ == "__main__":
    puzzle = ["53..7....", "6..195...", ".98....6.", "8...6...3", "4..8.3..1",
              "7...2...6", ".6....28.", "...419..5", "....8..79"]
    solved = ["534678912", "672195348", "198342567", "859761423", "426853791",
              "713924856", "961537284", "287419635", "345286179"]
    diag = [row[:i] + "." + row[i + 1 :] for i, row in enumerate(solved)]
    for t in [puzzle, diag, solved]:
        a, b = parse(t), parse(t)
        solve_sudoku_scan(a)
        solve_sudoku(b)
        print("scan:", fmt(a))
        print("mask:", fmt(b))
        print("---")

"""
Syntax notes (Python):
- Mutate board[r][c] in place; never rebind `board` inside the function.
- r // 3 * 3 + c // 3 is the box index (// and * share precedence, left to right).
- [list(s) for s in rows] turns strings into mutable rows of chars.
- s[:i] + "." + s[i + 1:] replaces one character of an immutable string.
"""
