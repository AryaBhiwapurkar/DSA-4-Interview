"""
0865. Smallest Subtree with all the Deepest Nodes  |  Medium  |  Trees
Link: https://leetcode.com/problems/smallest-subtree-with-all-the-deepest-nodes/

Problem: Root of the smallest subtree containing all deepest nodes (= LCA of the deepest nodes).

Examples:
  [3,5,1,6,2,0,8,null,null,7,4]   -> [2,7,4]
  [1]                             -> [1]
  [0,1,3,null,2]                  -> [2]
  [1,2,3]                         -> [1,2,3]

Approaches:
  1. Two passes (depth map + LCA)          O(n) time, O(n) space
  2. Postorder returning (height, node) ⭐ O(n) time, O(h) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Two Passes (Depth Map + LCA) ----------
def subtree_with_all_deepest_two_pass(root: Optional[TreeNode]) -> Optional[TreeNode]:
    depth: dict[TreeNode, int] = {}

    def mark(n: Optional[TreeNode], d: int) -> None:
        if n:
            depth[n] = d
            mark(n.left, d + 1)
            mark(n.right, d + 1)

    mark(root, 0)
    max_d = max(depth.values())

    def lca(n: Optional[TreeNode]) -> Optional[TreeNode]:
        if not n or depth[n] == max_d:  # a deepest node answers for itself
            return n
        l, r = lca(n.left), lca(n.right)
        if l and r:  # deepest nodes on both sides
            return n
        return l or r

    return lca(root)


# ---------- Approach 2: Postorder Returning (Height, Node) ⭐ ----------
def subtree_with_all_deepest(root: Optional[TreeNode]) -> Optional[TreeNode]:
    def go(n: Optional[TreeNode]) -> tuple[int, Optional[TreeNode]]:
        if not n:
            return 0, None
        lh, lc = go(n.left)
        rh, rc = go(n.right)
        if lh == rh:  # both sides reach the deepest level
            return lh + 1, n
        return (lh + 1, lc) if lh > rh else (rh + 1, rc)

    return go(root)[1]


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
    for v in [[3, 5, 1, 6, 2, 0, 8, N, N, 7, 4], [1], [0, 1, 3, N, 2], [1, 2, 3]]:
        root = build(v)
        print("twoPass  :", serialize(subtree_with_all_deepest_two_pass(root)))
        print("postorder:", serialize(subtree_with_all_deepest(root)))
        print("---")

"""
Syntax notes (Python):
- Returning `0, None` builds a tuple; `lh, lc = go(...)` unpacks it.
- Objects without __eq__ hash by identity, so TreeNode works as a dict key.
- `l or r` returns the first truthy value (the non-None side).
"""
