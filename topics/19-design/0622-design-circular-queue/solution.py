"""
0622. Design Circular Queue  |  Medium  |  Design
Link: https://leetcode.com/problems/design-circular-queue/

Problem: Bounded FIFO queue of capacity k that reuses freed slots:
         enQueue/deQueue (bool), Front/Rear (-1 if empty), isEmpty, isFull.

Examples:
  k=3: enQueue 1,2,3,4, Rear, isFull, deQueue, enQueue 4, Rear
    -> [null,true,true,true,false,3,true,true,true,4]
  k=2: enQueue 1, enQueue 2, deQueue, enQueue 3, Front, Rear      (wrap-around)
    -> [null,true,true,true,true,2,3]
  k=1: deQueue, Front, Rear, isEmpty, enQueue 7, Rear              (empty queue)
    -> [null,false,-1,-1,true,true,7]

Approaches:
  1. Linked list                    O(1) per op, O(k) space
  2. Array + head + count  ⭐       O(1) per op, O(k) space   <- go-to
"""

from __future__ import annotations


# ---------- Approach 1: Linked List ----------
class Node:
    def __init__(self, val: int) -> None:
        self.val = val
        self.next: Node | None = None


class MyCircularQueueList:
    def __init__(self, k: int) -> None:
        self.cap, self.size = k, 0
        self.head: Node | None = None
        self.tail: Node | None = None

    def enQueue(self, v: int) -> bool:
        if self.size == self.cap:
            return False
        n = Node(v)
        if self.tail:
            self.tail.next = n
        else:
            self.head = n
        self.tail = n
        self.size += 1
        return True

    def deQueue(self) -> bool:
        if self.size == 0:
            return False
        self.head = self.head.next
        if self.head is None:  # queue became empty
            self.tail = None
        self.size -= 1
        return True

    def Front(self) -> int:
        return self.head.val if self.size else -1

    def Rear(self) -> int:
        return self.tail.val if self.size else -1

    def isEmpty(self) -> bool:
        return self.size == 0

    def isFull(self) -> bool:
        return self.size == self.cap


# ---------- Approach 2: Array + head + count ⭐ ----------
class MyCircularQueue:
    def __init__(self, k: int) -> None:
        self.a = [0] * k
        self.head = self.count = 0  # count resolves "empty vs full"

    def enQueue(self, v: int) -> bool:
        if self.isFull():
            return False
        self.a[(self.head + self.count) % len(self.a)] = v
        self.count += 1
        return True

    def deQueue(self) -> bool:
        if self.isEmpty():
            return False
        self.head = (self.head + 1) % len(self.a)  # just move head
        self.count -= 1
        return True

    def Front(self) -> int:
        return -1 if self.isEmpty() else self.a[self.head]

    def Rear(self) -> int:
        return -1 if self.isEmpty() else self.a[(self.head + self.count - 1) % len(self.a)]

    def isEmpty(self) -> bool:
        return self.count == 0

    def isFull(self) -> bool:
        return self.count == len(self.a)


# ---------- Driver ----------
def fmt(x: object) -> str:
    return "null" if x is None else str(x).lower()  # True -> true


def run(cls: type, ops: list[str], args: list[list[int]]) -> str:
    obj = cls(*args[0])  # ops[0] is the constructor
    out = ["null"]
    for op, a in zip(ops[1:], args[1:]):
        out.append(fmt(getattr(obj, op)(*a)))
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    tests = [
        (["MyCircularQueue", "enQueue", "enQueue", "enQueue", "enQueue", "Rear", "isFull", "deQueue", "enQueue", "Rear"],
         [[3], [1], [2], [3], [4], [], [], [], [4], []]),
        (["MyCircularQueue", "enQueue", "enQueue", "deQueue", "enQueue", "Front", "Rear"],
         [[2], [1], [2], [], [3], [], []]),
        (["MyCircularQueue", "deQueue", "Front", "Rear", "isEmpty", "enQueue", "Rear"],
         [[1], [], [], [], [], [7], []]),
    ]
    for ops, args in tests:
        print("list :", run(MyCircularQueueList, ops, args))
        print("array:", run(MyCircularQueue, ops, args))
        print("---")

"""
Syntax notes (Python):
- self.head = self.count = 0 is a chained assignment (both ints, so no aliasing issue).
- Python's % is always non-negative for a positive modulus, unlike C++.
- from __future__ import annotations lets a class reference itself in hints (Node | None).
- str(True).lower() prints LeetCode-style true/false.
"""
