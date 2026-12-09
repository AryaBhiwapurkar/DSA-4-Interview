"""
0732. My Calendar III  |  Hard  |  Advanced Data Structures
Link: https://leetcode.com/problems/my-calendar-iii/

Problem: book(start, end) adds [start, end); return the max overlap depth so far.

Examples:
  book(10,20), book(50,60), book(10,40), book(5,15), book(5,10), book(25,55)
    -> [null,1,1,2,3,3,3]
  book(1,2), book(2,3), book(1,3), book(0,1000000000)
    -> [null,1,1,2,3]

Approaches:
  1. Difference map sweep  ⭐                 O(n) per book, O(n) space   <- go-to
  2. Dynamic segment tree (lazy add, max)     O(log C) per book, O(n log C) space
"""

from collections import defaultdict
from itertools import accumulate


# ---------- Approach 1: Difference Map Sweep ⭐ ----------
class MyCalendarThree:
    def __init__(self):
        self.diff = defaultdict(int)  # time -> delta

    def book(self, startTime: int, endTime: int) -> int:
        self.diff[startTime] += 1
        self.diff[endTime] -= 1  # half-open: the booking stops covering at end
        return max(accumulate(self.diff[t] for t in sorted(self.diff)))  # no sorted map: sort keys


# ---------- Approach 2: Dynamic Segment Tree ----------
class MyCalendarThreeSegTree:
    def __init__(self):
        self.mx = defaultdict(int)  # node id -> value; children 2i, 2i+1
        self.lz = defaultdict(int)

    def _add(self, node: int, lo: int, hi: int, a: int, b: int) -> None:  # +1 on [a, b]
        if b < lo or hi < a:
            return
        if a <= lo and hi <= b:
            self.mx[node] += 1
            self.lz[node] += 1
            return
        mid = (lo + hi) // 2
        self._add(2 * node, lo, mid, a, b)
        self._add(2 * node + 1, mid + 1, hi, a, b)
        self.mx[node] = self.lz[node] + max(self.mx[2 * node], self.mx[2 * node + 1])  # no push-down

    def book(self, startTime: int, endTime: int) -> int:
        self._add(1, 0, 10**9, startTime, endTime - 1)
        return self.mx[1]


# ---------- Driver ----------
def run(cls: type, books: list[tuple[int, int]]) -> str:
    cal = cls()
    return "[" + ",".join(["null"] + [str(cal.book(s, e)) for s, e in books]) + "]"


if __name__ == "__main__":
    tests = [[(10, 20), (50, 60), (10, 40), (5, 15), (5, 10), (25, 55)],
             [(1, 2), (2, 3), (1, 3), (0, 10**9)]]
    for b in tests:
        print("sweep  :", run(MyCalendarThree, b))
        print("segtree:", run(MyCalendarThreeSegTree, b))
        print("---")

"""
Syntax notes (Python):
- itertools.accumulate yields running sums; max() over it is the sweep's peak.
- defaultdict(int) makes a missing time or node count as 0.
- sorted(dict) returns the keys in order (Python has no built-in sorted map).
"""
