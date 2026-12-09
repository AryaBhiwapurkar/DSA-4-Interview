"""
1123. Lowest Common Ancestor of Deepest Leaves  |  Medium  |  Trees
Link: https://leetcode.com/problems/lowest-common-ancestor-of-deepest-leaves/

Problem: Return the LCA of all the deepest leaves (printed as its subtree).

Examples:
  [3,5,1,6,2,0,8,null,null,7,4]  -> [2,7,4]
  [1]                            -> [1]
  [0,1,3,null,2]                 -> [2]
  [1,2,3]                        -> [1,2,3]
  [1,2,null,3,4]                 -> [2,3,4]

Approaches:
  1. Walk down, recomputing heights   O(n*h) time, O(h) space
  2. Postorder (height, lca)  ⭐      O(n) time, O(h) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Walk Down, Recomputing Heights ----------
def height(n: Optional[TreeNode]) -> int:
    return 1 + max(height(n.left), height(n.right)) if n else 0


def lca_deepest_leaves_walk(root: TreeNode) -> TreeNode:
    while True:
        hl, hr = height(root.left), height(root.right)
        if hl == hr:  # deepest leaves on both sides (or a leaf)
            return root
        root = root.left if hl > hr else root.right


# ---------- Approach 2: Postorder (height, lca) ⭐ ----------
def lca_deepest_leaves(root: Optional[TreeNode]) -> Optional[TreeNode]:
    def dfs(n: Optional[TreeNode]) -> tuple[int, Optional[TreeNode]]:
        if not n:
            return 0, None
        hl, l = dfs(n.left)
        hr, r = dfs(n.right)
        if hl > hr:  # all deepest leaves on the left
            return hl + 1, l
        if hr > hl:
            return hr + 1, r
        return hl + 1, n  # tie: this node joins them

    return dfs(root)[1]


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
    for v in [[3, 5, 1, 6, 2, 0, 8, N, N, 7, 4], [1], [0, 1, 3, N, 2], [1, 2, 3], [1, 2, N, 3, 4]]:
        root = build(v)
        print("walk     :", serialize(lca_deepest_leaves_walk(root)))
        print("postorder:", serialize(lca_deepest_leaves(root)))
        print("---")

"""
Syntax notes (Python):
- Return a tuple (height, node) and unpack it: hl, l = dfs(n.left).
- tuple[int, Optional[TreeNode]] is the 3.9+ built-in generic annotation.
- A conditional expression in return: `1 + max(...) if n else 0`.
"""
