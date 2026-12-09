"""
0687. Longest Univalue Path  |  Medium  |  Trees
Link: https://leetcode.com/problems/longest-univalue-path/

Problem: Edges on the longest path whose nodes all share one value.

Examples:
  [5,4,5,1,1,null,5]   -> 2
  [1,4,5,4,4,null,5]   -> 2
  []                   -> 0
  [1]                  -> 0
  [1,1,1,1,1]          -> 3
  [1,2,2,2,2]          -> 2

Approaches:
  1. Recompute arms at every node   O(n^2) time, O(h) space
  2. Postorder arm lengths  ⭐      O(n) time, O(h) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Recompute Arms at Every Node ----------
def arm_of(n: Optional[TreeNode]) -> int:  # longest same-value chain going down from n
    if not n:
        return 0
    l = 1 + arm_of(n.left) if n.left and n.left.val == n.val else 0
    r = 1 + arm_of(n.right) if n.right and n.right.val == n.val else 0
    return max(l, r)


def longest_univalue_path_brute(n: Optional[TreeNode]) -> int:
    if not n:
        return 0
    l = 1 + arm_of(n.left) if n.left and n.left.val == n.val else 0
    r = 1 + arm_of(n.right) if n.right and n.right.val == n.val else 0
    return max(l + r, longest_univalue_path_brute(n.left), longest_univalue_path_brute(n.right))


# ---------- Approach 2: Postorder Arm Lengths ⭐ ----------
def longest_univalue_path(root: Optional[TreeNode]) -> int:
    best = 0

    def arm(n: Optional[TreeNode]) -> int:
        nonlocal best
        if not n:
            return 0
        la, ra = arm(n.left), arm(n.right)  # always recurse: paths can start below
        l = la + 1 if n.left and n.left.val == n.val else 0
        r = ra + 1 if n.right and n.right.val == n.val else 0
        best = max(best, l + r)  # path bending at n
        return max(l, r)  # a parent can extend only one side

    arm(root)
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
    for v in [[5, 4, 5, 1, 1, N, 5], [1, 4, 5, 4, 4, N, 5], [], [1], [1, 1, 1, 1, 1], [1, 2, 2, 2, 2]]:
        root = build(v)
        print("brute    :", longest_univalue_path_brute(root))
        print("postorder:", longest_univalue_path(root))
        print("---")

"""
Syntax notes (Python):
- `x if cond else 0` is a conditional expression; `and` short-circuits the None check.
- nonlocal best lets the nested arm() rebind the outer answer.
- max(a, b, c) takes any number of arguments.
"""
