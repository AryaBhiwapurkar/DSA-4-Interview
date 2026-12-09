"""
1296. Divide Array in Sets of K Consecutive Numbers  |  Medium  |  Greedy
Link: https://leetcode.com/problems/divide-array-in-sets-of-k-consecutive-numbers/

Problem: Can nums be split into groups of exactly k consecutive numbers?

Examples:
  [1,2,3,3,4,4,5,6], k=4                  -> true
  [3,2,1,2,3,4,3,4,5,9,10,11], k=3        -> true
  [1,2,3,4], k=3                          -> false
  [1,1,2,2,3,3], k=3                      -> true
  [1,2,4,5,6,7], k=3                      -> false

Approaches:
  1. Sorted counts  ⭐     O(n log n) time, O(n) space   <- go-to
  2. Run-start trick       O(n * k) worst time, no sort, O(n) space
"""

from collections import Counter


# ---------- Approach 1: Sorted Counts ⭐ ----------
def is_possible_divide(nums: list[int], k: int) -> bool:
    if len(nums) % k:
        return False
    cnt = Counter(nums)
    for x in sorted(cnt):
        c = cnt[x]
        if c == 0:
            continue
        for v in range(x, x + k):
            if cnt[v] < c:
                return False
            cnt[v] -= c  # smallest value must start c groups
    return True


# ---------- Approach 2: Run-start Trick ----------
def is_possible_divide_run_start(nums: list[int], k: int) -> bool:
    if len(nums) % k:
        return False
    cnt = Counter(nums)
    for x in nums:
        s = x
        while cnt[s - 1] > 0:  # walk back to the run start
            s -= 1
        while s <= x:  # start groups from the run start up to x
            c = cnt[s]
            if c:
                for v in range(s, s + k):
                    if cnt[v] < c:
                        return False
                    cnt[v] -= c
            s += 1
    return True


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([1, 2, 3, 3, 4, 4, 5, 6], 4), ([3, 2, 1, 2, 3, 4, 3, 4, 5, 9, 10, 11], 3), ([1, 2, 3, 4], 3),
             ([1, 1, 2, 2, 3, 3], 3), ([1, 2, 4, 5, 6, 7], 3)]
    for nums, k in tests:
        print("sorted  :", str(is_possible_divide(nums, k)).lower())
        print("runStart:", str(is_possible_divide_run_start(nums, k)).lower())
        print("---")

"""
Syntax notes (Python):
- sorted(counter) returns the distinct keys in increasing order.
- c = cnt[x] copies an int, so cnt[x] dropping to 0 doesn't change c.
- Counter lookups of missing keys return 0 (they don't insert, unlike defaultdict).
"""
