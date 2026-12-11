"""
2542. Maximum Subsequence Score  |  Medium  |  Heap / Priority Queue
Link: https://leetcode.com/problems/maximum-subsequence-score/

Problem: Pick exactly k indices; score = sum(nums1 picks) * min(nums2 picks).
         Return the max score.

Examples:
  nums1=[1,3,3,2],   nums2=[2,1,3,4],    k=3   -> 12
  nums1=[4,2,3,1,1], nums2=[7,5,10,9,6], k=1   -> 30
  nums1=[2,1,14,12], nums2=[11,7,13,6],  k=3   -> 168
  nums1=[5],         nums2=[0],          k=1   -> 0

Approaches:
  1. Try every k-subset                  O(C(n,k) * k) time, O(k) space
  2. Sort by nums2 + min-heap  ⭐        O(n log n) time, O(n) space   <- go-to
"""

import heapq
from itertools import combinations


# ---------- Approach 1: Try Every k-subset ----------
def max_score_brute(a: list[int], b: list[int], k: int) -> int:
    return max(sum(a[i] for i in c) * min(b[i] for i in c) for c in combinations(range(len(a)), k))


# ---------- Approach 2: Sort by nums2 + Min-heap ⭐ ----------
def max_score(nums1: list[int], nums2: list[int], k: int) -> int:
    heap: list[int] = []  # the k largest nums1 so far
    total = best = 0
    for b, a in sorted(zip(nums2, nums1), reverse=True):  # min factor descending
        heapq.heappush(heap, a)
        total += a
        if len(heap) > k:
            total -= heapq.heappop(heap)
        if len(heap) == k:
            best = max(best, total * b)  # b is the min of this group
    return best


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([1, 3, 3, 2], [2, 1, 3, 4], 3), ([4, 2, 3, 1, 1], [7, 5, 10, 9, 6], 1),
             ([2, 1, 14, 12], [11, 7, 13, 6], 3), ([5], [0], 1)]
    for a, b, k in tests:
        print("brute:", max_score_brute(a, b, k))
        print("heap :", max_score(a, b, k))
        print("---")

"""
Syntax notes (Python):
- sorted(zip(nums2, nums1), reverse=True) pairs the arrays and sorts by nums2 first.
- itertools.combinations(range(n), k) enumerates every k-subset of indices.
- heapq.heappop returns the popped value, so `total -= heappop(heap)` evicts in one line.
"""
