"""
0107. Binary Tree Level Order Traversal II  |  Medium  |  Trees
Link: https://leetcode.com/problems/binary-tree-level-order-traversal-ii/

Problem: Level-order values from the bottom level up, each level left to right.

Examples:
  [3,9,20,null,null,15,7]   -> [[15,7],[9,20],[3]]
  [1]                       -> [[1]]
  []                        -> []
  [1,2,null,3,null,4]       -> [[4],[3],[2],[1]]
  [1,2,3,4,5,6,7]           -> [[4,5,6,7],[2,3],[1]]

Approaches:
  1. DFS by depth, then reverse   O(n) time, O(h) space
  2. BFS, then reverse  ⭐         O(n) time, O(w) extra space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: DFS by Depth, then Reverse ----------
def level_order_bottom_dfs(root: Optional[TreeNode]) -> list[list[int]]:
    levels: list[list[int]] = []

    def dfs(n: Optional[TreeNode], depth: int) -> None:
        if not n:
            return
        if depth == len(levels):
            levels.append([])  # first visit to this depth
        levels[depth].append(n.val)
        dfs(n.left, depth + 1)  # left first keeps each level in order
        dfs(n.right, depth + 1)

    dfs(root, 0)
    return levels[::-1]


# ---------- Approach 2: BFS, then Reverse ⭐ ----------
def level_order_bottom(root: Optional[TreeNode]) -> list[list[int]]:
    if not root:
        return []
    res, q = [], deque([root])
    while q:
        level = []
        for _ in range(len(q)):
            n = q.popleft()
            level.append(n.val)
            if n.left:
                q.append(n.left)
            if n.right:
                q.append(n.right)
        res.append(level)
    res.reverse()  # flip only the order of levels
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
    N = None
    for v in [[3, 9, 20, N, N, 15, 7], [1], [], [1, 2, N, 3, N, 4], [1, 2, 3, 4, 5, 6, 7]]:
        root = build(v)
        print("dfs:", level_order_bottom_dfs(root))
        print("bfs:", level_order_bottom(root))
        print("---")

"""
Syntax notes (Python):
- res.reverse() flips in place; levels[::-1] returns a reversed copy.
- deque.appendleft(level) is the O(1) alternative to reversing at the end.
- range(len(q)) is evaluated once, so it fixes the level size.
"""
