"""
0094. Binary Tree Inorder Traversal  |  Easy  |  Trees
Link: https://leetcode.com/problems/binary-tree-inorder-traversal/

Problem: Return the node values in inorder (left, node, right).

Examples:
  [1,null,2,3]                       -> [1,3,2]
  [1,2,3,4,5,null,8,null,null,6,7,9] -> [4,2,6,5,7,1,3,9,8]
  []                                 -> []
  [1]                                -> [1]
  [3,2,null,1]                       -> [1,2,3]

Approaches:
  1. Recursive              O(n) time, O(h) space
  2. Iterative stack  ⭐    O(n) time, O(h) space   <- go-to
  3. Morris traversal       O(n) time, O(1) space
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Recursive ----------
def inorder_traversal_recursive(root: Optional[TreeNode]) -> list[int]:
    out: list[int] = []

    def go(n: Optional[TreeNode]) -> None:
        if n:
            go(n.left)
            out.append(n.val)
            go(n.right)

    go(root)
    return out


# ---------- Approach 2: Iterative Stack ⭐ ----------
def inorder_traversal(root: Optional[TreeNode]) -> list[int]:
    out, st, cur = [], [], root
    while cur or st:  # cur: subtree still to walk
        while cur:  # left spine
            st.append(cur)
            cur = cur.left
        cur = st.pop()
        out.append(cur.val)
        cur = cur.right
    return out


# ---------- Approach 3: Morris Traversal ----------
def inorder_traversal_morris(root: Optional[TreeNode]) -> list[int]:
    out, cur = [], root
    while cur:
        if not cur.left:
            out.append(cur.val)
            cur = cur.right
            continue
        pred = cur.left
        while pred.right and pred.right is not cur:
            pred = pred.right
        if not pred.right:  # first visit: thread back, go left
            pred.right = cur
            cur = cur.left
        else:  # second visit: undo thread, record
            pred.right = None
            out.append(cur.val)
            cur = cur.right
    return out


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


if __name__ == "__main__":
    N = None
    for v in [[1, N, 2, 3], [1, 2, 3, 4, 5, N, 8, N, N, 6, 7, 9], [], [1], [3, 2, N, 1]]:
        root = build(v)
        print("recursive:", inorder_traversal_recursive(root))
        print("stack    :", inorder_traversal(root))
        print("morris   :", inorder_traversal_morris(root))  # restores the tree
        print("---")

"""
Syntax notes (Python):
- `while cur or st:` is truthy while there is a subtree or a pending ancestor.
- Use `is not` to compare node identity (pred.right is not cur), not ==.
- A nested def appending to an outer list needs no nonlocal (mutation, not rebinding).
"""
