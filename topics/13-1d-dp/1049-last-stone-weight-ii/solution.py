"""
1049. Last Stone Weight II  |  Medium  |  1-D Dynamic Programming
Link: https://leetcode.com/problems/last-stone-weight-ii/

Problem: Smash pairs (y - x remains); smallest possible final weight.
         Equivalent to splitting stones into two groups with minimum difference.

Examples:
  [2,7,4,1,8,1]        -> 1
  [31,26,33,21,40]     -> 5
  [1]                  -> 1
  [5,5]                -> 0
  [1,2,4]              -> 1

Approaches:
  1. Set of reachable sums         O(n * S) time, O(S) space
  2. Boolean knapsack array  ⭐    O(n * S) time, O(S) space   <- go-to
"""


# ---------- Approach 1: Set of Reachable Sums ----------
def last_stone_weight_ii_set(stones: list[int]) -> int:
    total = sum(stones)
    sums = {0}
    for x in stones:
        sums |= {s + x for s in sums}  # right side is built before the union
    return total - 2 * max(s for s in sums if s <= total // 2)


# ---------- Approach 2: Boolean Knapsack Array ⭐ ----------
def last_stone_weight_ii(stones: list[int]) -> int:
    total = sum(stones)
    half = total // 2
    can = [True] + [False] * half
    for x in stones:
        for s in range(half, x - 1, -1):  # downward: each stone used at most once
            can[s] = can[s] or can[s - x]
    best = next(s for s in range(half, -1, -1) if can[s])  # closest group to total / 2
    return total - 2 * best


# ---------- Driver ----------
if __name__ == "__main__":
    for t in [[2, 7, 4, 1, 8, 1], [31, 26, 33, 21, 40], [1], [5, 5], [1, 2, 4]]:
        print("set     :", last_stone_weight_ii_set(t))
        print("knapsack:", last_stone_weight_ii(t))
        print("---")

"""
Syntax notes (Python):
- sums |= {s + x for s in sums}: the comprehension is evaluated first, so no "set changed size" error.
- range(half, x - 1, -1) walks downward and includes x.
- next(generator) returns the first match; can[0] is always True so it never raises.
"""
