"""
1673. Find the Most Competitive Subsequence  |  Medium  |  Stack
Link: https://leetcode.com/problems/find-the-most-competitive-subsequence/

Problem: Lexicographically smallest subsequence of length k.

Examples:
  [3,5,2,6], k=2               -> [2,6]
  [2,4,3,3,5,4,9,6], k=4       -> [2,3,3,4]
  [1,2,3], k=3                 -> [1,2,3]
  [5,4,3,2,1], k=1             -> [1]

Approaches:
  1. Pick the window minimum k times   O(n*k) time, O(1) extra space
  2. Monotonic stack  ⭐               O(n) time, O(k) space   <- go-to
"""


# ---------- Approach 1: Pick the Window Minimum k Times ----------
def most_competitive_scan(a: list[int], k: int) -> list[int]:
    n, start, res = len(a), 0, []
    for j in range(k):
        window = range(start, n - (k - j) + 1)  # must leave k-j-1 elements after
        best = min(window, key=lambda i: a[i])  # min() keeps the first minimum
        res.append(a[best])
        start = best + 1
    return res


# ---------- Approach 2: Monotonic Stack ⭐ ----------
def most_competitive(nums: list[int], k: int) -> list[int]:
    n, st = len(nums), []
    for i, x in enumerate(nums):
        while st and st[-1] > x and len(st) - 1 + (n - i) >= k:  # still enough left to reach k
            st.pop()
        if len(st) < k:
            st.append(x)
    return st


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([3, 5, 2, 6], 2), ([2, 4, 3, 3, 5, 4, 9, 6], 4), ([1, 2, 3], 3), ([5, 4, 3, 2, 1], 1)]
    for a, k in tests:
        print("scan :", most_competitive_scan(a, k))
        print("stack:", most_competitive(a, k))
        print("---")

"""
Syntax notes (Python):
- min(range(...), key=lambda i: a[i]) returns the index of the first minimum.
- enumerate gives (index, value) pairs for the guard condition.
- A list used as a stack is already the answer in order.
"""
