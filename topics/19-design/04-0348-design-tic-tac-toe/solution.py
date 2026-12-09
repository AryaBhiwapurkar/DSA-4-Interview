"""
0348. Design Tic-Tac-Toe  |  Medium  |  Design  (Premium)
Link: https://leetcode.com/problems/design-tic-tac-toe/

Problem: n x n board; move(row, col, player) returns 0, or the winner (1/2)
         once a row, column or main diagonal is full of that player's marks.
         Moves are always valid and stop after a win.

Examples:
  n=3: (0,0,1) (0,2,2) (2,2,1) (1,1,2) (2,0,1) (1,0,2) (2,1,1)
    -> [null,0,0,0,0,0,0,1]
  n=2: (0,1,1) (1,1,2) (1,0,1)                          (anti-diagonal win)
    -> [null,0,0,1]
  n=3: (0,0,2) (0,1,1) (1,1,2) (0,2,1) (2,2,2)          (player 2, main diagonal)
    -> [null,0,0,0,0,2]

Approaches:
  1. Store the board, check lines   O(n) per move, O(n^2) space
  2. Line counters  ⭐               O(1) per move, O(n) space   <- go-to
"""


# ---------- Approach 1: Store the Board, Check Lines ----------
class TicTacToeBoard:
    def __init__(self, n: int) -> None:
        self.n = n
        self.g = [[0] * n for _ in range(n)]

    def move(self, r: int, c: int, p: int) -> int:
        n, g = self.n, self.g
        g[r][c] = p
        win = (all(g[r][j] == p for j in range(n)) or all(g[i][c] == p for i in range(n))
               or (r == c and all(g[i][i] == p for i in range(n)))
               or (r + c == n - 1 and all(g[i][n - 1 - i] == p for i in range(n))))
        return p if win else 0


# ---------- Approach 2: Line Counters ⭐ ----------
class TicTacToe:
    def __init__(self, n: int) -> None:
        self.n = n
        self.rows, self.cols = [0] * n, [0] * n
        self.diag = self.anti = 0

    def move(self, row: int, col: int, player: int) -> int:
        d = 1 if player == 1 else -1  # sign encodes the owner
        n = self.n
        self.rows[row] += d
        self.cols[col] += d
        if row == col:
            self.diag += d
        if row + col == n - 1:  # separate if: the centre is on both
            self.anti += d
        if n in (abs(self.rows[row]), abs(self.cols[col]), abs(self.diag), abs(self.anti)):
            return player
        return 0


# ---------- Driver ----------
def run(cls: type, n: int, moves: list[tuple[int, int, int]]) -> str:
    t = cls(n)  # first op is the constructor
    return "[" + ",".join(["null"] + [str(t.move(*m)) for m in moves]) + "]"


if __name__ == "__main__":
    tests = [
        (3, [(0, 0, 1), (0, 2, 2), (2, 2, 1), (1, 1, 2), (2, 0, 1), (1, 0, 2), (2, 1, 1)]),
        (2, [(0, 1, 1), (1, 1, 2), (1, 0, 1)]),
        (3, [(0, 0, 2), (0, 1, 1), (1, 1, 2), (0, 2, 1), (2, 2, 2)]),
    ]
    for n, moves in tests:
        print("board   :", run(TicTacToeBoard, n, moves))
        print("counters:", run(TicTacToe, n, moves))
        print("---")

"""
Syntax notes (Python):
- all(gen) short-circuits on the first cell that isn't the player's.
- n in (a, b, c, d) checks several values at once.
- t.move(*m) unpacks a (r, c, p) tuple into three arguments.
"""
