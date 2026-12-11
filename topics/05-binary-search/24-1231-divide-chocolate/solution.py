"""
1231. Divide Chocolate  |  Hard  |  Binary Search  (Premium)
Link: https://leetcode.com/problems/divide-chocolate/

Problem: Cut the row into k + 1 consecutive pieces; you get the smallest
         piece. Maximise its total sweetness.

Examples:
  [1,2,3,4,5,6,7,8,9], k=5     -> 6
  [5,6,7,8,9,1,2,3,4], k=8     -> 1
  [1,2,2,1,2,2,1,2,2], k=2     -> 5
  [5], k=0                     -> 5
  [1,1,1], k=2                 -> 1

Approaches:
  1. Try every value                O(n * S/k) time, O(1) space
  2. Binary search + greedy  ⭐     O(n log(S/k)) time, O(1) space   <- go-to
"""


def can_give(a: list[int], k: int, x: int) -> bool:
    """Greedy: cut as soon as the current piece reaches x; count completed pieces."""
    cur = pieces = 0
    for v in a:
        cur += v
        if cur >= x:
            pieces, cur = pieces + 1, 0
    return pieces >= k + 1  # extra pieces merge without hurting the minimum


# ---------- Approach 1: Try Every Value ----------
def maximize_sweetness_linear(a: list[int], k: int) -> int:
    x = 1
    while can_give(a, k, x + 1):
        x += 1
    return x


# ---------- Approach 2: Binary Search + Greedy ⭐ ----------
def maximize_sweetness(sweetness: list[int], k: int) -> int:
    lo, hi = 1, sum(sweetness) // (k + 1)
    while lo < hi:
        mid = (lo + hi + 1) // 2  # upper midpoint: we move lo = mid
        if can_give(sweetness, k, mid):
            lo = mid
        else:
            hi = mid - 1
    return lo


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([1, 2, 3, 4, 5, 6, 7, 8, 9], 5), ([5, 6, 7, 8, 9, 1, 2, 3, 4], 8),
             ([1, 2, 2, 1, 2, 2, 1, 2, 2], 2), ([5], 0), ([1, 1, 1], 2)]
    for a, k in tests:
        print("linear:", maximize_sweetness_linear(a, k))
        print("binary:", maximize_sweetness(a, k))
        print("---")

"""
Syntax notes (Python):
- cur = pieces = 0 binds both names to 0 (safe for immutable ints).
- (lo + hi + 1) // 2 is the upper midpoint; with lo = mid a lower midpoint would loop forever.
- pieces, cur = pieces + 1, 0 updates both counters in one statement.
"""
