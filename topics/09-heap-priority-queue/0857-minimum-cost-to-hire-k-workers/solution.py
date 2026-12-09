"""
0857. Minimum Cost to Hire K Workers  |  Hard  |  Heap / Priority Queue
Link: https://leetcode.com/problems/minimum-cost-to-hire-k-workers/

Problem: Hire k workers; pay proportional to quality, each at least their
         wage. Minimise total pay.

Examples:
  quality [10,20,5],      wage [70,50,30],   k=2   -> 105.00000
  quality [3,1,10,10,1],  wage [4,8,2,2,7],  k=3   -> 30.66667
  quality [1],            wage [5],          k=1   -> 5.00000
  quality [4,4,4],        wage [8,8,8],      k=2   -> 16.00000

Approaches:
  1. Try each captain                     O(n^2 log n) time, O(n) space
  2. Sort by ratio + max-heap  ⭐         O(n log n) time, O(n) space   <- go-to
"""

import heapq
from math import inf


# ---------- Approach 1: Try Each Captain ----------
def mincost_to_hire_workers_brute(quality: list[int], wage: list[int], k: int) -> float:
    ratios = [w / q for q, w in zip(quality, wage)]
    best = inf
    for r in ratios:
        qs = sorted(q for q, rj in zip(quality, ratios) if rj <= r)  # can be paid at rate r
        if len(qs) >= k:
            best = min(best, r * sum(qs[:k]))
    return best


# ---------- Approach 2: Sort by Ratio + Max-heap ⭐ ----------
def mincost_to_hire_workers(quality: list[int], wage: list[int], k: int) -> float:
    workers = sorted((w / q, q) for q, w in zip(quality, wage))  # (ratio, quality)
    pq: list[int] = []  # max-heap via negation: evict the largest quality
    sum_q, best = 0, inf
    for r, q in workers:
        heapq.heappush(pq, -q)
        sum_q += q
        if len(pq) > k:
            sum_q += heapq.heappop(pq)  # popped value is -largest
        if len(pq) == k:
            best = min(best, r * sum_q)  # r = max ratio so far
    return best


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([10, 20, 5], [70, 50, 30], 2), ([3, 1, 10, 10, 1], [4, 8, 2, 2, 7], 3), ([1], [5], 1),
             ([4, 4, 4], [8, 8, 8], 2)]
    for q, w, k in tests:
        print(f"captain: {mincost_to_hire_workers_brute(q, w, k):.5f}")
        print(f"heap   : {mincost_to_hire_workers(q, w, k):.5f}")
        print("---")

"""
Syntax notes (Python):
- / is true division in Python 3, so w / q is already a float ratio.
- sum_q += heapq.heappop(pq) subtracts the largest quality (stored negated).
- f"{x:.5f}" formats with 5 decimals.
"""
