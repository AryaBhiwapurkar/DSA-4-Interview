"""
0321. Create Maximum Number  |  Hard  |  Stack
Link: https://leetcode.com/problems/create-maximum-number/

Problem: Largest k-digit number taking digits from two arrays, keeping each
         array's relative order.

Examples:
  [3,4,6,5], [9,1,2,5,8,3], k=5                    -> [9,8,6,5,3]
  [6,7], [6,0,4], k=5                              -> [6,7,6,0,4]
  [3,9], [8,9], k=3                                -> [9,8,9]
  [2,5,6,4,4,0], [7,3,8,0,6,5,7,6,2], k=15         -> [7,3,8,2,5,6,4,4,0,6,5,7,6,2,0]

Approaches:
  1. Split + window-max picking                 O(k*(m+n)*k + k^3) time, O(k) space
  2. Split + monotonic stack + suffix merge  ⭐ O(k*(m+n+k^2)) time, O(m+n+k) space   <- go-to
"""


def merge_max(a: list[int], b: list[int]) -> list[int]:
    """Largest sequence formed by merging a and b, preserving each one's order."""
    res, i, j = [], 0, 0
    while i < len(a) or j < len(b):
        if a[i:] >= b[j:]:  # compare remaining suffixes: ties are decided later
            res.append(a[i])
            i += 1
        else:
            res.append(b[j])
            j += 1
    return res


# ---------- Approach 1: Split + Window-Max Picking ----------
def max_sub_scan(a: list[int], t: int) -> list[int]:
    res, start, n = [], 0, len(a)
    for j in range(t):
        best = max(range(start, n - (t - j) + 1), key=lambda i: a[i])  # first maximum
        res.append(a[best])
        start = best + 1
    return res


def max_number_scan(n1: list[int], n2: list[int], k: int) -> list[int]:
    return max(merge_max(max_sub_scan(n1, i), max_sub_scan(n2, k - i))
               for i in range(max(0, k - len(n2)), min(k, len(n1)) + 1))


# ---------- Approach 2: Split + Monotonic Stack + Suffix Merge ⭐ ----------
def max_sub(a: list[int], t: int) -> list[int]:
    st, drop = [], len(a) - t  # drop = how many digits we may skip
    for x in a:
        while st and drop and st[-1] < x:
            st.pop()
            drop -= 1
        st.append(x)
    return st[:t]  # leftover budget: cut from the end


def max_number(nums1: list[int], nums2: list[int], k: int) -> list[int]:
    return max(merge_max(max_sub(nums1, i), max_sub(nums2, k - i))  # lists compare lexicographically
               for i in range(max(0, k - len(nums2)), min(k, len(nums1)) + 1))


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([3, 4, 6, 5], [9, 1, 2, 5, 8, 3], 5), ([6, 7], [6, 0, 4], 5), ([3, 9], [8, 9], 3),
             ([2, 5, 6, 4, 4, 0], [7, 3, 8, 0, 6, 5, 7, 6, 2], 15)]
    for a, b, k in tests:
        print("scan :", max_number_scan(a, b, k))
        print("stack:", max_number(a, b, k))
        print("---")

"""
Syntax notes (Python):
- a[i:] >= b[j:] compares suffix lists lexicographically (an empty list is smallest).
- max(generator) picks the largest list, again lexicographically.
- max(range(...), key=...) returns the first index holding the maximum.
"""
