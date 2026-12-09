"""
1022. Sum of Root To Leaf Binary Numbers  |  Easy  |  Trees
Link: https://leetcode.com/problems/sum-of-root-to-leaf-binary-numbers/

Problem: Each root-to-leaf path of 0/1 values is a binary number (MSB at
         the root); return their sum.

Examples:
  [1,0,1,0,1,0,1]   -> 22
  [0]               -> 0
  [1,1]             -> 3
  [1,0,null,1]      -> 5
  [1]               -> 1

Approaches:
  1. Iterative DFS with (node, value) pairs   O(n) time, O(h) space
  2. Recursive DFS  ⭐                        O(n) time, O(h) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Iterative DFS with (node, value) Pairs ----------
def sum_root_to_leaf_iterative(root: TreeNode) -> int:
    total, st = 0, [(root, root.val)]
    while st:
        n, cur = st.pop()
        if not n.left and not n.right:
            total += cur
        for c in (n.left, n.right):
            if c:
                st.append((c, cur << 1 | c.val))
    return total


# ---------- Approach 2: Recursive DFS ⭐ ----------
def sum_root_to_leaf(root: Optional[TreeNode]) -> int:
    def dfs(n: Optional[TreeNode], cur: int) -> int:
        if not n:
            return 0
        cur = cur << 1 | n.val  # append one binary digit
        if not n.left and not n.right:
            return cur  # only leaves contribute
        return dfs(n.left, cur) + dfs(n.right, cur)

    return dfs(root, 0)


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
    for v in [[1, 0, 1, 0, 1, 0, 1], [0], [1, 1], [1, 0, None, 1], [1]]:
        root = build(v)
        print("iterative:", sum_root_to_leaf_iterative(root))
        print("recursive:", sum_root_to_leaf(root))
        print("---")

"""
Syntax notes (Python):
- cur << 1 | bit: << binds tighter than |, so no parentheses are needed here.
- int("101", 2) parses a binary string, useful when checking by hand.
- Tuple unpacking from the stack: n, cur = st.pop().
"""
