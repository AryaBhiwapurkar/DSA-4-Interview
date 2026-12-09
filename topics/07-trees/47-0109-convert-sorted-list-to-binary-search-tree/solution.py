"""
0109. Convert Sorted List to Binary Search Tree  |  Medium  |  Trees
Link: https://leetcode.com/problems/convert-sorted-list-to-binary-search-tree/

Problem: Build a height-balanced BST from a sorted linked list.
         (All approaches use the upper middle, so they build the same tree.)

Examples:
  [-10,-3,0,5,9]   -> [0,-3,9,-10,null,5]
  []               -> []
  [1]              -> [1]
  [1,2]            -> [2,1]
  [1,2,3,4]        -> [3,2,4,1]

Approaches:
  1. Copy to an array, then LC 108             O(n) time, O(n) space
  2. Fast/slow middle each call                O(n log n) time, O(log n) space
  3. Inorder simulation  ⭐                    O(n) time, O(log n) space   <- go-to
"""

from collections import deque
from typing import Optional


class ListNode:
    def __init__(self, val: int = 0, next: Optional["ListNode"] = None):
        self.val = val
        self.next = next


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Copy to an Array, then LC 108 ----------
def sorted_list_to_bst_array(head: Optional[ListNode]) -> Optional[TreeNode]:
    a = []
    while head:
        a.append(head.val)
        head = head.next

    def build(l: int, r: int) -> Optional[TreeNode]:
        if l > r:
            return None
        mid = (l + r + 1) // 2  # upper middle
        return TreeNode(a[mid], build(l, mid - 1), build(mid + 1, r))

    return build(0, len(a) - 1)


# ---------- Approach 2: Fast/Slow Middle Each Call ----------
def sorted_list_to_bst_middle(head: Optional[ListNode]) -> Optional[TreeNode]:
    def build(h: Optional[ListNode], tail: Optional[ListNode]) -> Optional[TreeNode]:  # [h, tail)
        if h is tail:
            return None
        slow = fast = h
        while fast is not tail and fast.next is not tail:  # slow ends on the upper middle
            slow, fast = slow.next, fast.next.next
        return TreeNode(slow.val, build(h, slow), build(slow.next, tail))

    return build(head, None)


# ---------- Approach 3: Inorder Simulation ⭐ ----------
def sorted_list_to_bst(head: Optional[ListNode]) -> Optional[TreeNode]:
    n, p = 0, head
    while p:
        n, p = n + 1, p.next
    cur = head

    def build(l: int, r: int) -> Optional[TreeNode]:
        nonlocal cur
        if l > r:
            return None
        mid = (l + r + 1) // 2
        left = build(l, mid - 1)  # left subtree consumes first
        root = TreeNode(cur.val, left)
        cur = cur.next  # this list node is used up
        root.right = build(mid + 1, r)
        return root

    return build(0, n - 1)


# ---------- Driver ----------
def build_list(vals: list[int]) -> Optional[ListNode]:
    dummy = tail = ListNode()
    for v in vals:
        tail.next = ListNode(v)
        tail = tail.next
    return dummy.next


def serialize(root: Optional[TreeNode]) -> str:  # level order, trailing nulls trimmed
    out, q = [], deque([root])
    while q:
        n = q.popleft()
        out.append(str(n.val) if n else "null")
        if n:
            q.extend([n.left, n.right])
    while out and out[-1] == "null":
        out.pop()
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    for v in [[-10, -3, 0, 5, 9], [], [1], [1, 2], [1, 2, 3, 4]]:
        head = build_list(v)  # read-only approaches: share one list
        print("array  :", serialize(sorted_list_to_bst_array(head)))
        print("middle :", serialize(sorted_list_to_bst_middle(head)))
        print("inorder:", serialize(sorted_list_to_bst(head)))
        print("---")

"""
Syntax notes (Python):
- nonlocal cur lets the nested build advance the shared list pointer.
- (l + r + 1) // 2 is the upper middle.
- Python evaluates call arguments left to right, but naming `left` first makes the order explicit.
"""
