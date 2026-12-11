"""
1493. Longest Subarray of 1's After Deleting One Element  |  Medium  |  Sliding Window
Link: https://leetcode.com/problems/longest-subarray-of-1s-after-deleting-one-element/

Problem: Delete exactly one element; longest run of 1s left (0 if none).

Examples:
  [1,1,0,1]               -> 3
  [0,1,1,1,0,1,1,0,1]     -> 5
  [1,1,1]                 -> 2
  [0,0,0]                 -> 0
  [1]                     -> 0

Approaches:
  1. Try every deletion                O(n^2) time, O(1) space
  2. Window with at most one zero  ⭐  O(n) time, O(1) space   <- go-to
"""


# ---------- Approach 1: Try Every Deletion ----------
def longest_subarray_brute(nums: list[int]) -> int:
    best = 0
    for d in range(len(nums)):
        run = 0
        for i, x in enumerate(nums):
            if i == d:  # skip the deleted element
                continue
            run = run + 1 if x else 0
            best = max(best, run)
    return best


# ---------- Approach 2: Window with at Most One Zero ⭐ ----------
def longest_subarray(nums: list[int]) -> int:
    l = zeros = best = 0
    for r, x in enumerate(nums):
        zeros += x == 0
        while zeros > 1:
            zeros -= nums[l] == 0
            l += 1
        best = max(best, r - l)  # window length - 1 (the deleted element)
    return best


# ---------- Driver ----------
if __name__ == "__main__":
    for v in [[1, 1, 0, 1], [0, 1, 1, 1, 0, 1, 1, 0, 1], [1, 1, 1], [0, 0, 0], [1]]:
        print("brute :", longest_subarray_brute(v))
        print("window:", longest_subarray(v))
        print("---")

"""
Syntax notes (Python):
- `zeros += x == 0` adds a bool (True == 1, False == 0).
- `l = zeros = best = 0` initialises three counters at once.
- `run + 1 if x else 0` is the conditional expression form of if/else.
"""
