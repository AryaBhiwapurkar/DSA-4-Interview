"""
0315. Count of Smaller Numbers After Self  |  Hard  |  Advanced Data Structures
Link: https://leetcode.com/problems/count-of-smaller-numbers-after-self/

Problem: For each element, count elements to its right that are strictly smaller.

Examples:
  [5,2,6,1]      -> [2,1,1,0]
  [-1]           -> [0]
  [-1,-1]        -> [0,0]
  [3,2,2,6,1]    -> [3,1,1,1,0]

Approaches:
  1. Brute force                   O(n^2) time, O(1) space
  2. Fenwick tree over ranks  ⭐   O(n log n) time, O(n) space   <- go-to
  3. Merge sort with indices       O(n log n) time, O(n) space
"""


# ---------- Approach 1: Brute Force ----------
def count_smaller_brute(nums: list[int]) -> list[int]:
    return [sum(nums[j] < x for j in range(i + 1, len(nums))) for i, x in enumerate(nums)]


# ---------- Approach 2: Fenwick Tree over Ranks ⭐ ----------
def count_smaller(nums: list[int]) -> list[int]:
    rank = {v: i + 1 for i, v in enumerate(sorted(set(nums)))}  # 1..k
    k = len(rank)
    t = [0] * (k + 1)
    res = [0] * len(nums)
    for i in range(len(nums) - 1, -1, -1):  # right to left: the tree holds "after self"
        r = rank[nums[i]]
        j, s = r - 1, 0
        while j > 0:  # ranks strictly below
            s += t[j]
            j -= j & -j
        res[i] = s
        j = r
        while j <= k:
            t[j] += 1
            j += j & -j
    return res


# ---------- Approach 3: Merge Sort with Indices ----------
def count_smaller_merge_sort(nums: list[int]) -> list[int]:
    res = [0] * len(nums)

    def sort(idx: list[int]) -> list[int]:
        if len(idx) <= 1:
            return idx
        left, right = sort(idx[:len(idx) // 2]), sort(idx[len(idx) // 2:])
        out, j = [], 0
        for i in left:
            while j < len(right) and nums[right[j]] < nums[i]:  # strictly smaller go first
                out.append(right[j])
                j += 1
            res[i] += j  # right elements already placed are smaller
            out.append(i)
        return out + right[j:]

    sort(list(range(len(nums))))
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[5, 2, 6, 1], [-1], [-1, -1], [3, 2, 2, 6, 1]]
    for t in tests:
        print("brute    :", count_smaller_brute(t))
        print("fenwick  :", count_smaller(t))
        print("mergesort:", count_smaller_merge_sort(t))
        print("---")

"""
Syntax notes (Python):
- {v: i + 1 for i, v in enumerate(sorted(set(nums)))} compresses values to ranks 1..k.
- sum(bool_generator) counts True values (True == 1).
- range(n - 1, -1, -1) walks indices right to left.
"""
