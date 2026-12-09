"""
0111. Minimum Depth of Binary Tree  |  Easy  |  Trees
Link: https://leetcode.com/problems/minimum-depth-of-binary-tree/

Problem: Number of nodes on the shortest root-to-leaf path (0 if empty).

Examples:
  [3,9,20,null,null,15,7]           -> 2
  [2,null,3,null,4,null,5,null,6]   -> 5
  []                                -> 0
  [1,2]                             -> 2   (root has one child: not a leaf)
  [1]                               -> 1
  [1,2,3,4,null,null,5,6]           -> 3

Approaches:
  1. Recursive DFS                O(n) time, O(h) space
  2. BFS with early exit  ⭐      O(n) worst, O(w) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Recursive DFS ----------
def min_depth_dfs(n: Optional[TreeNode]) -> int:
    if not n:
        return 0
    if not n.left:
        return 1 + min_depth_dfs(n.right)  # missing side is not a leaf
    if not n.right:
        return 1 + min_depth_dfs(n.left)
    return 1 + min(min_depth_dfs(n.left), min_depth_dfs(n.right))


# ---------- Approach 2: BFS with Early Exit ⭐ ----------
def min_depth(root: Optional[TreeNode]) -> int:
    if not root:
        return 0
    q = deque([(root, 1)])
    while q:
        n, d = q.popleft()
        if not n.left and not n.right:
            return d  # first leaf is the shallowest
        for c in (n.left, n.right):
            if c:
                q.append((c, d + 1))
    return 0  # unreachable: a non-empty tree has a leaf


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
    for v in [[3, 9, 20, N, N, 15, 7], [2, N, 3, N, 4, N, 5, N, 6], [], [1, 2], [1], [1, 2, 3, 4, N, N, 5, 6]]:
        root = build(v)
        print("dfs:", min_depth_dfs(root))
        print("bfs:", min_depth(root))
        print("---")

"""
Syntax notes (Python):
- Queue (node, depth) pairs instead of counting level sizes; both work.
- deque.popleft() is O(1); list.pop(0) would be O(n).
- A trailing `return 0` keeps type checkers happy on an unreachable path.
"""
