"""
0958. Check Completeness of a Binary Tree  |  Medium  |  Trees
Link: https://leetcode.com/problems/check-completeness-of-a-binary-tree/

Problem: Return whether every level is full except possibly the last,
         whose nodes are as far left as possible.

Examples:
  [1,2,3,4,5,6]            -> True
  [1,2,3,4,5,null,7]       -> False
  [1]                      -> True
  [1,null,2]               -> False
  [1,2]                    -> True
  [1,2,3,null,null,6]      -> False
  [1,2,3,4,5,6,7,8]        -> True

Approaches:
  1. Index check                       O(n) time, O(h) space
  2. BFS with a seen-null flag  ⭐     O(n) time, O(w) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Index Check ----------
def is_complete_tree_index(root: TreeNode) -> bool:
    def count(n: Optional[TreeNode]) -> int:
        return 1 + count(n.left) + count(n.right) if n else 0

    total = count(root)

    def fits(n: Optional[TreeNode], idx: int) -> bool:
        if not n:
            return True
        if idx >= total:  # a gap pushed this node past n - 1
            return False
        return fits(n.left, 2 * idx + 1) and fits(n.right, 2 * idx + 2)

    return fits(root, 0)


# ---------- Approach 2: BFS with a Seen-null Flag ⭐ ----------
def is_complete_tree(root: TreeNode) -> bool:
    q = deque([root])
    seen_null = False
    while q:
        n = q.popleft()
        if n is None:
            seen_null = True
            continue
        if seen_null:  # a real node after a gap
            return False
        q.append(n.left)  # push None too
        q.append(n.right)
    return True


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
    for v in [[1, 2, 3, 4, 5, 6], [1, 2, 3, 4, 5, N, 7], [1], [1, N, 2], [1, 2], [1, 2, 3, N, N, 6],
              [1, 2, 3, 4, 5, 6, 7, 8]]:
        root = build(v)
        print("index:", is_complete_tree_index(root))
        print("bfs  :", is_complete_tree(root))
        print("---")

"""
Syntax notes (Python):
- A deque can hold None; test with `is None`, not truthiness of the node.
- `a if cond else b` in a one-line recursive count.
- `and` short-circuits, so the right side is skipped once the left fails.
"""
