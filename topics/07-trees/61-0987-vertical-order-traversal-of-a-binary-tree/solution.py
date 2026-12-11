"""
0987. Vertical Order Traversal of a Binary Tree  |  Hard  |  Trees
Link: https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/

Problem: Columns left to right; inside a column top to bottom; same
         (row, col) sorted by value.

Examples:
  [3,9,20,null,null,15,7]   -> [[9],[3,15],[20],[7]]
  [1,2,3,4,5,6,7]           -> [[4],[2],[1,5,6],[3],[7]]
  [1,2,3,4,6,5,7]           -> [[4],[2],[1,5,6],[3],[7]]
  [1]                       -> [[1]]
  [3,1,4,0,2,2]             -> [[0],[1],[3,2,2],[4]]

Approaches:
  1. DFS + global sort  ⭐                    O(n log n) time, O(n) space   <- go-to
  2. BFS into columns, sort each column        O(n log n) time, O(n) space
"""

from collections import defaultdict, deque
from itertools import groupby
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: DFS + Global Sort ⭐ ----------
def vertical_traversal(root: TreeNode) -> list[list[int]]:
    pts: list[tuple[int, int, int]] = []

    def collect(n: Optional[TreeNode], row: int, col: int) -> None:
        if not n:
            return
        pts.append((col, row, n.val))  # sort key order: col, row, val
        collect(n.left, row + 1, col - 1)
        collect(n.right, row + 1, col + 1)

    collect(root, 0, 0)
    pts.sort()
    return [[val for _, _, val in grp] for _, grp in groupby(pts, key=lambda t: t[0])]


# ---------- Approach 2: BFS into Columns, Sort Each Column ----------
def vertical_traversal_bfs(root: TreeNode) -> list[list[int]]:
    cols: defaultdict[int, list[tuple[int, int]]] = defaultdict(list)  # col -> (row, val)
    q = deque([(root, 0, 0)])
    while q:
        n, row, col = q.popleft()
        cols[col].append((row, n.val))
        if n.left:
            q.append((n.left, row + 1, col - 1))
        if n.right:
            q.append((n.right, row + 1, col + 1))
    return [[val for _, val in sorted(cols[c])] for c in sorted(cols)]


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
    for v in [[3, 9, 20, None, None, 15, 7], [1, 2, 3, 4, 5, 6, 7], [1, 2, 3, 4, 6, 5, 7], [1], [3, 1, 4, 0, 2, 2]]:
        root = build(v)
        print("dfsSort:", vertical_traversal(root))
        print("bfsCols:", vertical_traversal_bfs(root))
        print("---")

"""
Syntax notes (Python):
- Tuples sort lexicographically: (col, row, val) is the whole ordering rule.
- itertools.groupby groups CONSECUTIVE items with equal keys, so sort first.
- sorted(cols) iterates a dict's keys in ascending order.
"""
