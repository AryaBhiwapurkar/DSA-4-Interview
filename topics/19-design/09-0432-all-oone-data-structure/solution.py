"""
0432. All O`one Data Structure  |  Hard  |  Design
Link: https://leetcode.com/problems/all-oone-data-structure/

Problem: String counts with inc(key), dec(key) (key exists; removed at 0),
         getMaxKey(), getMinKey() ("" when empty), all O(1).

Examples:
  inc hello, inc hello, getMax, getMin, inc leet, getMax, getMin
    -> [null,null,null,"hello","hello",null,"hello","leet"]
  inc a, inc b, inc b, dec b, dec b, getMax, getMin, dec a, getMax
    -> [null,null,null,null,null,null,"a","a",null,""]
  inc x, inc y, inc y, inc z x3, getMax, getMin, dec z x3, getMax, getMin
    -> [null,null,null,null,null,null,null,"z","x",null,null,null,"y","x"]

Approaches:
  1. Count map + scan                     O(1) inc/dec, O(n) getters
  2. Doubly linked list of buckets  ⭐    O(1) everything, O(n) space   <- go-to
"""

from __future__ import annotations


# ---------- Approach 1: Count Map + Scan ----------
class AllOneScan:
    def __init__(self) -> None:
        self.cnt: dict[str, int] = {}

    def inc(self, key: str) -> None:
        self.cnt[key] = self.cnt.get(key, 0) + 1

    def dec(self, key: str) -> None:
        self.cnt[key] -= 1
        if self.cnt[key] == 0:
            del self.cnt[key]

    def getMaxKey(self) -> str:
        return max(self.cnt, key=self.cnt.get, default="")

    def getMinKey(self) -> str:
        return min(self.cnt, key=self.cnt.get, default="")


# ---------- Approach 2: Doubly Linked List of Buckets ⭐ ----------
class Bucket:
    __slots__ = ("count", "keys", "prev", "next")

    def __init__(self, count: int) -> None:
        self.count = count
        self.keys: set[str] = set()
        self.prev: Bucket | None = None
        self.next: Bucket | None = None


class AllOne:
    def __init__(self) -> None:
        self.head, self.tail = Bucket(0), Bucket(0)  # sentinels; head acts as "count 0"
        self.head.next, self.tail.prev = self.tail, self.head
        self.where: dict[str, Bucket] = {}

    def _insert_after(self, node: Bucket, count: int) -> Bucket:
        new = Bucket(count)
        new.prev, new.next = node, node.next
        node.next.prev = new
        node.next = new
        return new

    def _drop_if_empty(self, node: Bucket) -> None:
        if node is not self.head and not node.keys:
            node.prev.next, node.next.prev = node.next, node.prev

    def inc(self, key: str) -> None:
        cur = self.where.get(key, self.head)  # a new key starts from the "count 0" head
        nxt = cur.next
        if nxt is self.tail or nxt.count != cur.count + 1:
            nxt = self._insert_after(cur, cur.count + 1)  # new bucket right after cur
        nxt.keys.add(key)
        self.where[key] = nxt
        cur.keys.discard(key)
        self._drop_if_empty(cur)  # remove only after linking the neighbour

    def dec(self, key: str) -> None:
        cur = self.where[key]
        if cur.count == 1:
            del self.where[key]  # count hits 0: key disappears
        else:
            prv = cur.prev
            if prv is self.head or prv.count != cur.count - 1:
                prv = self._insert_after(cur.prev, cur.count - 1)  # new bucket right before cur
            prv.keys.add(key)
            self.where[key] = prv
        cur.keys.discard(key)
        self._drop_if_empty(cur)

    def getMaxKey(self) -> str:
        return next(iter(self.tail.prev.keys)) if self.tail.prev is not self.head else ""

    def getMinKey(self) -> str:
        return next(iter(self.head.next.keys)) if self.head.next is not self.tail else ""


# ---------- Driver ----------
def run(cls: type, ops: list[str], args: list[str]) -> str:
    a, out = cls(), ["null"]
    for op, k in zip(ops[1:], args[1:]):
        if op in ("inc", "dec"):
            getattr(a, op)(k)
            out.append("null")
        else:
            out.append(f'"{getattr(a, op)()}"')
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    tests = [
        (["AllOne", "inc", "inc", "getMaxKey", "getMinKey", "inc", "getMaxKey", "getMinKey"],
         ["", "hello", "hello", "", "", "leet", "", ""]),
        (["AllOne", "inc", "inc", "inc", "dec", "dec", "getMaxKey", "getMinKey", "dec", "getMaxKey"],
         ["", "a", "b", "b", "b", "b", "", "", "a", ""]),
        (["AllOne", "inc", "inc", "inc", "inc", "inc", "inc", "getMaxKey", "getMinKey", "dec", "dec", "dec", "getMaxKey", "getMinKey"],
         ["", "x", "y", "y", "z", "z", "z", "", "", "z", "z", "z", "", ""]),
    ]
    for ops, args in tests:
        print("scan   :", run(AllOneScan, ops, args))
        print("buckets:", run(AllOne, ops, args))
        print("---")

"""
Syntax notes (Python):
- __slots__ fixes a class's attributes: less memory per node and typos raise errors.
- max(d, key=d.get, default="") finds the key with the largest value, "" if d is empty.
- next(iter(some_set)) picks an arbitrary element without removing it.
- from __future__ import annotations lets a class refer to itself in type hints.
"""
