"""
0232. Implement Queue using Stacks  |  Easy  |  Stack
Link: https://leetcode.com/problems/implement-queue-using-stacks/

Problem: FIFO queue (push, pop, peek, empty) using only stack operations.
         pop/peek are only called on a non-empty queue.

Examples:
  push 1, push 2, peek, pop, empty                      -> [null,null,null,1,1,false]
  push 1, push 2, pop, push 3, pop, pop, empty          -> [null,null,null,1,null,2,3,true]

Approaches:
  1. One stack kept in queue order   O(n) push, O(1) pop/peek, O(n) space
  2. Inbox / outbox stacks  ⭐       amortized O(1) per op, O(n) space   <- go-to
"""


# ---------- Approach 1: One Stack Kept in Queue Order ----------
class MyQueueCopy:
    def __init__(self) -> None:
        self.st: list[int] = []  # st[-1] is always the front

    def push(self, x: int) -> None:
        tmp = []
        while self.st:
            tmp.append(self.st.pop())
        self.st.append(x)
        while tmp:
            self.st.append(tmp.pop())

    def pop(self) -> int:
        return self.st.pop()

    def peek(self) -> int:
        return self.st[-1]

    def empty(self) -> bool:
        return not self.st


# ---------- Approach 2: Inbox / Outbox Stacks ⭐ ----------
class MyQueue:
    def __init__(self) -> None:
        self.inbox: list[int] = []
        self.outbox: list[int] = []

    def _pour(self) -> None:
        if not self.outbox:  # only when outbox is empty, or FIFO breaks
            while self.inbox:
                self.outbox.append(self.inbox.pop())

    def push(self, x: int) -> None:
        self.inbox.append(x)

    def pop(self) -> int:
        self._pour()
        return self.outbox.pop()

    def peek(self) -> int:
        self._pour()
        return self.outbox[-1]

    def empty(self) -> bool:
        return not self.inbox and not self.outbox


# ---------- Driver ----------
def run(cls: type, ops: list[str], args: list[int]) -> str:
    q = cls()  # ops[0] is the constructor
    out = ["null"]
    for op, a in zip(ops[1:], args[1:]):
        if op == "push":
            q.push(a)
            out.append("null")
        elif op == "pop":
            out.append(str(q.pop()))
        elif op == "peek":
            out.append(str(q.peek()))
        else:
            out.append(str(q.empty()).lower())
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    tests = [
        (["MyQueue", "push", "push", "peek", "pop", "empty"], [0, 1, 2, 0, 0, 0]),
        (["MyQueue", "push", "push", "pop", "push", "pop", "pop", "empty"], [0, 1, 2, 0, 3, 0, 0, 0]),
    ]
    for ops, args in tests:
        print("copy  :", run(MyQueueCopy, ops, args))
        print("inOut :", run(MyQueue, ops, args))
        print("---")

"""
Syntax notes (Python):
- A list is a stack: append() pushes, pop() pops the top, [-1] peeks.
- `not a and not b` is True only when both lists are empty.
- A leading underscore (_pour) marks a helper as internal by convention.
"""
