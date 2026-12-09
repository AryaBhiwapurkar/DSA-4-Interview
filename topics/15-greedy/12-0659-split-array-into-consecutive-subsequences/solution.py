"""
0659. Split Array into Consecutive Subsequences  |  Medium  |  Greedy
Link: https://leetcode.com/problems/split-array-into-consecutive-subsequences/

Problem: Can a sorted array be split into runs of consecutive integers,
         each of length >= 3?

Examples:
  [1,2,3,3,4,5]          -> true
  [1,2,3,3,4,4,5,5]      -> true
  [1,2,3,4,4,5]          -> false
  [1,2,3,4,5,5,6,7]      -> true    (extend-first matters)
  [1,2]                  -> false

Approaches:
  1. Min-heap of run lengths per end value   O(n log n) time, O(n) space
  2. count + tails greedy  ⭐                O(n) time, O(n) space   <- go-to
"""

import heapq
from collections import Counter, defaultdict


# ---------- Approach 1: Min-heap of Run Lengths per End Value ----------
def is_possible_heap(nums: list[int]) -> bool:
    ends: defaultdict[int, list[int]] = defaultdict(list)  # end value -> run lengths
    for x in nums:
        length = 1
        if ends[x - 1]:
            length = heapq.heappop(ends[x - 1]) + 1  # extend the shortest run
        heapq.heappush(ends[x], length)
    return all(h[0] >= 3 for h in ends.values() if h)


# ---------- Approach 2: count + tails Greedy ⭐ ----------
def is_possible(nums: list[int]) -> bool:
    cnt = Counter(nums)
    tails: Counter[int] = Counter()  # tails[v] = runs currently ending at v
    for x in nums:
        if cnt[x] == 0:  # already used by an earlier run
            continue
        cnt[x] -= 1
        if tails[x - 1] > 0:  # extend first: never worse
            tails[x - 1] -= 1
            tails[x] += 1
        elif cnt[x + 1] > 0 and cnt[x + 2] > 0:  # start a full run of 3 now
            cnt[x + 1] -= 1
            cnt[x + 2] -= 1
            tails[x + 2] += 1
        else:
            return False
    return True


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[1, 2, 3, 3, 4, 5], [1, 2, 3, 3, 4, 4, 5, 5], [1, 2, 3, 4, 4, 5], [1, 2, 3, 4, 5, 5, 6, 7], [1, 2]]
    for t in tests:
        print("heap :", str(is_possible_heap(t)).lower())
        print("tails:", str(is_possible(t)).lower())
        print("---")

"""
Syntax notes (Python):
- Counter returns 0 for missing keys (no KeyError), so cnt[x + 2] is safe.
- defaultdict(list) + heapq gives one min-heap per key.
- all(... for h in ... if h) skips empty heaps.
"""
