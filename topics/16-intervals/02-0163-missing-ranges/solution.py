"""
0163. Missing Ranges  |  Easy  |  Intervals  (Premium)
Link: https://leetcode.com/problems/missing-ranges/

Problem: nums is sorted, distinct, inside [lower, upper]. Return the sorted
         ranges [a, b] covering exactly the missing numbers of [lower, upper].

Examples:
  [0,1,3,50,75], 0, 99   -> [[2,2],[4,49],[51,74],[76,99]]
  [-1], -1, -1           -> []
  [], 1, 1               -> [[1,1]]
  [], -3, 3              -> [[-3,3]]
  [5], 0, 10             -> [[0,4],[6,10]]

Approaches:
  1. Check every number in the range   O(upper - lower) time, O(n) space
  2. Gap scan with sentinels  ⭐        O(n) time, O(1) extra   <- go-to
"""


# ---------- Approach 1: Check Every Number in the Range ----------
def find_missing_ranges_brute(nums: list[int], lower: int, upper: int) -> list[list[int]]:
    present = set(nums)
    res: list[list[int]] = []
    for x in range(lower, upper + 1):
        if x in present:
            continue
        if res and res[-1][1] == x - 1:  # extend the current run
            res[-1][1] = x
        else:
            res.append([x, x])
    return res


# ---------- Approach 2: Gap Scan with Sentinels ⭐ ----------
def find_missing_ranges(nums: list[int], lower: int, upper: int) -> list[list[int]]:
    res = []
    prev = lower - 1  # sentinel before the array
    for cur in nums + [upper + 1]:  # sentinel after it
        if cur - prev >= 2:
            res.append([prev + 1, cur - 1])
        prev = cur
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([0, 1, 3, 50, 75], 0, 99), ([-1], -1, -1), ([], 1, 1), ([], -3, 3), ([5], 0, 10)]
    for nums, lo, hi in tests:
        print("brute:", find_missing_ranges_brute(nums, lo, hi))
        print("gaps :", find_missing_ranges(nums, lo, hi))
        print("---")

"""
Syntax notes (Python):
- nums + [upper + 1] appends a sentinel without mutating the input.
- Python ints never overflow, so lower - 1 is always safe.
- res[-1][1] = x extends the last range in place.
"""
