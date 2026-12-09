"""
0480. Sliding Window Median  |  Hard  |  Heap / Priority Queue
Link: https://leetcode.com/problems/sliding-window-median/

Problem: Median of every window of k consecutive elements (mean of the two
         middles for even k).

Examples:
  [1,3,-1,-3,5,3,6,7], k=3          -> [1.00000,-1.00000,-1.00000,3.00000,5.00000,6.00000]
  [1,2,3,4,2,3,1,4,2], k=3          -> [2.00000,3.00000,3.00000,3.00000,2.00000,3.00000,2.00000]
  [2147483647,2147483647], k=2      -> [2147483647.00000]
  [1,4,2,3], k=4                    -> [2.50000]
  [1,1,1,1], k=2                    -> [1.00000,1.00000,1.00000]
  [5,2], k=1                        -> [5.00000,2.00000]

Approaches:
  1. Sorted window, binary search insert/erase   O(n*k) time, O(k) space
  2. Two heaps + lazy deletion  ⭐               O(n log n) time, O(n) space   <- go-to
"""

import heapq
from bisect import bisect_left, insort
from collections import defaultdict


def mid_of(w: list[int], k: int) -> float:  # w sorted, size k
    return float(w[k // 2]) if k % 2 else (w[k // 2 - 1] + w[k // 2]) / 2


# ---------- Approach 1: Sorted Window ----------
def median_sliding_window_sorted(nums: list[int], k: int) -> list[float]:
    w = sorted(nums[:k])
    res = [mid_of(w, k)]
    for i in range(k, len(nums)):
        w.pop(bisect_left(w, nums[i - k]))
        insort(w, nums[i])
        res.append(mid_of(w, k))
    return res


# ---------- Approach 2: Two Heaps + Lazy Deletion ⭐ ----------
class DualHeap:
    def __init__(self, k: int) -> None:
        self.lo: list[int] = []  # smaller half, stored negated (max-heap)
        self.hi: list[int] = []  # larger half (min-heap)
        self.delayed: defaultdict[int, int] = defaultdict(int)  # value -> pending deletions
        self.k, self.lo_size, self.hi_size = k, 0, 0  # VALID element counts

    def _prune(self, h: list[int], sign: int) -> None:  # pop delayed values off the top
        while h and self.delayed[sign * h[0]] > 0:
            self.delayed[sign * h[0]] -= 1
            heapq.heappop(h)

    def _balance(self) -> None:  # keep lo_size == hi_size or hi_size + 1
        if self.lo_size > self.hi_size + 1:
            heapq.heappush(self.hi, -heapq.heappop(self.lo))
            self.lo_size -= 1
            self.hi_size += 1
            self._prune(self.lo, -1)
        elif self.lo_size < self.hi_size:
            heapq.heappush(self.lo, -heapq.heappop(self.hi))
            self.hi_size -= 1
            self.lo_size += 1
            self._prune(self.hi, 1)

    def insert(self, x: int) -> None:
        if not self.lo or x <= -self.lo[0]:
            heapq.heappush(self.lo, -x)
            self.lo_size += 1
        else:
            heapq.heappush(self.hi, x)
            self.hi_size += 1
        self._balance()

    def erase(self, x: int) -> None:
        self.delayed[x] += 1
        if x <= -self.lo[0]:
            self.lo_size -= 1
            if x == -self.lo[0]:
                self._prune(self.lo, -1)
        else:
            self.hi_size -= 1
            if x == self.hi[0]:
                self._prune(self.hi, 1)
        self._balance()

    def median(self) -> float:
        return float(-self.lo[0]) if self.k % 2 else (-self.lo[0] + self.hi[0]) / 2


def median_sliding_window(nums: list[int], k: int) -> list[float]:
    dh = DualHeap(k)
    for x in nums[:k]:
        dh.insert(x)
    res = [dh.median()]
    for i in range(k, len(nums)):
        dh.insert(nums[i])
        dh.erase(nums[i - k])
        res.append(dh.median())
    return res


# ---------- Driver ----------
def fmt(v: list[float]) -> str:
    return "[" + ",".join(f"{x:.5f}" for x in v) + "]"


if __name__ == "__main__":
    tests = [([1, 3, -1, -3, 5, 3, 6, 7], 3), ([1, 2, 3, 4, 2, 3, 1, 4, 2], 3), ([2147483647, 2147483647], 2),
             ([1, 4, 2, 3], 4), ([1, 1, 1, 1], 2), ([5, 2], 1)]
    for nums, k in tests:
        print("sorted  :", fmt(median_sliding_window_sorted(nums, k)))
        print("twoHeaps:", fmt(median_sliding_window(nums, k)))
        print("---")

"""
Syntax notes (Python):
- Max-heap via negation: push -x, read -h[0]; the `sign` argument lets one prune serve both heaps.
- defaultdict(int) gives 0 for unseen keys, so delayed[x] += 1 needs no check.
- bisect.insort(w, x) inserts keeping w sorted; w.pop(bisect_left(w, x)) removes one copy.
- Python ints don't overflow, but / always returns a float.
"""
