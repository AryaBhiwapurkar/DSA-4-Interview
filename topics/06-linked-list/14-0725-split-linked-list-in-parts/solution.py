"""
0725. Split Linked List in Parts  |  Medium  |  Linked List
Link: https://leetcode.com/problems/split-linked-list-in-parts/

Problem: Split a list into k consecutive parts, sizes differing by at most 1,
         earlier parts not smaller. Empty parts are None.

Examples:
  [1,2,3], k=5                  -> [[1],[2],[3],[],[]]
  [1,2,3,4,5,6,7,8,9,10], k=3   -> [[1,2,3,4],[5,6,7],[8,9,10]]
  [], k=2                       -> [[],[]]
  [1,2,3,4], k=3                -> [[1,2],[3],[4]]

Approaches:
  1. Copy values, build new lists   O(n + k) time, O(n) space
  2. Count + cut in place  ⭐       O(n + k) time, O(1) extra   <- go-to
"""

from typing import Optional


class ListNode:
    def __init__(self, val: int = 0, next: Optional["ListNode"] = None):
        self.val = val
        self.next = next


# ---------- Approach 1: Copy Values, Build New Lists ----------
def split_list_to_parts_copy(head: Optional[ListNode], k: int) -> list[Optional[ListNode]]:
    vals = []
    while head:
        vals.append(head.val)
        head = head.next
    base, extra = divmod(len(vals), k)
    parts, idx = [], 0
    for i in range(k):
        size = base + (i < extra)
        parts.append(build(vals[idx:idx + size]))
        idx += size
    return parts


# ---------- Approach 2: Count + Cut in Place ⭐ ----------
def split_list_to_parts(head: Optional[ListNode], k: int) -> list[Optional[ListNode]]:
    n, p = 0, head
    while p:
        n += 1
        p = p.next
    base, extra = divmod(n, k)  # first `extra` parts get one more node
    parts: list[Optional[ListNode]] = [None] * k
    cur = head
    for i in range(k):
        if not cur:
            break
        parts[i] = cur
        for _ in range(base + (i < extra) - 1):  # move to this part's last node
            cur = cur.next
        cur.next, cur = None, cur.next  # cut, then continue from the saved next
    return parts


# ---------- Driver ----------
def build(vals: list[int]) -> Optional[ListNode]:
    dummy = tail = ListNode()
    for v in vals:
        tail.next = ListNode(v)
        tail = tail.next
    return dummy.next


def to_list(head: Optional[ListNode]) -> list[int]:
    out = []
    while head:
        out.append(head.val)
        head = head.next
    return out


if __name__ == "__main__":
    tests = [([1, 2, 3], 5), ([1, 2, 3, 4, 5, 6, 7, 8, 9, 10], 3), ([], 2), ([1, 2, 3, 4], 3)]
    for v, k in tests:
        print("copy:", [to_list(p) for p in split_list_to_parts_copy(build(v), k)])
        print("cut :", [to_list(p) for p in split_list_to_parts(build(v), k)])
        print("---")

"""
Syntax notes (Python):
- divmod(n, k) returns (n // k, n % k) in one call.
- base + (i < extra): True counts as 1 in arithmetic.
- cur.next, cur = None, cur.next evaluates the right side first, so the old next is kept.
"""
