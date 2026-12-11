"""
0442. Find All Duplicates in an Array  |  Medium  |  Arrays & Hashing
Link: https://leetcode.com/problems/find-all-duplicates-in-an-array/

Problem: Values are in 1..n, each appears once or twice. Return the values
         that appear twice (O(n) time, O(1) extra space). Printed sorted.

Examples:
  [4,3,2,7,8,2,3,1]  -> [2,3]
  [1,1,2]            -> [1]
  [1]                -> []
  [1,1,2,2]          -> [1,2]
  [3,1,2]            -> []

Approaches:
  1. Hash set             O(n) time, O(n) space
  2. Sign marking  ⭐     O(n) time, O(1) extra space   <- go-to
"""


# ---------- Approach 1: Hash Set ----------
def find_duplicates_set(nums: list[int]) -> list[int]:
    seen, res = set(), []
    for v in nums:
        if v in seen:
            res.append(v)
        seen.add(v)
    return res


# ---------- Approach 2: Sign Marking ⭐ ----------
def find_duplicates(nums: list[int]) -> list[int]:
    nums = nums[:]  # keep the caller's list intact
    res = []
    for x in nums:
        v = abs(x)  # an earlier step may have negated it
        if nums[v - 1] < 0:
            res.append(v)  # slot already marked: second sighting
        else:
            nums[v - 1] = -nums[v - 1]
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[4, 3, 2, 7, 8, 2, 3, 1], [1, 1, 2], [1], [1, 1, 2, 2], [3, 1, 2]]
    for nums in tests:
        print("set :", sorted(find_duplicates_set(nums)))
        print("sign:", sorted(find_duplicates(nums)))
        print("---")

"""
Syntax notes (Python):
- nums[:] makes a shallow copy so in-place marking doesn't leak to the caller.
- abs(x) undoes the sign mark when reading a value.
- sorted(list) returns a new sorted list for order-independent printing.
"""
