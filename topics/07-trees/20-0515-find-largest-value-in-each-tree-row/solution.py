"""
0515. Find Largest Value in Each Tree Row  |  Medium  |  Trees
Link: https://leetcode.com/problems/find-largest-value-in-each-tree-row/

Problem: Return the largest value on each level, top to bottom.

Examples:
  [1,3,2,5,3,null,9]   -> [1,3,9]
  [1,2,3]              -> [1,3]
  []                   -> []
  [-1,-5,-3]           -> [-1,-3]
  [0,-2147483648]      -> [0,-2147483648]

Approaches:
  1. DFS with depth                O(n) time, O(h) space
  2. BFS with a per-level max  ⭐  O(n) time, O(w) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: DFS with Depth ----------
def largest_values_dfs(root: Optional[TreeNode]) -> list[int]:
    res: list[int] = []

    def dfs(n: Optional[TreeNode], depth: int) -> None:
        if not n:
            return
        if depth == len(res):
            res.append(n.val)  # first node at this depth
        else:
            res[depth] = max(res[depth], n.val)
        dfs(n.left, depth + 1)
        dfs(n.right, depth + 1)

    dfs(root, 0)
    return res


# ---------- Approach 2: BFS with a Per-level Max ⭐ ----------
def largest_values(root: Optional[TreeNode]) -> list[int]:
    if not root:
        return []
    res, q = [], deque([root])
    while q:
        res.append(max(n.val for n in q))  # q holds exactly one level here
        for _ in range(len(q)):
            n = q.popleft()
            if n.left:
                q.append(n.left)
            if n.right:
                q.append(n.right)
    return res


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
    for v in [[1, 3, 2, 5, 3, None, 9], [1, 2, 3], [], [-1, -5, -3], [0, -2**31]]:
        root = build(v)
        print("dfs:", largest_values_dfs(root))
        print("bfs:", largest_values(root))
        print("---")

"""
Syntax notes (Python):
- max(generator) over the deque reads the whole level before it's popped.
- -2**31 parses as -(2**31): ** binds tighter than unary minus.
- Python ints are unbounded, so INT_MIN needs no special handling.
"""
