"""
1382. Balance a Binary Search Tree  |  Medium  |  Trees
Link: https://leetcode.com/problems/balance-a-binary-search-tree/

Problem: Return a height-balanced BST with the same values (any valid one).
         Here: lower middle (l + r) // 2 as root.

Examples:
  [1,null,2,null,3,null,4]   -> [2,1,3,null,null,null,4]
  [2,1,3]                    -> [2,1,3]
  [1]                        -> [1]
  [3,2,null,1]               -> [2,1,3]

Approaches:
  1. Inorder values + new nodes   O(n) time, O(n) space
  2. Inorder nodes + relink  ⭐   O(n) time, O(n) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


def inorder_nodes(root: Optional[TreeNode]) -> list[TreeNode]:  # iterative: safe on long chains
    out, st, cur = [], [], root
    while cur or st:
        while cur:
            st.append(cur)
            cur = cur.left
        cur = st.pop()
        out.append(cur)
        cur = cur.right
    return out


# ---------- Approach 1: Inorder Values + New Nodes ----------
def balance_bst_new(root: Optional[TreeNode]) -> Optional[TreeNode]:
    vals = [n.val for n in inorder_nodes(root)]

    def build(l: int, r: int) -> Optional[TreeNode]:
        if l > r:
            return None
        m = (l + r) // 2
        return TreeNode(vals[m], build(l, m - 1), build(m + 1, r))

    return build(0, len(vals) - 1)


# ---------- Approach 2: Inorder Nodes + Relink ⭐ ----------
def balance_bst(root: Optional[TreeNode]) -> Optional[TreeNode]:
    nodes = inorder_nodes(root)

    def relink(l: int, r: int) -> Optional[TreeNode]:
        if l > r:
            return None
        m = (l + r) // 2
        n = nodes[m]
        n.left = relink(l, m - 1)  # always overwrite both children
        n.right = relink(m + 1, r)
        return n

    return relink(0, len(nodes) - 1)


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
    for v in [[1, N, 2, N, 3, N, 4], [2, 1, 3], [1], [3, 2, N, 1]]:
        print("newNodes:", serialize(balance_bst_new(build(v))))
        print("relink  :", serialize(balance_bst(build(v))))
        print("---")

"""
Syntax notes (Python):
- Iterative inorder avoids RecursionError on a 10^4-node chain (default limit 1000).
- The rebuild recursion is only O(log n) deep, so recursion is fine there.
- [n.val for n in nodes] turns the node list into values.
"""
