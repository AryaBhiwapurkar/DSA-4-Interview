"""
0783. Minimum Distance Between BST Nodes  |  Easy  |  Trees
Link: https://leetcode.com/problems/minimum-distance-between-bst-nodes/

Problem: Minimum difference between values of any two nodes in a BST.

Examples:
  [4,2,6,1,3]                    -> 1
  [1,0,48,null,null,12,49]       -> 1
  [90,69,null,49,89,null,52]     -> 1
  [2,1]                          -> 1
  [10,5,15]                      -> 5

Approaches:
  1. Collect, sort, compare neighbours   O(n log n) time, O(n) space
  2. Inorder with prev  ⭐               O(n) time, O(h) space   <- go-to
"""

from collections import deque
from math import inf
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Collect, Sort, Compare Neighbours ----------
def min_diff_in_bst_sort(root: Optional[TreeNode]) -> int:
    v, st = [], [root]
    while st:
        n = st.pop()
        if n:
            v.append(n.val)
            st += [n.left, n.right]
    v.sort()
    return min(b - a for a, b in zip(v, v[1:]))


# ---------- Approach 2: Inorder with Prev ⭐ ----------
def min_diff_in_bst(root: Optional[TreeNode]) -> int:
    prev, best = None, inf

    def inorder(n: Optional[TreeNode]) -> None:
        nonlocal prev, best
        if not n:
            return
        inorder(n.left)
        if prev is not None:  # None = no previous value yet
            best = min(best, n.val - prev)
        prev = n.val
        inorder(n.right)

    inorder(root)
    return int(best)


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
    for v in [[4, 2, 6, 1, 3], [1, 0, 48, N, N, 12, 49], [90, 69, N, 49, 89, N, 52], [2, 1], [10, 5, 15]]:
        root = build(v)
        print("sort   :", min_diff_in_bst_sort(root))
        print("inorder:", min_diff_in_bst(root))
        print("---")

"""
Syntax notes (Python):
- `prev is not None` distinguishes "no value yet" from a real 0.
- zip(v, v[1:]) pairs each element with its neighbour.
- nonlocal prev, best rebinds two outer variables from the nested function.
"""
