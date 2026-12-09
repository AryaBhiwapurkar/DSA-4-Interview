"""
0257. Binary Tree Paths  |  Easy  |  Trees
Link: https://leetcode.com/problems/binary-tree-paths/

Problem: Return every root-to-leaf path as "v1->v2->...".

Examples:
  [1,2,3,null,5]      -> ["1->2->5","1->3"]
  [1]                 -> ["1"]
  [1,2,3,4,5,6,7]     -> ["1->2->4","1->2->5","1->3->6","1->3->7"]
  [-1,null,-2]        -> ["-1->-2"]

Approaches:
  1. Iterative DFS with path strings   O(n h) time, O(n h) space
  2. Backtracking DFS  ⭐              O(n h) time, O(h) extra space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Iterative DFS with Path Strings ----------
def binary_tree_paths_iterative(root: TreeNode) -> list[str]:
    res, st = [], [(root, str(root.val))]
    while st:
        n, s = st.pop()
        if not n.left and not n.right:
            res.append(s)
        for c in (n.right, n.left):  # right first so left pops first
            if c:
                st.append((c, f"{s}->{c.val}"))
    return res


# ---------- Approach 2: Backtracking DFS ⭐ ----------
def binary_tree_paths(root: TreeNode) -> list[str]:
    res: list[str] = []
    path: list[str] = []

    def dfs(n: TreeNode) -> None:
        path.append(str(n.val))
        if not n.left and not n.right:
            res.append("->".join(path))  # join only at a leaf
        if n.left:
            dfs(n.left)
        if n.right:
            dfs(n.right)
        path.pop()

    dfs(root)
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
    for v in [[1, 2, 3, None, 5], [1], [1, 2, 3, 4, 5, 6, 7], [-1, None, -2]]:
        root = build(v)
        print("iterative   :", binary_tree_paths_iterative(root))
        print("backtracking:", binary_tree_paths(root))
        print("---")

"""
Syntax notes (Python):
- "->".join(path) needs strings, so the path stores str(val).
- f"{s}->{c.val}" builds the child's path string in one expression.
- Joining once per leaf avoids trimming a trailing arrow.
"""
