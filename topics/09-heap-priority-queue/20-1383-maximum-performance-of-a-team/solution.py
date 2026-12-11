"""
1383. Maximum Performance of a Team  |  Hard  |  Heap / Priority Queue
Link: https://leetcode.com/problems/maximum-performance-of-a-team/

Problem: Pick at most k engineers; performance = sum(speed) * min(efficiency).
         Return the max performance mod 1e9+7.

Examples:
  n=6, speed=[2,10,3,1,5,8], eff=[5,4,3,9,7,2], k=2   -> 60
  n=6, speed=[2,10,3,1,5,8], eff=[5,4,3,9,7,2], k=3   -> 68
  n=6, speed=[2,10,3,1,5,8], eff=[5,4,3,9,7,2], k=4   -> 72
  n=3, speed=[100000,100000,100000], eff=[100000000,100000000,100000000], k=3
                                                      -> 999790007  (3e13 mod 1e9+7)

Approaches:
  1. Try every team                         O(2^n * n) time, O(n) space
  2. Sort by efficiency + min-heap  ⭐      O(n log n) time, O(n) space   <- go-to
"""

import heapq
from itertools import combinations

MOD = 10**9 + 7


# ---------- Approach 1: Try Every Team ----------
def max_performance_brute(n: int, speed: list[int], eff: list[int], k: int) -> int:
    best = 0
    for size in range(1, k + 1):
        for team in combinations(range(n), size):
            best = max(best, sum(speed[i] for i in team) * min(eff[i] for i in team))
    return best % MOD


# ---------- Approach 2: Sort by Efficiency + Min-heap ⭐ ----------
def max_performance(n: int, speed: list[int], efficiency: list[int], k: int) -> int:
    heap: list[int] = []  # the k fastest so far
    total = best = 0
    for e, s in sorted(zip(efficiency, speed), reverse=True):  # efficiency descending
        heapq.heappush(heap, s)
        total += s
        if len(heap) > k:
            total -= heapq.heappop(heap)
        best = max(best, total * e)  # e is this team's min; any size <= k counts
    return best % MOD  # mod once, after the max


# ---------- Driver ----------
if __name__ == "__main__":
    s, e = [2, 10, 3, 1, 5, 8], [5, 4, 3, 9, 7, 2]
    tests = [(6, s, e, 2), (6, s, e, 3), (6, s, e, 4), (3, [100000] * 3, [100000000] * 3, 3)]
    for n, sp, ef, k in tests:
        print("brute:", max_performance_brute(n, sp, ef, k))
        print("heap :", max_performance(n, sp, ef, k))
        print("---")

"""
Syntax notes (Python):
- Python ints never overflow, but the max must still be taken before % MOD.
- sorted(zip(a, b), reverse=True) sorts pairs by a descending.
- [x] * 3 builds a list of three equal values.
"""
