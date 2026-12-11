"""
0912. Sort an Array  |  Medium  |  Arrays & Hashing
Link: https://leetcode.com/problems/sort-an-array/

Problem: Sort ascending without library sort, O(n log n), minimal extra space.

Examples:
  [5,2,3,1]         -> [1,2,3,5]
  [5,1,1,2,0,0]     -> [0,0,1,1,2,5]
  [1]               -> [1]
  [-3,10,-3,0]      -> [-3,-3,0,10]
  [9,8,7,6,5,4]     -> [4,5,6,7,8,9]

Approaches:
  1. Built-in sort (baseline only)   O(n log n) time
  2. Merge sort  ⭐                  O(n log n) time, O(n) space   <- go-to
  3. Heap sort                       O(n log n) time, O(1) space
"""


# ---------- Approach 1: Built-in Sort (baseline) ----------
def sort_array_builtin(nums: list[int]) -> list[int]:
    return sorted(nums)


# ---------- Approach 2: Merge Sort ⭐ ----------
def sort_array(nums: list[int]) -> list[int]:
    a = nums[:]
    buf = [0] * len(a)

    def merge_sort(lo: int, hi: int) -> None:  # sorts a[lo:hi]
        if hi - lo <= 1:
            return
        mid = (lo + hi) // 2
        merge_sort(lo, mid)
        merge_sort(mid, hi)
        i, j, k = lo, mid, lo
        while i < mid and j < hi:
            if a[i] <= a[j]:  # <= keeps equal keys in order (stable)
                buf[k] = a[i]; i += 1
            else:
                buf[k] = a[j]; j += 1
            k += 1
        while i < mid:
            buf[k] = a[i]; i += 1; k += 1
        while j < hi:
            buf[k] = a[j]; j += 1; k += 1
        a[lo:hi] = buf[lo:hi]

    merge_sort(0, len(a))
    return a


# ---------- Approach 3: Heap Sort ----------
def sort_array_heap(nums: list[int]) -> list[int]:
    a = nums[:]
    n = len(a)

    def sift_down(i: int, end: int) -> None:  # max-heap within a[0:end]
        while 2 * i + 1 < end:
            c = 2 * i + 1
            if c + 1 < end and a[c + 1] > a[c]:
                c += 1  # larger child
            if a[i] >= a[c]:
                return
            a[i], a[c] = a[c], a[i]
            i = c

    for i in range(n // 2 - 1, -1, -1):  # heapify bottom-up: O(n)
        sift_down(i, n)
    for end in range(n - 1, 0, -1):
        a[0], a[end] = a[end], a[0]  # max goes to its final slot
        sift_down(0, end)
    return a


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[5, 2, 3, 1], [5, 1, 1, 2, 0, 0], [1], [-3, 10, -3, 0], [9, 8, 7, 6, 5, 4]]
    for nums in tests:
        print("builtin:", sort_array_builtin(nums))
        print("merge  :", sort_array(nums))
        print("heap   :", sort_array_heap(nums))
        print("---")

"""
Syntax notes (Python):
- a[lo:hi] = buf[lo:hi] copies a merged run back with slice assignment.
- range(n // 2 - 1, -1, -1) walks the internal heap nodes from the last parent to the root.
- Nested functions see the enclosing a / buf, so no globals are needed.
"""
