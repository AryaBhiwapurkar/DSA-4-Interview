"""
0449. Serialize and Deserialize BST  |  Medium  |  Trees
Link: https://leetcode.com/problems/serialize-and-deserialize-bst/

Problem: Encode a BST to a string and decode it back; keep it compact.

Examples (encoded string, then the decoded tree in level order):
  [2,1,3]               -> generic "2,1,#,#,3,#,#"  bst "2,1,3"         -> [2,1,3]
  []                    -> generic "#"              bst ""              -> []
  [5,3,6,2,4,null,7]    -> bst "5,3,2,4,6,7"                            -> [5,3,6,2,4,null,7]
  [1,null,2,null,3]     -> bst "1,2,3"                                  -> [1,null,2,null,3]

Approaches:
  1. Preorder with null markers (generic)     O(n) time, O(n) space
  2. Preorder values + bounded rebuild  ⭐    O(n) time, O(n) space   <- go-to
"""

from collections import deque
from math import inf
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Preorder with Null Markers ----------
def serialize_generic(root: Optional[TreeNode]) -> str:
    out: list[str] = []

    def enc(n: Optional[TreeNode]) -> None:
        if not n:
            out.append("#")
            return
        out.append(str(n.val))
        enc(n.left)
        enc(n.right)

    enc(root)
    return ",".join(out)


def deserialize_generic(s: str) -> Optional[TreeNode]:
    it = iter(s.split(","))

    def dec() -> Optional[TreeNode]:
        t = next(it)
        if t == "#":
            return None
        n = TreeNode(int(t))
        n.left = dec()
        n.right = dec()
        return n

    return dec()


# ---------- Approach 2: Preorder Values + Bounded Rebuild ⭐ ----------
def serialize(root: Optional[TreeNode]) -> str:
    out: list[str] = []

    def enc(n: Optional[TreeNode]) -> None:
        if n:  # no null markers
            out.append(str(n.val))
            enc(n.left)
            enc(n.right)

    enc(root)
    return ",".join(out)


def deserialize(s: str) -> Optional[TreeNode]:
    vals = [int(t) for t in s.split(",")] if s else []
    i = 0

    def dec(lo: float, hi: float) -> Optional[TreeNode]:
        nonlocal i
        if i == len(vals) or not lo < vals[i] < hi:  # doesn't belong here
            return None
        n = TreeNode(vals[i])
        i += 1
        n.left = dec(lo, n.val)
        n.right = dec(n.val, hi)
        return n

    return dec(-inf, inf)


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


def level_order(root: Optional[TreeNode]) -> str:  # level order, trailing nulls trimmed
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
    for v in [[2, 1, 3], [], [5, 3, 6, 2, 4, N, 7], [1, N, 2, N, 3]]:
        root = build(v)
        g, b = serialize_generic(root), serialize(root)
        print(f'generic: "{g}" ->', level_order(deserialize_generic(g)))
        print(f'bst    : "{b}" ->', level_order(deserialize(b)))
        print("---")

"""
Syntax notes (Python):
- "".split(",") returns [""], not [], so guard the empty encoding.
- iter(list) + next(it) gives a shared read position without an index variable.
- lo < vals[i] < hi is a chained comparison; -inf / inf are open bounds.
"""
