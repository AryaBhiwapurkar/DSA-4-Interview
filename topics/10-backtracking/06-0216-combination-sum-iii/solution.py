"""
0216. Combination Sum III  |  Medium  |  Backtracking
Link: https://leetcode.com/problems/combination-sum-iii/

Problem: All sets of k distinct digits 1..9 that sum to n.

Examples:
  k=3, n=7    -> [[1,2,4]]
  k=3, n=9    -> [[1,2,6],[1,3,5],[2,3,4]]
  k=4, n=1    -> []
  k=9, n=45   -> [[1,2,3,4,5,6,7,8,9]]
  k=2, n=18   -> []

Approaches:
  1. Bitmask over all 512 subsets      O(2^9 * 9) time, O(1) extra
  2. Backtracking with pruning  ⭐     O(C(9,k) * k) time, O(k) space   <- go-to
"""


# ---------- Approach 1: Bitmask Over All 512 Subsets ----------
def combination_sum3_mask(k: int, n: int) -> list[list[int]]:
    res = []
    for mask in range(1 << 9):
        if mask.bit_count() != k:
            continue
        combo = [d + 1 for d in range(9) if mask >> d & 1]
        if sum(combo) == n:
            res.append(combo)
    return sorted(res)  # same order as backtracking


# ---------- Approach 2: Backtracking with Pruning ⭐ ----------
def combination_sum3(k: int, n: int) -> list[list[int]]:
    res, path = [], []

    def bt(start: int, remaining: int) -> None:
        if len(path) == k:
            if remaining == 0:
                res.append(path[:])
            return
        for d in range(start, 10):
            if d > remaining:  # digits only grow from here
                break
            path.append(d)
            bt(d + 1, remaining - d)  # d + 1: each digit at most once
            path.pop()

    bt(1, n)
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    for k, n in [(3, 7), (3, 9), (4, 1), (9, 45), (2, 18)]:
        print("mask:", combination_sum3_mask(k, n))
        print("bt  :", combination_sum3(k, n))
        print("---")

"""
Syntax notes (Python):
- int.bit_count() (3.10+) is popcount; older: bin(mask).count("1").
- mask >> d & 1 tests bit d (shift binds tighter than &).
- sorted(list_of_lists) orders lexicographically.
"""
