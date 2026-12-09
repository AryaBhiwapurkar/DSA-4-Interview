"""
0337. House Robber III  |  Medium  |  1-D DP
Link: https://leetcode.com/problems/house-robber-iii/

Problem: Max sum of tree nodes with no parent-child pair both chosen.

Examples (level order, None = missing):
  [3,2,3,null,3,null,1]   -> 7
  [3,4,5,1,3,null,1]      -> 9
  [5]                     -> 5
  [4,1,null,2,null,3]     -> 7   (path 4-1-2-3: rob 4 and 3)

Approaches:
  1. Memoised recursion over nodes          O(n) time, O(n) space
  2. Post-order returning (rob, skip)  ⭐   O(n) time, O(h) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Memoised Recursion over Nodes ----------
def rob_memo(root: Optional[TreeNode]) -> int:
    memo: dict[TreeNode, int] = {}

    def best(n: Optional[TreeNode]) -> int:
        if not n:
            return 0
        if n in memo:
            return memo[n]
        take = n.val  # rob n: jump to grandchildren
        if n.left:
            take += best(n.left.left) + best(n.left.right)
        if n.right:
            take += best(n.right.left) + best(n.right.right)
        memo[n] = max(take, best(n.left) + best(n.right))
        return memo[n]

    return best(root)


# ---------- Approach 2: Post-order Returning (rob, skip) ⭐ ----------
def rob(root: Optional[TreeNode]) -> int:
    def dfs(n: Optional[TreeNode]) -> tuple[int, int]:  # (best if n robbed, best if n skipped)
        if not n:
            return 0, 0
        lr, ls = dfs(n.left)
        rr, rs = dfs(n.right)
        return n.val + ls + rs, max(lr, ls) + max(rr, rs)  # robbed: children skipped; skipped: free

    return max(dfs(root))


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
    tests = [[3, 2, 3, None, 3, None, 1], [3, 4, 5, 1, 3, None, 1], [5], [4, 1, None, 2, None, 3]]
    for t in tests:
        root = build(t)
        print("memo    :", rob_memo(root))
        print("postorder:", rob(root))
        print("---")

"""
Syntax notes (Python):
- Return a tuple and unpack it (lr, ls = dfs(...)) to carry two DP states up the tree.
- max(dfs(root)) takes the max of a tuple directly.
- Objects without __eq__ hash by identity, so a dict keyed by node works as a memo.
"""
