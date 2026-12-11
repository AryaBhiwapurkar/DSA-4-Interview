"""
0668. Kth Smallest Number in Multiplication Table  |  Hard  |  Binary Search
Link: https://leetcode.com/problems/kth-smallest-number-in-multiplication-table/

Problem: k-th smallest value in the m x n table where cell (i, j) = i * j.

Examples:
  m=3, n=3, k=5   -> 3
  m=2, n=3, k=6   -> 6
  m=1, n=1, k=1   -> 1
  m=2, n=3, k=4   -> 3
  m=3, n=4, k=7   -> 4

Approaches:
  1. Build and sort                 O(mn log mn) time, O(mn) space
  2. Min-heap over rows             O(k log m) time, O(m) space
  3. Binary search on value  ⭐     O(m log(mn)) time, O(1) space   <- go-to
"""

import heapq


# ---------- Approach 1: Build and Sort ----------
def find_kth_number_sort(m: int, n: int, k: int) -> int:
    return sorted(i * j for i in range(1, m + 1) for j in range(1, n + 1))[k - 1]


# ---------- Approach 2: Min-heap over Rows ----------
def find_kth_number_heap(m: int, n: int, k: int) -> int:
    pq = [(i, i) for i in range(1, m + 1)]  # (value, row), already a valid heap
    val = 0
    for _ in range(k):
        val, row = heapq.heappop(pq)
        if val + row <= row * n:  # next cell in the same row
            heapq.heappush(pq, (val + row, row))
    return val


# ---------- Approach 3: Binary Search on Value ⭐ ----------
def find_kth_number(m: int, n: int, k: int) -> int:
    if m > n:  # loop over the shorter side
        m, n = n, m
    lo, hi = 1, m * n
    while lo < hi:
        mid = (lo + hi) // 2
        cnt = sum(min(mid // i, n) for i in range(1, m + 1))  # cells <= mid
        if cnt >= k:  # smallest x with count >= k is a table value
            hi = mid
        else:
            lo = mid + 1
    return lo


# ---------- Driver ----------
if __name__ == "__main__":
    for m, n, k in [(3, 3, 5), (2, 3, 6), (1, 1, 1), (2, 3, 4), (3, 4, 7)]:
        print("sort  :", find_kth_number_sort(m, n, k))
        print("heap  :", find_kth_number_heap(m, n, k))
        print("binary:", find_kth_number(m, n, k))
        print("---")

"""
Syntax notes (Python):
- [(i, i) for i in ...] is already sorted, so it's a valid heap without heapify.
- sum(min(mid // i, n) for i in ...) is the whole counting function in one line.
- m, n = n, m swaps so the loop runs over the shorter side.
"""
