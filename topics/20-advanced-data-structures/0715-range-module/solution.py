"""
0715. Range Module  |  Hard  |  Advanced Data Structures
Link: https://leetcode.com/problems/range-module/

Problem: Track half-open ranges: addRange, removeRange, queryRange (fully covered?).

Examples:
  addRange(10,20), removeRange(14,16), queryRange(10,14), queryRange(13,15), queryRange(16,17)
    -> [null,null,null,true,false,true]
  addRange(10,20), removeRange(14,16), addRange(20,30), queryRange(16,25), removeRange(10,30),
  queryRange(10,11), addRange(5,8), addRange(8,9), queryRange(5,9), queryRange(4,6)
    -> [null,null,null,null,true,null,false,null,null,true,false]

Approaches:
  1. List of intervals, re-merge every op   O(n log n) per op, O(n) space
  2. Ordered interval map  ⭐               O(log n + k) per op, O(n) space   <- go-to
     (Python has no sorted map: a flat sorted boundary list + bisect plays its role.)
"""

from bisect import bisect_left, bisect_right


# ---------- Approach 1: List of Intervals, Re-merge Every Op ----------
class RangeModuleBrute:
    def __init__(self):
        self.iv: list[list[int]] = []  # disjoint, merged, sorted

    def addRange(self, left: int, right: int) -> None:
        merged: list[list[int]] = []
        for a, b in sorted(self.iv + [[left, right]]):
            if merged and a <= merged[-1][1]:  # touching merges
                merged[-1][1] = max(merged[-1][1], b)
            else:
                merged.append([a, b])
        self.iv = merged

    def removeRange(self, left: int, right: int) -> None:
        out = []
        for a, b in self.iv:
            if b <= left or a >= right:
                out.append([a, b])
                continue
            if a < left:
                out.append([a, left])  # left leftover
            if b > right:
                out.append([right, b])  # right leftover
        self.iv = out

    def queryRange(self, left: int, right: int) -> bool:
        return any(a <= left and right <= b for a, b in self.iv)


# ---------- Approach 2: Ordered Interval Map ⭐ ----------
class RangeModule:
    def __init__(self):
        self.t: list[int] = []  # sorted boundaries: t[0]=start, t[1]=end, t[2]=start, ...

    def addRange(self, left: int, right: int) -> None:
        i, j = bisect_left(self.t, left), bisect_right(self.t, right)
        mid = []
        if i % 2 == 0:  # left falls outside every interval: it becomes a start
            mid.append(left)
        if j % 2 == 0:  # right falls outside: it becomes an end
            mid.append(right)
        self.t[i:j] = mid  # everything in between is absorbed

    def removeRange(self, left: int, right: int) -> None:
        i, j = bisect_left(self.t, left), bisect_right(self.t, right)
        mid = []
        if i % 2 == 1:  # left is inside an interval: it becomes that interval's new end
            mid.append(left)
        if j % 2 == 1:  # right is inside: it becomes a new start
            mid.append(right)
        self.t[i:j] = mid

    def queryRange(self, left: int, right: int) -> bool:
        i, j = bisect_right(self.t, left), bisect_left(self.t, right)
        return i == j and i % 2 == 1  # both ends inside the same interval


# ---------- Driver ----------
def run(cls: type, ops: list[tuple[str, int, int]]) -> str:
    rm, out = cls(), ["null"]
    for op, l, r in ops:
        if op == "add":
            rm.addRange(l, r)
            out.append("null")
        elif op == "remove":
            rm.removeRange(l, r)
            out.append("null")
        else:
            out.append(str(rm.queryRange(l, r)).lower())
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    tests = [[("add", 10, 20), ("remove", 14, 16), ("query", 10, 14), ("query", 13, 15), ("query", 16, 17)],
             [("add", 10, 20), ("remove", 14, 16), ("add", 20, 30), ("query", 16, 25), ("remove", 10, 30),
              ("query", 10, 11), ("add", 5, 8), ("add", 8, 9), ("query", 5, 9), ("query", 4, 6)]]
    for ops in tests:
        print("brute:", run(RangeModuleBrute, ops))
        print("map  :", run(RangeModule, ops))
        print("---")

"""
Syntax notes (Python):
- A flat sorted boundary list encodes intervals: even index = start, odd index = end.
- self.t[i:j] = mid replaces a slice with a list of any length (insert + delete in one step).
- bisect_left vs bisect_right decides which side of an equal boundary you land on.
"""
