"""
0889. Construct Binary Tree from Preorder and Postorder Traversal  |  Medium  |  Trees
Link: https://leetcode.com/problems/construct-binary-tree-from-preorder-and-postorder-traversal/

Problem: Rebuild a tree (distinct values) from preorder + postorder; any
         valid tree is accepted (single children are placed on the left).

Examples:
  pre [1,2,4,5,3,6,7], post [4,5,2,6,7,3,1]   -> [1,2,3,4,5,6,7]
  pre [1],             post [1]               -> [1]
  pre [1,2,3],         post [3,2,1]           -> [1,2,null,3]
  pre [2,1,3],         post [1,3,2]           -> [2,1,3]

Approaches:
  1. Recursion with a linear search   O(n^2) time, O(n) space
  2. Recursion with an index map  ⭐  O(n) time, O(n) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Recursion with a Linear Search ----------
def construct_from_pre_post_linear(pre: list[int], post: list[int]) -> Optional[TreeNode]:
    def build(pre_l: int, pre_r: int, post_l: int) -> Optional[TreeNode]:
        if pre_l > pre_r:
            return None
        root = TreeNode(pre[pre_l])
        if pre_l == pre_r:  # leaf: no pre[pre_l + 1] to read
            return root
        idx = post.index(pre[pre_l + 1], post_l)  # left child's position in postorder
        size = idx - post_l + 1
        root.left = build(pre_l + 1, pre_l + size, post_l)
        root.right = build(pre_l + size + 1, pre_r, idx + 1)
        return root

    return build(0, len(pre) - 1, 0)


# ---------- Approach 2: Recursion with an Index Map ⭐ ----------
def construct_from_pre_post(preorder: list[int], postorder: list[int]) -> Optional[TreeNode]:
    at = {v: i for i, v in enumerate(postorder)}

    def build(pre_l: int, pre_r: int, post_l: int) -> Optional[TreeNode]:
        if pre_l > pre_r:
            return None
        root = TreeNode(preorder[pre_l])
        if pre_l == pre_r:
            return root
        idx = at[preorder[pre_l + 1]]  # O(1) lookup
        size = idx - post_l + 1  # the left root is last in its postorder block
        root.left = build(pre_l + 1, pre_l + size, post_l)
        root.right = build(pre_l + size + 1, pre_r, idx + 1)
        return root

    return build(0, len(preorder) - 1, 0)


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
    tests = [([1, 2, 4, 5, 3, 6, 7], [4, 5, 2, 6, 7, 3, 1]), ([1], [1]), ([1, 2, 3], [3, 2, 1]), ([2, 1, 3], [1, 3, 2])]
    for pre, post in tests:
        print("linear  :", serialize(construct_from_pre_post_linear(pre, post)))
        print("indexMap:", serialize(construct_from_pre_post(pre, post)))
        print("---")

"""
Syntax notes (Python):
- list.index(x, start) searches from `start`: a linear scan.
- {v: i for i, v in enumerate(a)} builds a value -> index map in one line.
- Index ranges instead of slices avoid copying lists at each level.
"""
