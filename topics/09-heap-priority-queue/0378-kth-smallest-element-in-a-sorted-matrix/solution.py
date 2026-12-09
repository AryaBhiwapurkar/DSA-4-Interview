"""
0378. Kth Smallest Element in a Sorted Matrix  |  Medium  |  Heap / Priority Queue
Link: https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/

Problem: n x n matrix, rows and columns sorted ascending; return the k-th
         smallest element (duplicates counted).

Examples:
  [[1,5,9],[10,11,13],[12,13,15]], k=8   -> 13
  [[-5]], k=1                            -> -5
  [[1,2],[1,3]], k=2                     -> 1
  [[1,2],[1,3]], k=3                     -> 2
  [[-1000000000,0],[0,1000000000]], k=4  -> 1000000000

Approaches:
  1. Flatten and sort                O(n^2 log n) time, O(n^2) space
  2. Min-heap k-way merge            O(k log n) time, O(n) space
  3. Binary search on value  ⭐      O(n log(max-min)) time, O(1) space   <- go-to
"""

import heapq


# ---------- Approach 1: Flatten and Sort ----------
def kth_smallest_sort(m: list[list[int]], k: int) -> int:
    return sorted(v for row in m for v in row)[k - 1]


# ---------- Approach 2: Min-heap k-way Merge ----------
def kth_smallest_heap(m: list[list[int]], k: int) -> int:
    n = len(m)
    pq = [(m[r][0], r, 0) for r in range(min(n, k))]  # one head per row
    heapq.heapify(pq)
    for _ in range(k - 1):
        _, r, c = heapq.heappop(pq)
        if c + 1 < n:
            heapq.heappush(pq, (m[r][c + 1], r, c + 1))
    return pq[0][0]


# ---------- Approach 3: Binary Search on Value ⭐ ----------
def kth_smallest(m: list[list[int]], k: int) -> int:
    n = len(m)

    def count_le(v: int) -> int:  # staircase from bottom-left
        r, c, cnt = n - 1, 0, 0
        while r >= 0 and c < n:
            if m[r][c] <= v:
                cnt += r + 1  # whole column up to r counts
                c += 1
            else:
                r -= 1
        return cnt

    lo, hi = m[0][0], m[-1][-1]
    while lo < hi:
        mid = (lo + hi) // 2  # floor division, correct for negatives
        if count_le(mid) >= k:  # smallest v with count >= k
            hi = mid
        else:
            lo = mid + 1
    return lo


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([[1, 5, 9], [10, 11, 13], [12, 13, 15]], 8), ([[-5]], 1), ([[1, 2], [1, 3]], 2),
             ([[1, 2], [1, 3]], 3), ([[-1000000000, 0], [0, 1000000000]], 4)]
    for m, k in tests:
        print("sort  :", kth_smallest_sort(m, k))
        print("heap  :", kth_smallest_heap(m, k))
        print("binary:", kth_smallest(m, k))
        print("---")

"""
Syntax notes (Python):
- Tuples in heapq compare element by element: (value, row, col).
- (lo + hi) // 2 floors toward -inf, so the search also works with negative values.
- m[-1][-1] is the bottom-right element.
"""
