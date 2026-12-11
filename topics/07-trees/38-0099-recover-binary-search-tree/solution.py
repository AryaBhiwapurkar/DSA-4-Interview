"""
0099. Recover Binary Search Tree  |  Medium  |  Trees
Link: https://leetcode.com/problems/recover-binary-search-tree/

Problem: Two node values of a BST were swapped; fix the tree in place.

Examples:
  [1,3,null,null,2]   -> [3,1,null,null,2]
  [3,1,4,null,null,2] -> [2,1,4,null,null,3]
  [2,3,1]             -> [2,1,3]
  [1,2]               -> [2,1]

Approaches:
  1. Inorder to array, sort, write back   O(n log n) time, O(n) space
  2. Inorder with prev  ⭐                O(n) time, O(h) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


def inorder_nodes(n: Optional[TreeNode], out: list[TreeNode]) -> list[TreeNode]:
    if n:
        inorder_nodes(n.left, out)
        out.append(n)
        inorder_nodes(n.right, out)
    return out


# ---------- Approach 1: Inorder to Array, Sort, Write Back ----------
def recover_tree_sort(root: Optional[TreeNode]) -> None:
    nodes = inorder_nodes(root, [])
    for node, v in zip(nodes, sorted(n.val for n in nodes)):  # sorted values back in inorder slots
        node.val = v


# ---------- Approach 2: Inorder with Prev ⭐ ----------
def recover_tree(root: Optional[TreeNode]) -> None:
    prev = first = second = None

    def walk(n: Optional[TreeNode]) -> None:
        nonlocal prev, first, second
        if not n:
            return
        walk(n.left)
        if prev and prev.val > n.val:  # a descent in the inorder sequence
            if not first:
                first = prev  # first descent: the bigger value is wrong
            second = n  # last descent: the smaller value is wrong
        prev = n
        walk(n.right)

    walk(root)
    first.val, second.val = second.val, first.val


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
    for v in [[1, 3, N, N, 2], [3, 1, 4, N, N, 2], [2, 3, 1], [1, 2]]:  # both mutate: fresh tree each
        a = build(v)
        recover_tree_sort(a)
        print("sort:", serialize(a))
        b = build(v)
        recover_tree(b)
        print("prev:", serialize(b))
        print("---")

"""
Syntax notes (Python):
- prev = first = second = None chains one value into three names.
- nonlocal lets the nested walk rebind prev/first/second in the outer function.
- a.val, b.val = b.val, a.val swaps attributes in one statement.
"""
