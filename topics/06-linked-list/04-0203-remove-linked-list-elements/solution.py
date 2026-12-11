"""
0203. Remove Linked List Elements  |  Easy  |  Linked List
Link: https://leetcode.com/problems/remove-linked-list-elements/

Problem: Remove every node whose value equals val; return the new head.

Examples:
  [1,2,6,3,4,5,6], val=6   -> [1,2,3,4,5]
  [], val=1                -> []
  [7,7,7,7], val=7         -> []
  [1,7,7,2,7], val=7       -> [1,2]

Approaches:
  1. Recursion                        O(n) time, O(n) space
  2. Dummy head + iterative scan  ⭐  O(n) time, O(1) space   <- go-to
"""

from typing import Optional


class ListNode:
    def __init__(self, val: int = 0, next: Optional["ListNode"] = None):
        self.val = val
        self.next = next


# ---------- Approach 1: Recursion ----------
def remove_elements_recursive(head: Optional[ListNode], val: int) -> Optional[ListNode]:
    if not head:
        return None
    head.next = remove_elements_recursive(head.next, val)  # clean the tail first
    return head.next if head.val == val else head


# ---------- Approach 2: Dummy Head + Iterative Scan ⭐ ----------
def remove_elements(head: Optional[ListNode], val: int) -> Optional[ListNode]:
    dummy = ListNode(0, head)  # gives the head a predecessor
    prev = dummy
    while prev.next:
        if prev.next.val == val:
            prev.next = prev.next.next  # don't advance: recheck new next
        else:
            prev = prev.next
    return dummy.next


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
    tests = [([1, 2, 6, 3, 4, 5, 6], 6), ([], 1), ([7, 7, 7, 7], 7), ([1, 7, 7, 2, 7], 7)]
    for v, val in tests:
        print("recursive:", to_list(remove_elements_recursive(build(v), val)))
        print("dummy    :", to_list(remove_elements(build(v), val)))
        print("---")

"""
Syntax notes (Python):
- dummy = tail = ListNode() binds two names to the same new node.
- Optional["ListNode"] (a string) lets the class refer to itself in hints.
- No manual freeing: unlinked nodes are garbage-collected.
"""
