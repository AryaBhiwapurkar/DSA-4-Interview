"""
1008. Construct Binary Search Tree from Preorder Traversal  |  Medium  |  Trees
Link: https://leetcode.com/problems/construct-binary-search-tree-from-preorder-traversal/

Problem: Rebuild a BST from its preorder traversal (distinct values).

Examples:
  [8,5,1,7,10,12]   -> [8,5,10,1,7,null,12]
  [1,3]             -> [1,null,3]
  [3,1,2,5,4]       -> [3,1,5,null,2,4]
  [4,2]             -> [4,2]

Approaches:
  1. Insert one by one              O(n*h) time (O(n^2) worst), O(h) space
  2. Upper-bound recursion  ⭐      O(n) time, O(h) space   <- go-to
"""

from collections import deque
from math import inf
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Insert One by One ----------
def bst_from_preorder_insert(preorder: list[int]) -> Optional[TreeNode]:
    def insert(root: Optional[TreeNode], val: int) -> TreeNode:
        if not root:
            return TreeNode(val)
        if val < root.val:
            root.left = insert(root.left, val)
        else:
            root.right = insert(root.right, val)
        return root

    root = None
    for v in preorder:
        root = insert(root, v)
    return root


# ---------- Approach 2: Upper-Bound Recursion ⭐ ----------
def bst_from_preorder(preorder: list[int]) -> Optional[TreeNode]:
    i = 0

    def build(bound: float) -> Optional[TreeNode]:
        nonlocal i
        if i == len(preorder) or preorder[i] > bound:  # next value belongs higher up
            return None
        node = TreeNode(preorder[i])
        i += 1
        node.left = build(node.val)  # left subtree: values below node
        node.right = build(bound)  # right subtree: up to the parent's bound
        return node

    return build(inf)


# ---------- Driver ----------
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
    for p in [[8, 5, 1, 7, 10, 12], [1, 3], [3, 1, 2, 5, 4], [4, 2]]:
        print("insert:", serialize(bst_from_preorder_insert(p)))
        print("bound :", serialize(bst_from_preorder(p)))
        print("---")

"""
Syntax notes (Python):
- nonlocal i lets the nested build advance one shared index.
- math.inf is the root's bound; ints compare fine against a float infinity.
- Rebinding root = insert(root, v) handles the empty-tree start uniformly.
"""
