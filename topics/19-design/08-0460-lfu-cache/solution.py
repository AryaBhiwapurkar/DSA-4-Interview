"""
0460. LFU Cache  |  Hard  |  Design
Link: https://leetcode.com/problems/lfu-cache/

Problem: Cache with get/put; when full, evict the least frequently used key,
         ties broken by least recently used. get and put both count as a use.

Examples:
  cap 2: put(1,1) put(2,2) get(1) put(3,3) get(2) get(3) put(4,4) get(1) get(3) get(4)
    -> [null,null,null,1,null,-1,3,null,-1,3,4]
  cap 0: put(0,0) get(0)                                  (zero capacity)
    -> [null,null,-1]
  cap 2: put(1,1) put(2,2) put(1,10) put(3,3) get(2) get(1)   (update counts as a use)
    -> [null,null,null,null,null,-1,10]

Approaches:
  1. Map + counter + timestamp, scan on evict      O(n) put when full
  2. Frequency buckets of LRU lists  ⭐            O(1) per op, O(cap) space   <- go-to
"""

from collections import OrderedDict, defaultdict
from itertools import count


# ---------- Approach 1: Map + Use Counter + Timestamp, Scan on Evict ----------
class LFUCacheScan:
    def __init__(self, capacity: int) -> None:
        self.cap = capacity
        self.m: dict[int, list[int]] = {}  # key -> [value, freq, last used]
        self.clock = count()

    def get(self, key: int) -> int:
        if key not in self.m:
            return -1
        e = self.m[key]
        e[1] += 1
        e[2] = next(self.clock)
        return e[0]

    def put(self, key: int, value: int) -> None:
        if self.cap == 0:
            return
        if key in self.m:
            e = self.m[key]
            e[0], e[1], e[2] = value, e[1] + 1, next(self.clock)
            return
        if len(self.m) == self.cap:
            victim = min(self.m, key=lambda k: (self.m[k][1], self.m[k][2]))  # smallest (freq, last)
            del self.m[victim]
        self.m[key] = [value, 1, next(self.clock)]


# ---------- Approach 2: Frequency Buckets of LRU Lists ⭐ ----------
class LFUCache:
    def __init__(self, capacity: int) -> None:
        self.cap = capacity
        self.val: dict[int, int] = {}
        self.freq: dict[int, int] = {}
        self.buckets: defaultdict[int, OrderedDict[int, None]] = defaultdict(OrderedDict)  # oldest first
        self.min_freq = 0

    def _touch(self, key: int) -> None:  # one more use: move to bucket freq + 1
        f = self.freq[key]
        del self.buckets[f][key]
        if not self.buckets[f]:
            del self.buckets[f]
            if self.min_freq == f:  # the only way min_freq rises
                self.min_freq = f + 1
        self.freq[key] = f + 1
        self.buckets[f + 1][key] = None  # appended = most recent

    def get(self, key: int) -> int:
        if key not in self.val:
            return -1
        self._touch(key)
        return self.val[key]

    def put(self, key: int, value: int) -> None:
        if self.cap == 0:
            return
        if key in self.val:  # update: never evict
            self.val[key] = value
            self._touch(key)
            return
        if len(self.val) == self.cap:
            b = self.buckets[self.min_freq]
            victim, _ = b.popitem(last=False)  # least recent in the least frequent bucket
            if not b:
                del self.buckets[self.min_freq]
            del self.val[victim], self.freq[victim]
        self.val[key], self.freq[key] = value, 1
        self.buckets[1][key] = None
        self.min_freq = 1  # a brand-new key always has freq 1


# ---------- Driver ----------
def run(cls: type, ops: list[str], args: list[list[int]]) -> str:
    c = cls(*args[0])  # ops[0] is the constructor
    out = ["null"]
    for op, a in zip(ops[1:], args[1:]):
        res = getattr(c, op)(*a)
        out.append("null" if res is None else str(res))
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    tests = [
        (["LFUCache", "put", "put", "get", "put", "get", "get", "put", "get", "get", "get"],
         [[2], [1, 1], [2, 2], [1], [3, 3], [2], [3], [4, 4], [1], [3], [4]]),
        (["LFUCache", "put", "get"], [[0], [0, 0], [0]]),
        (["LFUCache", "put", "put", "put", "put", "get", "get"], [[2], [1, 1], [2, 2], [1, 10], [3, 3], [2], [1]]),
    ]
    for ops, args in tests:
        print("scan   :", run(LFUCacheScan, ops, args))
        print("buckets:", run(LFUCache, ops, args))
        print("---")

"""
Syntax notes (Python):
- OrderedDict keeps insertion order; popitem(last=False) pops the oldest entry in O(1).
- defaultdict(OrderedDict) creates an empty bucket on first access.
- itertools.count() is an endless counter; next(clock) hands out increasing timestamps.
- del d[a], e[b] deletes from two dicts in one statement.
"""
