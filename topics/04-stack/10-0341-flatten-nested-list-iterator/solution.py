"""
0341. Flatten Nested List Iterator  |  Medium  |  Stack
Link: https://leetcode.com/problems/flatten-nested-list-iterator/

Problem: Iterator (next, hasNext) over the integers of a nested list, in
         flattened left-to-right order.

Examples:
  [[1,1],2,[1,1]]     -> [1,1,2,1,1]
  [1,[4,[6]]]         -> [1,4,6]
  [[],[[]],3]         -> [3]
  []                  -> []

Approaches:
  1. Flatten up front                 O(N) init, O(1) per call, O(N) space
  2. Lazy stack of (list, index)  ⭐  O(1) amortized per call, O(depth) space   <- go-to
"""

from __future__ import annotations


class NestedInteger:
    """Minimal stand-in for LeetCode's NestedInteger interface."""

    def __init__(self, v: int | list) -> None:
        self._int = v if isinstance(v, int) else None
        self._list = None if isinstance(v, int) else [NestedInteger(x) for x in v]

    def isInteger(self) -> bool:
        return self._int is not None

    def getInteger(self) -> int:
        return self._int

    def getList(self) -> list[NestedInteger]:
        return self._list


# ---------- Approach 1: Flatten Up Front ----------
class NestedIteratorFlat:
    def __init__(self, nestedList: list[NestedInteger]) -> None:
        self.vals: list[int] = []
        self._collect(nestedList)
        self.pos = 0

    def _collect(self, lst: list[NestedInteger]) -> None:
        for x in lst:
            if x.isInteger():
                self.vals.append(x.getInteger())
            else:
                self._collect(x.getList())

    def next(self) -> int:
        self.pos += 1
        return self.vals[self.pos - 1]

    def hasNext(self) -> bool:
        return self.pos < len(self.vals)


# ---------- Approach 2: Lazy Stack of (List, Index) ⭐ ----------
class NestedIterator:
    def __init__(self, nestedList: list[NestedInteger]) -> None:
        self.st: list[list] = [[nestedList, 0]]  # [list, index] per open list

    def hasNext(self) -> bool:
        while self.st:
            lst, i = self.st[-1]
            if i == len(lst):  # finished this list
                self.st.pop()
                continue
            if lst[i].isInteger():
                return True
            self.st[-1][1] += 1
            self.st.append([lst[i].getList(), 0])  # descend into the sub-list
        return False

    def next(self) -> int:
        self.hasNext()  # don't rely on the caller
        frame = self.st[-1]
        frame[1] += 1
        return frame[0][frame[1] - 1].getInteger()


# ---------- Driver ----------
def run(cls: type, nested: list) -> list[int]:
    it = cls([NestedInteger(x) for x in nested])
    out = []
    while it.hasNext():
        out.append(it.next())
    return out


if __name__ == "__main__":
    tests = [[[1, 1], 2, [1, 1]], [1, [4, [6]]], [[], [[]], 3], []]
    for t in tests:
        print("flat :", run(NestedIteratorFlat, t))
        print("stack:", run(NestedIterator, t))
        print("---")

"""
Syntax notes (Python):
- isinstance(v, int) decides between the integer and list forms.
- Frames are mutable lists [lst, i] so st[-1][1] += 1 updates in place (tuples can't).
- `from __future__ import annotations` lets a class name appear in its own type hints.
"""
