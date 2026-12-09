"""
0298. Binary Tree Longest Consecutive Sequence  |  Medium  |  Trees  (Premium)
Link: https://leetcode.com/problems/binary-tree-longest-consecutive-sequence/

Problem: Longest downward parent->child path whose values increase by
         exactly 1 per step (length in nodes).

Examples:
  [1,null,3,2,4,null,null,null,5]   -> 3
  [2,null,3,2,null,1]               -> 2
  [1]                               -> 1
  [1,2,3]                           -> 2
  [-1,0,null,1]                     -> 3

Approaches:
  1. Top-down DFS  ⭐   O(n) time, O(h) space   <- go-to
  2. Bottom-up DFS      O(n) time, O(h) space
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Top-down DFS ⭐ ----------
def longest_consecutive(root: Optional[TreeNode]) -> int:
    best = 0

    def down(n: Optional[TreeNode], parent: Optional[TreeNode], length: int) -> None:
        nonlocal best
        if not n:
            return
        length = length + 1 if parent and n.val == parent.val + 1 else 1  # extend or restart
        best = max(best, length)
        down(n.left, n, length)
        down(n.right, n, length)

    down(root, None, 0)
    return best


# ---------- Approach 2: Bottom-up DFS ----------
def longest_consecutive_bottom_up(root: Optional[TreeNode]) -> int:
    best = 0

    def up(n: Optional[TreeNode]) -> int:  # longest run starting at n going down
        nonlocal best
        if not n:
            return 0
        l, r = up(n.left), up(n.right)
        run = 1
        if n.left and n.left.val == n.val + 1:
            run = max(run, l + 1)
        if n.right and n.right.val == n.val + 1:
            run = max(run, r + 1)
        best = max(best, run)
        return run

    up(root)
    return best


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
    for v in [[1, N, 3, 2, 4, N, N, N, 5], [2, N, 3, 2, N, 1], [1], [1, 2, 3], [-1, 0, N, 1]]:
        root = build(v)
        print("topDown :", longest_consecutive(root))
        print("bottomUp:", longest_consecutive_bottom_up(root))
        print("---")

"""
Syntax notes (Python):
- `a + 1 if cond else 1`: the conditional expression binds looser than +.
- nonlocal best updates the enclosing counter from the nested DFS.
- Passing parent=None at the root avoids a fake sentinel value.
"""
