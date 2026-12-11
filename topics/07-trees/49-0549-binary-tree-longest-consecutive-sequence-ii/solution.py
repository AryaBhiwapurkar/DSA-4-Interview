"""
0549. Binary Tree Longest Consecutive Sequence II  |  Medium  |  Trees  (Premium)
Link: https://leetcode.com/problems/binary-tree-longest-consecutive-sequence-ii/

Problem: Longest path (may bend at one node) whose values step by exactly +1 or -1.

Examples:
  [1,2,3]     -> 2
  [2,1,3]     -> 3
  [1,2,0,3]   -> 4
  [1]         -> 1

Approaches:
  1. Recompute runs per node              O(n*h) time, O(h) space
  2. Postorder returning (inc, dec)  ⭐   O(n) time, O(h) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Recompute Runs per Node ----------
def longest_consecutive_brute(root: Optional[TreeNode]) -> int:
    def run(n: TreeNode, step: int) -> int:  # longest downward run with values n, n+step, ...
        return 1 + max((run(c, step) for c in (n.left, n.right) if c and c.val == n.val + step), default=0)

    if not root:
        return 0
    here = run(root, 1) + run(root, -1) - 1
    return max(here, longest_consecutive_brute(root.left), longest_consecutive_brute(root.right))


# ---------- Approach 2: Postorder Returning (Inc, Dec) ⭐ ----------
def longest_consecutive(root: Optional[TreeNode]) -> int:
    best = 0

    def go(n: Optional[TreeNode]) -> tuple[int, int]:
        nonlocal best
        if not n:
            return 0, 0
        inc = dec = 1
        for c in (n.left, n.right):
            if not c:
                continue
            ci, cd = go(c)
            if c.val == n.val + 1:
                inc = max(inc, ci + 1)
            if c.val == n.val - 1:
                dec = max(dec, cd + 1)
        best = max(best, inc + dec - 1)  # decreasing side + node + increasing side
        return inc, dec

    go(root)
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
    for v in [[1, 2, 3], [2, 1, 3], [1, 2, 0, 3], [1]]:
        root = build(v)
        print("brute    :", longest_consecutive_brute(root))
        print("postorder:", longest_consecutive(root))
        print("---")

"""
Syntax notes (Python):
- max(generator, default=0) handles "no matching child" without a special case.
- inc = dec = 1 initialises both counters in one line.
- nonlocal best lets the nested go() update the answer.
"""
