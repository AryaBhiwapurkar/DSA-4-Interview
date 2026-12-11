"""
0895. Maximum Frequency Stack  |  Hard  |  Design
Link: https://leetcode.com/problems/maximum-frequency-stack/

Problem: push(x); pop() removes and returns the most frequent element,
         breaking ties by the most recent push.

Examples:
  push 5,7,5,7,4,5 then pop x4         -> [null,null,null,null,null,null,null,5,7,5,4]
  push 1,1,2 then pop x3               -> [null,null,null,null,1,2,1]
  push 4, pop, push 4, push 9, pop, pop -> [null,null,4,null,null,9,4]   (frequency rises again)

Approaches:
  1. Max-heap of (freq, pushIndex, value)   O(log n) per op, O(n) space
  2. Freq map + group stacks  ⭐            O(1) per op, O(n) space   <- go-to
"""

import heapq
from collections import defaultdict


# ---------- Approach 1: Max-heap of (freq, pushIndex, value) ----------
class FreqStackHeap:
    def __init__(self) -> None:
        self.pq: list[tuple[int, int, int]] = []  # (-freq, -index, value)
        self.freq: defaultdict[int, int] = defaultdict(int)
        self.idx = 0

    def push(self, x: int) -> None:
        self.freq[x] += 1
        heapq.heappush(self.pq, (-self.freq[x], -self.idx, x))
        self.idx += 1

    def pop(self) -> int:
        x = heapq.heappop(self.pq)[2]
        self.freq[x] -= 1  # the entry records the count at its push
        return x


# ---------- Approach 2: Freq Map + Group Stacks ⭐ ----------
class FreqStack:
    def __init__(self) -> None:
        self.freq: defaultdict[int, int] = defaultdict(int)
        self.group: defaultdict[int, list[int]] = defaultdict(list)  # k -> values pushed for their k-th time
        self.max_freq = 0

    def push(self, val: int) -> None:
        self.freq[val] += 1
        f = self.freq[val]
        self.max_freq = max(self.max_freq, f)
        self.group[f].append(val)

    def pop(self) -> int:
        x = self.group[self.max_freq].pop()
        self.freq[x] -= 1  # x stays in the lower groups
        if not self.group[self.max_freq]:
            self.max_freq -= 1
        return x


# ---------- Driver ----------
def run(cls: type, ops: list[str], args: list[int]) -> str:
    s, out = cls(), ["null"]
    for op, a in zip(ops[1:], args[1:]):
        if op == "push":
            s.push(a)
            out.append("null")
        else:
            out.append(str(s.pop()))
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    tests = [
        (["FreqStack", "push", "push", "push", "push", "push", "push", "pop", "pop", "pop", "pop"], [0, 5, 7, 5, 7, 4, 5, 0, 0, 0, 0]),
        (["FreqStack", "push", "push", "push", "pop", "pop", "pop"], [0, 1, 1, 2, 0, 0, 0]),
        (["FreqStack", "push", "pop", "push", "push", "pop", "pop"], [0, 4, 0, 4, 9, 0, 0]),
    ]
    for ops, args in tests:
        print("heap  :", run(FreqStackHeap, ops, args))
        print("groups:", run(FreqStack, ops, args))
        print("---")

"""
Syntax notes (Python):
- defaultdict(list) creates an empty stack the first time a frequency is used.
- heapq is a min-heap: push (-freq, -index, value) to pop the largest freq, then the latest push.
- heappop(...)[2] takes the value field of the popped tuple.
"""
