"""
0174. Dungeon Game  |  Hard  |  2-D DP
Link: https://leetcode.com/problems/dungeon-game/

Problem: Min starting health so a knight going right/down from top-left to
         bottom-right keeps health >= 1 at every cell.

Examples:
  [[-2,-3,3],[-5,-10,1],[10,30,-5]]   -> 7
  [[0]]                               -> 1
  [[-5]]                              -> 6
  [[100]]                             -> 1
  [[1,-3,3],[0,-2,0],[-3,-3,-3]]      -> 3

Approaches:
  1. Binary search on start health + forward check   O(mn log S) time, O(mn) space
  2. Backward DP, one row  ⭐                         O(mn) time, O(n) space   <- go-to
"""

from math import inf


# ---------- Approach 1: Binary Search + Forward Check ----------
def calculate_minimum_hp_binary(d: list[list[int]]) -> int:
    m, n = len(d), len(d[0])

    def survives(h: int) -> bool:
        best = [[-inf] * n for _ in range(m)]  # max health on arrival, alive
        for r in range(m):
            for c in range(n):
                if r == 0 and c == 0:
                    inc = h
                else:
                    inc = max(best[r - 1][c] if r else -inf, best[r][c - 1] if c else -inf)
                if inc == -inf:  # unreachable alive
                    continue
                if inc + d[r][c] >= 1:
                    best[r][c] = inc + d[r][c]
        return best[m - 1][n - 1] != -inf

    lo, hi = 1, 1
    while not survives(hi):  # grow until feasible
        hi *= 2
    while lo < hi:
        mid = (lo + hi) // 2
        if survives(mid):
            hi = mid
        else:
            lo = mid + 1
    return lo


# ---------- Approach 2: Backward DP, One Row ⭐ ----------
def calculate_minimum_hp(dungeon: list[list[int]]) -> int:
    m, n = len(dungeon), len(dungeon[0])
    need = [inf] * (n + 1)  # need[c] for the row below; need[n] is an off-grid sentinel
    need[n - 1] = 1  # virtual cell under the goal
    for r in range(m - 1, -1, -1):
        for c in range(n - 1, -1, -1):
            nxt = min(need[c], need[c + 1])  # down (old row), right (new row)
            need[c] = max(1, nxt - dungeon[r][c])  # surplus from potions is capped at 1
    return need[0]


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[-2, -3, 3], [-5, -10, 1], [10, 30, -5]], [[0]], [[-5]], [[100]], [[1, -3, 3], [0, -2, 0], [-3, -3, -3]]]
    for g in tests:
        print("binary  :", calculate_minimum_hp_binary(g))
        print("backward:", calculate_minimum_hp(g))
        print("---")

"""
Syntax notes (Python):
- [inf] * (n + 1) is safe (floats are immutable); one extra slot is the right-edge sentinel.
- math.inf minus an int is still inf, so off-grid neighbours never win the min.
- Exponential search (hi *= 2) then binary search finds the smallest feasible start.
"""
