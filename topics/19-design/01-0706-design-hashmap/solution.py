"""
0706. Design HashMap  |  Easy  |  Design
Link: https://leetcode.com/problems/design-hashmap/

Problem: Build put/get/remove for int keys without a built-in hash table.
         get returns -1 for a missing key.

Examples:
  put(1,1), put(2,2), get(1), get(3), put(2,1), get(2), remove(2), get(2)
    -> [null,null,null,1,-1,null,1,null,-1]
  put(5,50), put(1014,7), get(1014), remove(5), get(5), get(1014)   (5 and 1014 collide mod 1009)
    -> [null,null,null,7,null,-1,7]

Approaches:
  1. Direct-address array      O(1) per op, O(U) space
  2. Separate chaining  ⭐     O(1) average per op, O(B + n) space   <- go-to
"""


# ---------- Approach 1: Direct-address Array ----------
class MyHashMapArray:
    def __init__(self) -> None:
        self.data = [-1] * 1_000_001  # -1 = empty (values are >= 0)

    def put(self, key: int, value: int) -> None:
        self.data[key] = value

    def get(self, key: int) -> int:
        return self.data[key]

    def remove(self, key: int) -> None:
        self.data[key] = -1


# ---------- Approach 2: Separate Chaining ⭐ ----------
class MyHashMap:
    B = 1009  # prime bucket count

    def __init__(self) -> None:
        self.buckets: list[list[list[int]]] = [[] for _ in range(self.B)]  # not [[]] * B

    def put(self, key: int, value: int) -> None:
        b = self.buckets[key % self.B]
        for pair in b:
            if pair[0] == key:
                pair[1] = value  # overwrite, never duplicate
                return
        b.append([key, value])

    def get(self, key: int) -> int:
        for k, v in self.buckets[key % self.B]:
            if k == key:
                return v
        return -1

    def remove(self, key: int) -> None:
        b = self.buckets[key % self.B]
        for i, (k, _) in enumerate(b):
            if k == key:
                b.pop(i)  # stop right after removing
                return


# ---------- Driver ----------
def run(cls: type, ops: list[str], args: list[list[int]]) -> str:
    obj = cls()  # ops[0] is the constructor
    out = ["null"]
    for op, a in zip(ops[1:], args[1:]):
        res = getattr(obj, op)(*a)
        out.append("null" if res is None else str(res))
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    tests = [
        (["MyHashMap", "put", "put", "get", "get", "put", "get", "remove", "get"],
         [[], [1, 1], [2, 2], [1], [3], [2, 1], [2], [2], [2]]),
        (["MyHashMap", "put", "put", "get", "remove", "get", "get"],
         [[], [5, 50], [1014, 7], [1014], [5], [5], [1014]]),
    ]
    for ops, args in tests:
        print("array   :", run(MyHashMapArray, ops, args))
        print("chaining:", run(MyHashMap, ops, args))
        print("---")

"""
Syntax notes (Python):
- [[] for _ in range(B)] makes B separate lists; [[]] * B would share one list.
- Store pairs as [k, v] lists (mutable) so an overwrite is pair[1] = value.
- getattr(obj, op)(*a) calls the method named by the op string with unpacked args.
- 1_000_001: underscores in int literals are just for readability.
"""
