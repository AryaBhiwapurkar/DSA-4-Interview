"""
0701. Insert into a Binary Search Tree  |  Medium  |  Trees
Link: https://leetcode.com/problems/insert-into-a-binary-search-tree/

Problem: Insert a new (absent) value into a BST and return the root.

Examples:
  [4,2,7,1,3], 5                                   -> [4,2,7,1,3,5]
  [40,20,60,10,30,50,70], 25                       -> [40,20,60,10,30,50,70,null,null,25]
  [4,2,7,1,3,null,null,null,null,null,null], 5     -> [4,2,7,1,3,5]
  [], 5                                            -> [5]

Approaches:
  1. Recursive                  O(h) time, O(h) space
  2. Iterative descent  ⭐      O(h) time, O(1) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Recursive ----------
def insert_into_bst_recursive(root: Optional[TreeNode], val: int) -> TreeNode:
    if not root:
        return TreeNode(val)
    if val < root.val:
        root.left = insert_into_bst_recursive(root.left, val)  # reassign the child
    else:
        root.right = insert_into_bst_recursive(root.right, val)
    return root


# ---------- Approach 2: Iterative Descent ⭐ ----------
def insert_into_bst(root: Optional[TreeNode], val: int) -> TreeNode:
    if not root:
        return TreeNode(val)
    cur = root
    while True:
        if val < cur.val:
            if not cur.left:
                cur.left = TreeNode(val)
                break
            cur = cur.left
        else:
            if not cur.right:
                cur.right = TreeNode(val)
                break
            cur = cur.right
    return root


# ---------- Driver ----------
def build(vals: list[Optional[int]]) -> Optional[TreeNode]:  # LeetCode level order
    if not vals or vals[0] is None:
        return None
    root = TreeNode(vals[0])
    q = deque([root])
    for i in range(1, len(vals), 2):
        n = q.popleft()
        if vals[i] is not None:
            n.left = TreeNode(vals[i])
            q.append(n.left)
        if i + 1 < len(vals) and vals[i + 1] is not None:
            n.right = TreeNode(vals[i + 1])
            q.append(n.right)
    return root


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
    N = None
    tests = [([4, 2, 7, 1, 3], 5), ([40, 20, 60, 10, 30, 50, 70], 25),
             ([4, 2, 7, 1, 3, N, N, N, N, N, N], 5), ([], 5)]
    for v, x in tests:  # both mutate: fresh tree each
        print("recursive:", serialize(insert_into_bst_recursive(build(v), x)))
        print("iterative:", serialize(insert_into_bst(build(v), x)))
        print("---")

"""
Syntax notes (Python):
- Python has no reference-to-attribute, so the iterative loop checks left and right explicitly.
- `if not cur.left:` tests for None (TreeNode objects are always truthy).
- deque.extend([a, b]) queues both children at once in serialize.
"""
