"""
0307. Range Sum Query - Mutable  |  Medium  |  Advanced Data Structures
Link: https://leetcode.com/problems/range-sum-query-mutable/

Problem: Array class with update(i, val) (set) and sumRange(l, r) (inclusive), interleaved.

Examples:
  NumArray([1,3,5]), sumRange(0,2), update(1,2), sumRange(0,2)
    -> [null,9,null,8]
  NumArray([-1,4,2,0,5]), sumRange(1,3), update(0,10), sumRange(0,4), update(4,-5), sumRange(2,4)
    -> [null,6,null,21,null,-3]

Approaches:
  1. Plain array                    update O(1), sum O(n), O(n) space
  2. Fenwick tree  ⭐               O(log n) per call, O(n) space   <- go-to
  3. Segment tree (iterative)       O(log n) per call, O(n) space
"""


# ---------- Approach 1: Plain Array ----------
class NumArrayBrute:
    def __init__(self, nums: list[int]):
        self.a = nums[:]

    def update(self, index: int, val: int) -> None:
        self.a[index] = val

    def sumRange(self, left: int, right: int) -> int:
        return sum(self.a[left:right + 1])


# ---------- Approach 2: Fenwick Tree ⭐ ----------
class NumArray:
    def __init__(self, nums: list[int]):
        self.n = len(nums)
        self.a = nums[:]  # current values
        self.t = [0] * (self.n + 1)  # Fenwick, 1-based
        for i, v in enumerate(nums):
            self._add(i, v)

    def _add(self, i: int, d: int) -> None:
        i += 1
        while i <= self.n:
            self.t[i] += d
            i += i & -i

    def _prefix(self, i: int) -> int:  # sum of the first i elements
        s = 0
        while i > 0:
            s += self.t[i]
            i -= i & -i
        return s

    def update(self, index: int, val: int) -> None:
        self._add(index, val - self.a[index])  # set = add the difference
        self.a[index] = val

    def sumRange(self, left: int, right: int) -> int:
        return self._prefix(right + 1) - self._prefix(left)


# ---------- Approach 3: Segment Tree (iterative) ----------
class NumArraySegTree:
    def __init__(self, nums: list[int]):
        self.n = n = len(nums)
        self.t = [0] * n + nums[:]  # leaves at t[n..2n)
        for i in range(n - 1, 0, -1):
            self.t[i] = self.t[2 * i] + self.t[2 * i + 1]

    def update(self, index: int, val: int) -> None:
        i = index + self.n
        self.t[i] = val
        while i > 1:
            self.t[i >> 1] = self.t[i] + self.t[i ^ 1]  # i ^ 1 = sibling
            i >>= 1

    def sumRange(self, left: int, right: int) -> int:
        s, l, r = 0, left + self.n, right + self.n + 1  # half-open [l, r)
        while l < r:
            if l & 1:
                s += self.t[l]
                l += 1
            if r & 1:
                r -= 1
                s += self.t[r]
            l >>= 1
            r >>= 1
        return s


# ---------- Driver ----------
def run(cls: type, nums: list[int], ops: list[tuple[str, int, int]]) -> str:
    obj, out = cls(nums), ["null"]
    for op, x, y in ops:
        if op == "update":
            obj.update(x, y)
            out.append("null")
        else:
            out.append(str(obj.sumRange(x, y)))
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    tests = [([1, 3, 5], [("sumRange", 0, 2), ("update", 1, 2), ("sumRange", 0, 2)]),
             ([-1, 4, 2, 0, 5], [("sumRange", 1, 3), ("update", 0, 10), ("sumRange", 0, 4), ("update", 4, -5),
                                 ("sumRange", 2, 4)])]
    for nums, ops in tests:
        print("brute  :", run(NumArrayBrute, nums, ops))
        print("fenwick:", run(NumArray, nums, ops))
        print("segtree:", run(NumArraySegTree, nums, ops))
        print("---")

"""
Syntax notes (Python):
- i & -i works on Python ints too: the lowest set bit.
- [0] * n + nums[:] builds the segment tree array with leaves in the second half.
- self.n = n = len(nums) binds an attribute and a local in one line.
- A class is a value: run(cls, ...) instantiates whichever implementation it's given.
"""
