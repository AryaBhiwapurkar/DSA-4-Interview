"""
0314. Binary Tree Vertical Order Traversal  |  Medium  |  Trees  (Premium)
Link: https://leetcode.com/problems/binary-tree-vertical-order-traversal/

Problem: Values column by column (left to right); inside a column top to
         bottom, ties in the same row left to right.

Examples:
  [3,9,20,null,null,15,7]               -> [[9],[3,15],[20],[7]]
  [3,9,8,4,0,1,7]                       -> [[4],[9],[3,0,1],[8],[7]]
  [3,9,8,4,0,1,7,null,null,null,2,5]    -> [[4],[9,5],[3,0,1],[8,2],[7]]
  []                                    -> []
  [1,2,null,null,3]                     -> [[2],[1,3]]

Approaches:
  1. DFS + sort                    O(n log n) time, O(n) space
  2. BFS with column map  ⭐       O(n) time, O(n) space   <- go-to
"""

from collections import defaultdict, deque
from itertools import groupby
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: DFS + Sort ----------
def vertical_order_sort(root: Optional[TreeNode]) -> list[list[int]]:
    rec: list[tuple[int, int, int, int]] = []

    def dfs(n: Optional[TreeNode], row: int, col: int) -> None:
        if n:
            rec.append((col, row, len(rec), n.val))  # preorder index breaks same-row ties left to right
            dfs(n.left, row + 1, col - 1)
            dfs(n.right, row + 1, col + 1)

    dfs(root, 0, 0)
    rec.sort()
    return [[r[3] for r in grp] for _, grp in groupby(rec, key=lambda r: r[0])]


# ---------- Approach 2: BFS with Column Map ⭐ ----------
def vertical_order(root: Optional[TreeNode]) -> list[list[int]]:
    if not root:
        return []
    cols: dict[int, list[int]] = defaultdict(list)
    lo = hi = 0
    q = deque([(root, 0)])
    while q:
        n, c = q.popleft()
        cols[c].append(n.val)  # BFS order = top-down, left-right
        lo, hi = min(lo, c), max(hi, c)
        if n.left:
            q.append((n.left, c - 1))
        if n.right:
            q.append((n.right, c + 1))
    return [cols[c] for c in range(lo, hi + 1)]  # columns are contiguous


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
    tests = [[3, 9, 20, N, N, 15, 7], [3, 9, 8, 4, 0, 1, 7], [3, 9, 8, 4, 0, 1, 7, N, N, N, 2, 5], [], [1, 2, N, N, 3]]
    for v in tests:
        root = build(v)
        print("dfsSort:", vertical_order_sort(root))
        print("bfs    :", vertical_order(root))
        print("---")

"""
Syntax notes (Python):
- Tuples sort lexicographically: (col, row, visit_index, val).
- itertools.groupby groups consecutive items with the same key (data must be sorted first).
- defaultdict(list) creates each column's list on first append.
"""
