"""
0716. Max Stack  |  Hard  |  Design  (Premium)
Link: https://leetcode.com/problems/max-stack/

Problem: Stack with push, pop, top, peekMax, popMax (removes the top-most max).
         Calls are only made on a non-empty stack.

Examples:
  push 5, push 1, push 5, top, popMax, top, peekMax, pop, top
    -> [null,null,null,null,5,5,1,5,1,5]
  push 1, push 5, push 5, popMax, top, pop, peekMax    (duplicate max)
    -> [null,null,null,null,5,5,5,1]
  push 3, push 1, push 2, popMax, popMax, top          (max deep in the stack)
    -> [null,null,null,null,3,2,1]

Approaches:
  1. Two stacks (value, max-so-far)         O(n) popMax, O(1) others
  2. Stack + max-heap + lazy deletion  ⭐   O(log n) amortized, O(n) space   <- go-to
"""

import heapq


# ---------- Approach 1: Two Stacks (Value, Max-so-far) ----------
class MaxStackTwoStacks:
    def __init__(self) -> None:
        self.st: list[tuple[int, int]] = []  # (value, max of this and below)

    def push(self, x: int) -> None:
        self.st.append((x, max(x, self.st[-1][1]) if self.st else x))

    def pop(self) -> int:
        return self.st.pop()[0]

    def top(self) -> int:
        return self.st[-1][0]

    def peekMax(self) -> int:
        return self.st[-1][1]

    def popMax(self) -> int:
        m = self.peekMax()
        buf = []
        while self.top() != m:  # dig down to the top-most max
            buf.append(self.pop())
        self.pop()
        for x in reversed(buf):  # restore, recomputing maxes
            self.push(x)
        return m


# ---------- Approach 2: Stack + Max-heap + Lazy Deletion ⭐ ----------
class MaxStack:
    def __init__(self) -> None:
        self.st: list[tuple[int, int]] = []  # (value, id) in push order
        self.heap: list[tuple[int, int]] = []  # (-value, -id): max value, then nearest the top
        self.removed: set[int] = set()  # ids deleted through the other view
        self.next_id = 0

    def _clean_stack(self) -> None:
        while self.st[-1][1] in self.removed:
            self.removed.discard(self.st.pop()[1])

    def _clean_heap(self) -> None:
        while -self.heap[0][1] in self.removed:
            self.removed.discard(-heapq.heappop(self.heap)[1])

    def push(self, x: int) -> None:
        self.st.append((x, self.next_id))
        heapq.heappush(self.heap, (-x, -self.next_id))
        self.next_id += 1

    def pop(self) -> int:
        self._clean_stack()
        v, i = self.st.pop()
        self.removed.add(i)  # heap copy is skipped later
        return v

    def top(self) -> int:
        self._clean_stack()
        return self.st[-1][0]

    def peekMax(self) -> int:
        self._clean_heap()
        return -self.heap[0][0]

    def popMax(self) -> int:
        self._clean_heap()
        nv, ni = heapq.heappop(self.heap)
        self.removed.add(-ni)  # stack copy is skipped later
        return -nv


# ---------- Driver ----------
def run(cls: type, ops: list[str], args: list[int]) -> str:
    s = cls()  # ops[0] is the constructor
    out = ["null"]
    for op, a in zip(ops[1:], args[1:]):
        res = s.push(a) if op == "push" else getattr(s, op)()
        out.append("null" if res is None else str(res))
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    tests = [
        (["MaxStack", "push", "push", "push", "top", "popMax", "top", "peekMax", "pop", "top"], [0, 5, 1, 5, 0, 0, 0, 0, 0, 0]),
        (["MaxStack", "push", "push", "push", "popMax", "top", "pop", "peekMax"], [0, 1, 5, 5, 0, 0, 0, 0]),
        (["MaxStack", "push", "push", "push", "popMax", "popMax", "top"], [0, 3, 1, 2, 0, 0, 0]),
    ]
    for ops, args in tests:
        print("twoStacks:", run(MaxStackTwoStacks, ops, args))
        print("heapLazy :", run(MaxStack, ops, args))
        print("---")

"""
Syntax notes (Python):
- heapq is a min-heap: push (-value, -id) to pop the largest value, then the largest id.
- set.discard(x) removes without raising if x is missing (remove() would raise).
- self.st.pop()[0] pops a tuple and takes its first field in one expression.
"""
