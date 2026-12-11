"""
0729. My Calendar I  |  Medium  |  Intervals
Link: https://leetcode.com/problems/my-calendar-i/

Problem: book(start, end) adds [start, end) unless it overlaps an existing
         booking; returns whether it was added.

Examples:
  book(10,20), book(15,25), book(20,30)                      -> true false true
  book(10,20), book(40,50), book(25,40), book(5,11), book(30,45)
                                                             -> true true true false false

Approaches:
  1. List scan                             O(n) per book, O(n) space
  2. Sorted map + neighbour check  ⭐      O(log n) search (+ O(n) list insert), O(n) space   <- go-to
"""

from bisect import bisect_left


# ---------- Approach 1: List Scan ----------
class MyCalendarScan:
    def __init__(self) -> None:
        self.booked: list[tuple[int, int]] = []

    def book(self, start: int, end: int) -> bool:
        if any(start < e and s < end for s, e in self.booked):  # half-open overlap test
            return False
        self.booked.append((start, end))
        return True


# ---------- Approach 2: Sorted Map + Neighbour Check ⭐ ----------
class MyCalendar:
    def __init__(self) -> None:
        self.starts: list[int] = []  # sorted starts; ends kept in parallel
        self.ends: list[int] = []

    def book(self, start: int, end: int) -> bool:
        i = bisect_left(self.starts, start)  # first booking starting at or after start
        if i < len(self.starts) and self.starts[i] < end:
            return False
        if i > 0 and self.ends[i - 1] > start:  # previous must end by start
            return False
        self.starts.insert(i, start)
        self.ends.insert(i, end)
        return True


# ---------- Driver ----------
def run(label: str, cal: MyCalendarScan | MyCalendar, ops: list[tuple[int, int]]) -> None:
    print(f"{label}:", " ".join(str(cal.book(s, e)).lower() for s, e in ops))


if __name__ == "__main__":
    tests = [[(10, 20), (15, 25), (20, 30)], [(10, 20), (40, 50), (25, 40), (5, 11), (30, 45)]]
    for ops in tests:
        run("scan", MyCalendarScan(), ops)
        run("map ", MyCalendar(), ops)
        print("---")

"""
Syntax notes (Python):
- bisect_left(a, x) = index of the first element >= x (like C++ lower_bound).
- list.insert(i, x) keeps the list sorted but shifts elements (O(n)); sortedcontainers.SortedList avoids that.
- any(generator) stops at the first overlapping booking.
"""
