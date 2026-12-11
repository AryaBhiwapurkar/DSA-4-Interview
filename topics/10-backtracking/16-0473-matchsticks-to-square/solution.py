"""
0473. Matchsticks to Square  |  Medium  |  Backtracking
Link: https://leetcode.com/problems/matchsticks-to-square/

Problem: Use every matchstick exactly once (no breaking) to form a square?

Examples:
  [1,1,2,2,2]                    -> true
  [3,3,3,3,4]                    -> false
  [5,5,5,5,4,4,4,4,3,3,3,3]      -> true   (sides of 12)
  [1,1,1,1]                      -> true
  [1,2,3]                        -> false  (sum not divisible by 4)

Approaches:
  1. Bitmask DP over used sticks    O(n * 2^n) time, O(2^n) space
  2. Bucket backtracking  ⭐        O(4^n) worst, fast with pruning; O(n) space   <- go-to
"""


# ---------- Approach 1: Bitmask DP over Used Sticks ----------
def makesquare_dp(m: list[int]) -> bool:
    n, total = len(m), sum(m)
    if n < 4 or total % 4:
        return False
    side = total // 4
    fill = [-1] * (1 << n)  # fill of the side being built, -1 = unreachable
    fill[0] = 0
    for mask in range(1 << n):
        if fill[mask] < 0:
            continue
        for i in range(n):
            if not mask >> i & 1 and fill[mask] + m[i] <= side:
                fill[mask | 1 << i] = (fill[mask] + m[i]) % side  # full side wraps to 0
    return fill[-1] == 0


# ---------- Approach 2: Bucket Backtracking ⭐ ----------
def makesquare(matchsticks: list[int]) -> bool:
    total = sum(matchsticks)
    if len(matchsticks) < 4 or total % 4:
        return False
    side = total // 4
    m = sorted(matchsticks, reverse=True)  # big sticks first: fail early
    if m[0] > side:
        return False
    sides = [0] * 4

    def place(i: int) -> bool:
        if i == len(m):  # all placed, none overflowed => all sides equal
            return True
        tried = set()  # same fill as an earlier side = same subtree
        for s in range(4):
            if sides[s] + m[i] > side or sides[s] in tried:
                continue
            tried.add(sides[s])
            sides[s] += m[i]
            if place(i + 1):
                return True
            sides[s] -= m[i]
        return False

    return place(0)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[1, 1, 2, 2, 2], [3, 3, 3, 3, 4], [5, 5, 5, 5, 4, 4, 4, 4, 3, 3, 3, 3], [1, 1, 1, 1], [1, 2, 3]]
    for t in tests:
        print("bitmaskDP:", str(makesquare_dp(t)).lower())
        print("buckets  :", str(makesquare(t)).lower())
        print("---")

"""
Syntax notes (Python):
- sorted(a, reverse=True) returns a new descending list.
- A per-level set of tried fills skips interchangeable sides in one membership test.
- not mask >> i & 1 parses as not ((mask >> i) & 1).
- fill[-1] is the entry for the full mask (1 << n) - 1.
"""
