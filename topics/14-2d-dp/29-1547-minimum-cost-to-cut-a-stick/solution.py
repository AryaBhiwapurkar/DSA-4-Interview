"""
1547. Minimum Cost to Cut a Stick  |  Hard  |  2-D Dynamic Programming
Link: https://leetcode.com/problems/minimum-cost-to-cut-a-stick/

Problem: Cut a stick of length n at all given positions in any order; each cut
         costs the current piece's length. Minimise the total.

Examples:
  n=7,  cuts=[1,3,4,5]      -> 16
  n=9,  cuts=[5,6,1,4,2]    -> 22
  n=10, cuts=[5]            -> 10
  n=4,  cuts=[1,2,3]        -> 8

Approaches:
  1. Plain recursion on (left, right)     exponential time, O(m) space
  2. Interval DP on sorted cuts  ⭐       O(m^3) time, O(m^2) space   <- go-to
"""


# ---------- Approach 1: Plain Recursion on (left, right) ----------
def min_cost_recursive(n: int, cuts: list[int]) -> int:
    def cost(lo: int, hi: int) -> int:
        inside = [x for x in cuts if lo < x < hi]
        # each x tried as the first cut in this piece; no cut inside is free
        return min(((hi - lo) + cost(lo, x) + cost(x, hi) for x in inside), default=0)

    return cost(0, n)


# ---------- Approach 2: Interval DP on Sorted Cuts ⭐ ----------
def min_cost(n: int, cuts: list[int]) -> int:
    c = [0] + sorted(cuts) + [n]  # sentinels: the two stick ends
    m = len(c)
    dp = [[0] * m for _ in range(m)]  # dp[i][i+1] = 0: nothing to cut
    for length in range(2, m):
        for i in range(m - length):
            j = i + length
            dp[i][j] = c[j] - c[i] + min(dp[i][k] + dp[k][j] for k in range(i + 1, j))
    return dp[0][m - 1]


# ---------- Driver ----------
if __name__ == "__main__":
    for n, c in [(7, [1, 3, 4, 5]), (9, [5, 6, 1, 4, 2]), (10, [5]), (4, [1, 2, 3])]:
        print("recursive:", min_cost_recursive(n, c))
        print("interval :", min_cost(n, c))
        print("---")

"""
Syntax notes (Python):
- [0] + sorted(cuts) + [n] builds the padded array without mutating the input.
- min(gen, default=0) covers the "no cut inside" base case in one expression.
- Chained comparison lo < x < hi reads like the maths.
"""
