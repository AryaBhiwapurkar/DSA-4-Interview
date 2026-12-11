"""
0047. Permutations II  |  Medium  |  Backtracking
Link: https://leetcode.com/problems/permutations-ii/

Problem: All distinct permutations of numbers that may contain duplicates.
         (Printed in lexicographic order.)

Examples:
  [1,1,2]   -> [[1,1,2],[1,2,1],[2,1,1]]
  [1,2,3]   -> [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
  [2,2,2]   -> [[2,2,2]]
  [1]       -> [[1]]

Approaches:
  1. All permutations + set          O(n * n!) time, O(n * n!) space
  2. Sort + used[] + skip rule  ⭐   O(n * n!) time, O(n) extra   <- go-to
"""

from itertools import permutations


# ---------- Approach 1: All Permutations + Set ----------
def permute_unique_set(nums: list[int]) -> list[list[int]]:
    return [list(p) for p in sorted(set(permutations(nums)))]


# ---------- Approach 2: Sort + used[] + Skip Rule ⭐ ----------
def permute_unique(nums: list[int]) -> list[list[int]]:
    nums = sorted(nums)  # equal values must be adjacent
    used, path, res = [False] * len(nums), [], []

    def bt() -> None:
        if len(path) == len(nums):
            res.append(path[:])
            return
        for i in range(len(nums)):
            if used[i]:
                continue
            if i > 0 and nums[i] == nums[i - 1] and not used[i - 1]:  # equal values in order only
                continue
            used[i] = True
            path.append(nums[i])
            bt()
            path.pop()
            used[i] = False

    bt()
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    for v in [[1, 1, 2], [1, 2, 3], [2, 2, 2], [1]]:
        print("set :", permute_unique_set(v))
        print("skip:", permute_unique(v))
        print("---")

"""
Syntax notes (Python):
- itertools.permutations yields tuples by position, so duplicates appear; set() removes them.
- res.append(path[:]) stores a snapshot; appending `path` would alias the mutable list.
- sorted(nums) leaves the caller's list untouched.
"""
