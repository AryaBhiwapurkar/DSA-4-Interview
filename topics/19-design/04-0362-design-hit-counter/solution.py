"""
0362. Design Hit Counter  |  Medium  |  Design  (Premium)
Link: https://leetcode.com/problems/design-hit-counter/

Problem: hit(t) records a hit; getHits(t) counts hits in (t - 300, t].
         Timestamps never decrease.

Examples:
  hit 1, hit 2, hit 3, getHits 4, hit 300, getHits 300, getHits 301
    -> [null,null,null,null,3,null,4,3]
  hit 1, hit 1, hit 1, getHits 300, getHits 301        (same second, window edge)
    -> [null,null,null,null,3,0]
  getHits 5, hit 600, getHits 899, getHits 900         (empty, then big jump)
    -> [null,0,null,1,0]

Approaches:
  1. Queue of timestamps  ⭐   O(1) amortized per call, O(window hits) space   <- go-to
  2. 300 ring buckets          O(1) hit, O(300) getHits, O(300) space
"""

from collections import deque


# ---------- Approach 1: Queue of Timestamps ⭐ ----------
class HitCounter:
    def __init__(self) -> None:
        self.q: deque[int] = deque()

    def hit(self, timestamp: int) -> None:
        self.q.append(timestamp)

    def getHits(self, timestamp: int) -> int:
        while self.q and self.q[0] <= timestamp - 300:  # exactly 300 s old = expired
            self.q.popleft()
        return len(self.q)


# ---------- Approach 2: 300 Ring Buckets ----------
class HitCounterBuckets:
    def __init__(self) -> None:
        self.times = [0] * 300
        self.counts = [0] * 300

    def hit(self, t: int) -> None:
        i = t % 300
        if self.times[i] != t:  # slot held an old second: reset
            self.times[i], self.counts[i] = t, 0
        self.counts[i] += 1

    def getHits(self, t: int) -> int:
        return sum(c for tm, c in zip(self.times, self.counts) if t - tm < 300)


# ---------- Driver ----------
def run(cls: type, ops: list[str], args: list[int]) -> str:
    h = cls()  # ops[0] is the constructor
    out = ["null"]
    for op, a in zip(ops[1:], args[1:]):
        res = getattr(h, op)(a)
        out.append("null" if res is None else str(res))
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    tests = [
        (["HitCounter", "hit", "hit", "hit", "getHits", "hit", "getHits", "getHits"], [0, 1, 2, 3, 4, 300, 300, 301]),
        (["HitCounter", "hit", "hit", "hit", "getHits", "getHits"], [0, 1, 1, 1, 300, 301]),
        (["HitCounter", "getHits", "hit", "getHits", "getHits"], [0, 5, 600, 899, 900]),
    ]
    for ops, args in tests:
        print("queue  :", run(HitCounter, ops, args))
        print("buckets:", run(HitCounterBuckets, ops, args))
        print("---")

"""
Syntax notes (Python):
- deque.popleft() is O(1); list.pop(0) would be O(n).
- q[0] peeks at the front of a deque without removing it.
- sum(generator with if) adds only the live buckets.
"""
