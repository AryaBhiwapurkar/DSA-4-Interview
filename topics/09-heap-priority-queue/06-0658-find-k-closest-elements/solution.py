"""
0658. Find K Closest Elements  |  Medium  |  Heap / Priority Queue
Link: https://leetcode.com/problems/find-k-closest-elements/

Problem: From a sorted array, return the k values closest to x, ascending
         (equal distance: the smaller value wins).

Examples:
  [1,2,3,4,5],     k=4, x=3    -> [1,2,3,4]
  [1,1,2,3,4,5],   k=4, x=-1   -> [1,1,2,3]
  [1,3,5,7],       k=2, x=4    -> [3,5]
  [1,1,1,10,10,10], k=1, x=9   -> [10]
  [1,2,3],         k=3, x=100  -> [1,2,3]

Approaches:
  1. Sort by distance                 O(n log n) time, O(n) space
  2. Max-heap of size k               O(n log k) time, O(k) space
  3. Binary search window start  ⭐   O(log(n-k) + k) time, O(1) extra   <- go-to
"""

import heapq


# ---------- Approach 1: Sort by Distance ----------
def find_closest_elements_sort(arr: list[int], k: int, x: int) -> list[int]:
    return sorted(sorted(arr, key=lambda v: (abs(v - x), v))[:k])


# ---------- Approach 2: Max-heap of Size k ----------
def find_closest_elements_heap(arr: list[int], k: int, x: int) -> list[int]:
    pq: list[tuple[int, int]] = []  # (-distance, -value): top = farthest, larger on ties
    for v in arr:
        heapq.heappush(pq, (-abs(v - x), -v))
        if len(pq) > k:
            heapq.heappop(pq)
    return sorted(-v for _, v in pq)


# ---------- Approach 3: Binary Search Window Start ⭐ ----------
def find_closest_elements(arr: list[int], k: int, x: int) -> list[int]:
    lo, hi = 0, len(arr) - k  # start is in [0, n - k]
    while lo < hi:
        mid = (lo + hi) // 2
        if x - arr[mid] > arr[mid + k] - x:  # left end strictly worse
            lo = mid + 1
        else:  # ties keep the smaller values
            hi = mid
    return arr[lo : lo + k]


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([1, 2, 3, 4, 5], 4, 3), ([1, 1, 2, 3, 4, 5], 4, -1), ([1, 3, 5, 7], 2, 4),
             ([1, 1, 1, 10, 10, 10], 1, 9), ([1, 2, 3], 3, 100)]
    for arr, k, x in tests:
        print("sort  :", find_closest_elements_sort(arr, k, x))
        print("heap  :", find_closest_elements_heap(arr, k, x))
        print("window:", find_closest_elements(arr, k, x))
        print("---")

"""
Syntax notes (Python):
- key=lambda v: (abs(v - x), v) sorts by distance, then value.
- Max-heap via negation of BOTH fields: (-dist, -val) pops the farthest, larger value first.
- arr[lo : lo + k] slices the window.
"""
