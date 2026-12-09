"""
0897. Increasing Order Search Tree  |  Easy  |  Trees
Link: https://leetcode.com/problems/increasing-order-search-tree/

Problem: Rearrange a BST into a right-only chain in increasing order.

Examples:
  [5,3,6,2,4,null,8,1,null,null,null,7,9]  -> [1,null,2,null,3,null,4,null,5,null,6,null,7,null,8,null,9]
  [5,1,7]                                  -> [1,null,5,null,7]
  [1]                                      -> [1]
  [2,1,3]                                  -> [1,null,2,null,3]
  [3,2,null,1]                             -> [1,null,2,null,3]

Approaches:
  1. Collect values, build a new chain   O(n) time, O(n) space
  2. Inorder relinking  ⭐               O(n) time, O(h) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Collect Values, Build a New Chain ----------
def increasing_bst_new(root: Optional[TreeNode]) -> Optional[TreeNode]:
    vals: list[int] = []

    def collect(n: Optional[TreeNode]) -> None:
        if n:
            collect(n.left)
            vals.append(n.val)
            collect(n.right)

    collect(root)
    dummy = t = TreeNode()
    for v in vals:
        t.right = TreeNode(v)
        t = t.right
    return dummy.right


# ---------- Approach 2: Inorder Relinking ⭐ ----------
def increasing_bst(root: Optional[TreeNode]) -> Optional[TreeNode]:
    dummy = TreeNode()
    tail = dummy

    def relink(n: Optional[TreeNode]) -> None:
        nonlocal tail
        if not n:
            return
        relink(n.left)
        n.left = None  # only after the left subtree is done
        tail.right = n
        tail = n
        relink(n.right)  # n.right is still the original child here

    relink(root)
    return dummy.right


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
    for v in [[5, 3, 6, 2, 4, N, 8, 1, N, N, N, 7, 9], [5, 1, 7], [1], [2, 1, 3], [3, 2, N, 1]]:
        print("newChain:", serialize(increasing_bst_new(build(v))))
        print("relink  :", serialize(increasing_bst(build(v))))
        print("---")

"""
Syntax notes (Python):
- nonlocal tail lets the nested function move the shared tail.
- dummy = t = TreeNode() starts a chain behind a sentinel.
- `if n:` before recursing replaces an explicit null check at the top.
"""
