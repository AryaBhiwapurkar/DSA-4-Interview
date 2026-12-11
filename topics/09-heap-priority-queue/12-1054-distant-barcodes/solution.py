"""
1054. Distant Barcodes  |  Medium  |  Heap / Priority Queue
Link: https://leetcode.com/problems/distant-barcodes/

Problem: Rearrange so no two adjacent values are equal (an answer exists).
         Any valid answer is accepted; the driver also prints whether it's valid.

Examples:
  [1,1,1,2,2,2]          -> e.g. [2,1,2,1,2,1]
  [1,1,1,1,2,2,3,3]      -> e.g. [1,3,1,3,1,2,1,2]
  [7]                    -> [7]
  [5,5,4,4,4]            -> e.g. [4,5,4,5,4]

Approaches:
  1. Max-heap greedy                 O(n log k) time, O(k) space
  2. Count + even/odd fill  ⭐       O(n log n) time, O(n) space   <- go-to
"""

import heapq
from collections import Counter


# ---------- Approach 1: Max-heap Greedy ----------
def rearrange_barcodes_heap(b: list[int]) -> list[int]:
    pq = [(-c, v) for v, c in Counter(b).items()]  # ties -> smaller value first
    heapq.heapify(pq)
    res: list[int] = []
    while pq:
        c1, v1 = heapq.heappop(pq)
        if res and res[-1] == v1:  # can't repeat: use the next one first
            c2, v2 = heapq.heappop(pq)
            res.append(v2)
            if c2 < -1:
                heapq.heappush(pq, (c2 + 1, v2))
            heapq.heappush(pq, (c1, v1))  # the top goes back unchanged
        else:
            res.append(v1)
            if c1 < -1:
                heapq.heappush(pq, (c1 + 1, v1))
    return res


# ---------- Approach 2: Count + Even/Odd Fill ⭐ ----------
def rearrange_barcodes(barcodes: list[int]) -> list[int]:
    cnt = Counter(barcodes)
    n, pos = len(barcodes), 0
    res = [0] * n
    for v in sorted(cnt, key=lambda v: (-cnt[v], v)):  # most frequent first
        for _ in range(cnt[v]):
            res[pos] = v
            pos += 2
            if pos >= n:  # evens done: continue with odd slots
                pos = 1
    return res


# ---------- Driver ----------
def show(v: list[int]) -> str:
    ok = all(x != y for x, y in zip(v, v[1:]))
    return "[" + ",".join(map(str, v)) + "] valid=" + str(ok).lower()


if __name__ == "__main__":
    tests = [[1, 1, 1, 2, 2, 2], [1, 1, 1, 1, 2, 2, 3, 3], [7], [5, 5, 4, 4, 4]]
    for b in tests:
        print("heap    :", show(rearrange_barcodes_heap(b)))
        print("evenOdd :", show(rearrange_barcodes(b)))
        print("---")

"""
Syntax notes (Python):
- Counter(b).items() gives (value, count) pairs; negate the count for a max-heap.
- sorted(cnt, key=lambda v: (-cnt[v], v)) = count descending, then value ascending.
- all(x != y for x, y in zip(v, v[1:])) checks every adjacent pair.
"""
