"""
0360. Sort Transformed Array  |  Medium  |  Two Pointers  (Premium)
Link: https://leetcode.com/problems/sort-transformed-array/

Problem: Apply f(x) = ax^2 + bx + c to a sorted array; return the results sorted.

Examples:
  [-4,-2,2,4], a=1,  b=3,  c=5   -> [3,9,15,33]
  [-4,-2,2,4], a=-1, b=3,  c=5   -> [-23,-5,1,7]
  [-1,0,3],    a=0,  b=-2, c=1   -> [-5,1,3]
  [5],         a=2,  b=0,  c=0   -> [50]

Approaches:
  1. Transform and sort                  O(n log n) time, O(n) space
  2. Two pointers from both ends  ⭐     O(n) time, O(n) output   <- go-to
"""


# ---------- Approach 1: Transform and Sort ----------
def sort_transformed_array_sort(nums: list[int], a: int, b: int, c: int) -> list[int]:
    return sorted(a * x * x + b * x + c for x in nums)


# ---------- Approach 2: Two Pointers from Both Ends ⭐ ----------
def sort_transformed_array(nums: list[int], a: int, b: int, c: int) -> list[int]:
    def f(x: int) -> int:
        return a * x * x + b * x + c

    n = len(nums)
    res = [0] * n
    l, r = 0, n - 1
    up = a >= 0  # opens up (or a line): ends hold the largest -> fill from the back
    k, step = (n - 1, -1) if up else (0, 1)  # opens down: ends hold the smallest -> fill from the front
    while l <= r:
        fl, fr = f(nums[l]), f(nums[r])
        if (fl > fr) if up else (fl < fr):
            res[k] = fl
            l += 1
        else:
            res[k] = fr
            r -= 1
        k += step
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([-4, -2, 2, 4], 1, 3, 5), ([-4, -2, 2, 4], -1, 3, 5), ([-1, 0, 3], 0, -2, 1), ([5], 2, 0, 0)]
    for v, a, b, c in tests:
        print("sort  :", sort_transformed_array_sort(v, a, b, c))
        print("twoPtr:", sort_transformed_array(v, a, b, c))
        print("---")

"""
Syntax notes (Python):
- k, step = (n - 1, -1) if up else (0, 1) picks the fill direction in one line.
- A nested def can read the outer a, b, c without passing them in.
- sorted(generator) builds and sorts the list in one call.
"""
