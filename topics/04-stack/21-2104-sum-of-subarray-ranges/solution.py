"""
2104. Sum of Subarray Ranges  |  Medium  |  Stack
Link: https://leetcode.com/problems/sum-of-subarray-ranges/

Problem: Sum over all subarrays of (max - min).

Examples:
  [1,2,3]          -> 4
  [1,3,3]          -> 4
  [4,-2,-3,4,1]    -> 59
  [5]              -> 0
  [2,2,2]          -> 0

Approaches:
  1. Running min/max per start           O(n^2) time, O(1) space
  2. Monotonic-stack contribution  ⭐    O(n) time, O(n) space   <- go-to
"""

from math import inf


# ---------- Approach 1: Running Min/Max per Start ----------
def sub_array_ranges_brute(a: list[int]) -> int:
    total = 0
    for i in range(len(a)):
        lo = hi = a[i]
        for j in range(i, len(a)):
            lo, hi = min(lo, a[j]), max(hi, a[j])
            total += hi - lo
    return total


# ---------- Approach 2: Monotonic-Stack Contribution ⭐ ----------
def sum_of_mins(a: list[int]) -> int:  # LC 907 without the modulo
    total, st = 0, []  # st holds indices, values increasing
    n = len(a)
    for i in range(n + 1):
        cur = a[i] if i < n else -inf  # sentinel flushes the stack
        while st and a[st[-1]] >= cur:  # >= here, < on the left: ties counted once
            j = st.pop()
            left = j - (st[-1] if st else -1)
            total += a[j] * left * (i - j)
        st.append(i)
    return total


def sub_array_ranges(nums: list[int]) -> int:
    return -sum_of_mins([-v for v in nums]) - sum_of_mins(nums)  # sum of max = -(sum of min of negated)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[1, 2, 3], [1, 3, 3], [4, -2, -3, 4, 1], [5], [2, 2, 2]]
    for t in tests:
        print("brute:", sub_array_ranges_brute(t))
        print("stack:", sub_array_ranges(t))
        print("---")

"""
Syntax notes (Python):
- math.inf / -inf compare with ints, so -inf works as a flush sentinel.
- `lo = hi = a[i]` initialises both trackers in one line.
- Python ints never overflow, so no widening is needed.
"""
