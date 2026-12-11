"""
0731. My Calendar II  |  Medium  |  Intervals
Link: https://leetcode.com/problems/my-calendar-ii/

Problem: book(start, end) adds [start, end) unless some moment would then be
         covered by three events; returns whether it was added.

Examples:
  book(10,20), (50,60), (10,40), (5,15), (5,10), (25,55)   -> true true true false true true
  book(10,20), (10,20), (10,20)                             -> true true false
  book(1,5), (5,10), (1,10), (3,7)                          -> true true true false

Approaches:
  1. Difference-map sweep             O(n) per book with an ordered map (re-sorting here: O(n log n)), O(n) space
  2. Bookings + overlaps lists  ⭐     O(n) per book, O(n) space   <- go-to
"""

from collections import defaultdict


# ---------- Approach 1: Difference-Map Sweep ----------
class MyCalendarTwoSweep:
    def __init__(self) -> None:
        self.delta: defaultdict[int, int] = defaultdict(int)  # time -> change in active count

    def book(self, start: int, end: int) -> bool:
        self.delta[start] += 1
        self.delta[end] -= 1
        active = 0
        for t in sorted(self.delta):
            active += self.delta[t]
            if active >= 3:  # triple booking: undo and reject
                self.delta[start] -= 1
                self.delta[end] += 1
                return False
        return True


# ---------- Approach 2: Bookings + Overlaps Lists ⭐ ----------
class MyCalendarTwo:
    def __init__(self) -> None:
        self.booked: list[tuple[int, int]] = []
        self.overlaps: list[tuple[int, int]] = []  # double-booked regions

    def book(self, start: int, end: int) -> bool:
        if any(start < b and a < end for a, b in self.overlaps):  # would be a third layer
            return False
        for a, b in self.booked:
            if start < b and a < end:
                self.overlaps.append((max(start, a), min(end, b)))
        self.booked.append((start, end))
        return True


# ---------- Driver ----------
def run(label: str, cls: type, ops: list[tuple[int, int]]) -> None:
    c = cls()
    print(f"{label}:", " ".join(str(c.book(s, e)).lower() for s, e in ops))


if __name__ == "__main__":
    tests = [[(10, 20), (50, 60), (10, 40), (5, 15), (5, 10), (25, 55)], [(10, 20), (10, 20), (10, 20)],
             [(1, 5), (5, 10), (1, 10), (3, 7)]]
    for ops in tests:
        run("sweep", MyCalendarTwoSweep, ops)
        run("lists", MyCalendarTwo, ops)
        print("---")

"""
Syntax notes (Python):
- defaultdict(int) makes missing times start at 0 for the +1 / -1 marks.
- any(cond for ... in ...) short-circuits on the first overlap hit.
- Passing the class itself (cls) lets one driver run both implementations.
"""
