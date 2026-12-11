"""
1721. Swapping Nodes in a Linked List  |  Medium  |  Linked List
Link: https://leetcode.com/problems/swapping-nodes-in-a-linked-list/

Problem: Swap the values of the k-th node from the start and the k-th node
         from the end (1-indexed).

Examples:
  [1,2,3,4,5], k=2               -> [1,4,3,2,5]
  [7,9,6,6,7,8,3,0,9,5], k=5     -> [7,9,6,6,8,7,3,0,9,5]
  [1], k=1                       -> [1]
  [1,2], k=1                     -> [2,1]
  [1,2,3], k=2                   -> [1,2,3]

Approaches:
  1. Count length, then walk twice   O(n) time, O(1) space
  2. One pass with a gap pointer ⭐  O(n) time, O(1) space   <- go-to
"""

from typing import Optional


class ListNode:
    def __init__(self, val: int = 0, next: Optional["ListNode"] = None):
        self.val = val
        self.next = next


# ---------- Approach 1: Count Length, Then Walk Twice ----------
def swap_nodes_two_pass(head: ListNode, k: int) -> ListNode:
    n, p = 0, head
    while p:
        n += 1
        p = p.next
    a = b = head
    for _ in range(k - 1):
        a = a.next
    for _ in range(n - k):  # k-th from end = (n-k+1)-th from start
        b = b.next
    a.val, b.val = b.val, a.val
    return head


# ---------- Approach 2: One Pass with a Gap Pointer ⭐ ----------
def swap_nodes(head: ListNode, k: int) -> ListNode:
    front = head
    for _ in range(k - 1):  # node k from the start
        front = front.next
    first, back = front, head
    while front.next:  # keep the k-1 gap until front is the last node
        front, back = front.next, back.next
    first.val, back.val = back.val, first.val
    return head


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
    tests = [([1, 2, 3, 4, 5], 2), ([7, 9, 6, 6, 7, 8, 3, 0, 9, 5], 5), ([1], 1), ([1, 2], 1), ([1, 2, 3], 2)]
    for v, k in tests:
        print("twoPass:", to_list(swap_nodes_two_pass(build(v), k)))
        print("gap    :", to_list(swap_nodes(build(v), k)))
        print("---")

"""
Syntax notes (Python):
- a.val, b.val = b.val, a.val swaps through attributes in one line.
- a = b = head makes two names for the same starting node.
- for _ in range(k - 1) takes k-1 steps; _ marks an unused loop variable.
"""
