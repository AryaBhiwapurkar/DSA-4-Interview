"""
0113. Path Sum II  |  Medium  |  Trees
Link: https://leetcode.com/problems/path-sum-ii/

Problem: Return every root-to-leaf path whose values sum to targetSum.

Examples:
  [5,4,8,11,null,13,4,7,2,null,null,5,1], 22  -> [[5,4,11,2],[5,8,4,5]]
  [1,2,3], 5                                  -> []
  [1,2], 0                                    -> []
  [-2,null,-3], -5                            -> [[-2,-3]]
  [1,2,3,null,4], 7                           -> [[1,2,4]]
  [], 0                                       -> []

Approaches:
  1. Iterative DFS with path copies   O(n h) time, O(n h) space
  2. Backtracking DFS  ⭐             O(n h) time, O(h) extra space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Iterative DFS with Path Copies ----------
def path_sum_iterative(root: Optional[TreeNode], target: int) -> list[list[int]]:
    if not root:
        return []
    res, st = [], [(root, [root.val], root.val)]
    while st:
        n, path, s = st.pop()
        if not n.left and not n.right and s == target:
            res.append(path)
        for c in (n.right, n.left):  # right first so left pops first
            if c:
                st.append((c, path + [c.val], s + c.val))
    return res


# ---------- Approach 2: Backtracking DFS ⭐ ----------
def path_sum(root: Optional[TreeNode], target_sum: int) -> list[list[int]]:
    res: list[list[int]] = []
    path: list[int] = []

    def dfs(n: Optional[TreeNode], remain: int) -> None:
        if not n:
            return
        path.append(n.val)
        remain -= n.val
        if not n.left and not n.right and remain == 0:
            res.append(path[:])  # copy on match
        dfs(n.left, remain)
        dfs(n.right, remain)
        path.pop()  # undo before returning

    dfs(root, target_sum)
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
    tests = [([5, 4, 8, 11, N, 13, 4, 7, 2, N, N, 5, 1], 22), ([1, 2, 3], 5), ([1, 2], 0),
             ([-2, N, -3], -5), ([1, 2, 3, N, 4], 7), ([], 0)]
    for v, t in tests:
        root = build(v)
        print("iterative   :", path_sum_iterative(root, t))
        print("backtracking:", path_sum(root, t))
        print("---")

"""
Syntax notes (Python):
- path[:] (or list(path)) appends a snapshot; appending `path` itself would alias it.
- path + [c.val] builds a new list for each stack entry.
- Nested dfs mutates res/path in place, so no nonlocal is needed.
"""
