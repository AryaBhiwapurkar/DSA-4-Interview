"""
0352. Data Stream as Disjoint Intervals  |  Hard  |  Intervals
Link: https://leetcode.com/problems/data-stream-as-disjoint-intervals/

Problem: addNum(v) / getIntervals(): summarise the numbers seen so far as
         sorted disjoint intervals of consecutive integers.

Examples:
  add 1, get, add 3, get, add 7, get, add 2, get, add 6, get
    -> [[1,1]] [[1,1],[3,3]] [[1,1],[3,3],[7,7]] [[1,3],[7,7]] [[1,3],[6,7]]
  add 5, add 5, get, add 4, add 6, get, add 0, add 2, get, add 1, get, add 3, get
    -> [[5,5]] [[4,6]] [[0,0],[2,2],[4,6]] [[0,2],[4,6]] [[0,6]]

Approaches:
  1. Sorted set of values, build on get        O(n log n) get (sort), O(1) add, O(n) space
  2. Sorted map with neighbour merge  ⭐       O(log k) search + O(k) list shift, O(k) get, O(k) space   <- go-to
"""

from bisect import bisect_right


# ---------- Approach 1: Sorted Set of Values, Build on Get ----------
class SummaryRangesSet:
    def __init__(self) -> None:
        self.vals: set[int] = set()

    def add_num(self, v: int) -> None:
        self.vals.add(v)

    def get_intervals(self) -> list[list[int]]:
        res: list[list[int]] = []
        for v in sorted(self.vals):
            if res and res[-1][1] == v - 1:  # extends the current run
                res[-1][1] = v
            else:
                res.append([v, v])
        return res


# ---------- Approach 2: Sorted Map with Neighbour Merge ⭐ ----------
class SummaryRanges:
    def __init__(self) -> None:
        self.starts: list[int] = []  # sorted interval starts; ends in parallel
        self.ends: list[int] = []

    def add_num(self, v: int) -> None:
        i = bisect_right(self.starts, v)  # intervals [0, i) start at or before v
        if i > 0 and self.ends[i - 1] >= v:  # already covered
            return
        glue_left = i > 0 and self.ends[i - 1] == v - 1
        glue_right = i < len(self.starts) and self.starts[i] == v + 1
        if glue_left and glue_right:  # v bridges two intervals
            self.ends[i - 1] = self.ends[i]
            del self.starts[i], self.ends[i]
        elif glue_left:
            self.ends[i - 1] = v
        elif glue_right:
            self.starts[i] = v
        else:
            self.starts.insert(i, v)
            self.ends.insert(i, v)

    def get_intervals(self) -> list[list[int]]:
        return [[s, e] for s, e in zip(self.starts, self.ends)]


# ---------- Driver ----------
def run(label: str, sr: SummaryRangesSet | SummaryRanges, ops: list[int]) -> None:  # -1 = getIntervals
    out = []
    for op in ops:
        if op == -1:
            out.append(str(sr.get_intervals()).replace(" ", ""))
        else:
            sr.add_num(op)
    print(f"{label}:", " ".join(out))


if __name__ == "__main__":
    tests = [[1, -1, 3, -1, 7, -1, 2, -1, 6, -1], [5, 5, -1, 4, 6, -1, 0, 2, -1, 1, -1, 3, -1]]
    for ops in tests:
        run("set", SummaryRangesSet(), ops)
        run("map", SummaryRanges(), ops)
        print("---")

"""
Syntax notes (Python):
- bisect_right(a, v) = number of elements <= v, so index i - 1 is the left neighbour.
- del a[i], b[i] deletes from two lists in one statement.
- Python has no built-in sorted map; parallel sorted lists + bisect (or sortedcontainers) stand in.
"""
