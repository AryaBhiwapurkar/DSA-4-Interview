"""
0662. Maximum Width of Binary Tree  |  Medium  |  Trees
Link: https://leetcode.com/problems/maximum-width-of-binary-tree/

Problem: Max over levels of (rightmost position - leftmost position + 1),
         counting the null positions in between.

Examples:
  [1,3,2,5,3,null,9]                    -> 4
  [1,3,2,5,null,null,9,6,null,7]        -> 7
  [1,3,2,5]                             -> 2
  [1]                                   -> 1
  [1,1,1,1,null,null,1,1,null,null,1]   -> 8
  right chain 70 deep, then 2 children  -> 2   (raw indices exceed 2^64)

Approaches:
  1. DFS recording the first index per depth   O(n) time, O(h) space
  2. BFS with normalised indices  ⭐           O(n) time, O(w) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: DFS Recording the First Index per Depth ----------
def width_of_binary_tree_dfs(root: Optional[TreeNode]) -> int:
    first: list[int] = []
    best = 0

    def dfs(n: Optional[TreeNode], depth: int, idx: int) -> None:
        nonlocal best
        if not n:
            return
        if depth == len(first):
            first.append(idx)  # preorder: leftmost arrives first
        best = max(best, idx - first[depth] + 1)  # big ints: no overflow in Python
        dfs(n.left, depth + 1, 2 * idx)
        dfs(n.right, depth + 1, 2 * idx + 1)

    dfs(root, 0, 0)
    return best


# ---------- Approach 2: BFS with Normalised Indices ⭐ ----------
def width_of_binary_tree(root: Optional[TreeNode]) -> int:
    best = 0
    q = deque([(root, 0)])
    while q:
        first = q[0][1]
        last = 0
        for _ in range(len(q)):
            n, idx = q.popleft()
            idx -= first  # normalise: level starts at 0
            last = idx
            if n.left:
                q.append((n.left, 2 * idx))
            if n.right:
                q.append((n.right, 2 * idx + 1))
        best = max(best, last + 1)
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


def deep_chain(depth: int) -> TreeNode:  # right chain `depth` long, ending in two children
    root = p = TreeNode(0)
    for _ in range(depth):
        p.right = TreeNode(1)
        p = p.right
    p.left, p.right = TreeNode(2), TreeNode(3)
    return root


if __name__ == "__main__":
    N = None
    tests = [build([1, 3, 2, 5, 3, N, 9]), build([1, 3, 2, 5, N, N, 9, 6, N, 7]), build([1, 3, 2, 5]), build([1]),
             build([1, 1, 1, 1, N, N, 1, 1, N, N, 1]), deep_chain(70)]
    for root in tests:
        print("dfs:", width_of_binary_tree_dfs(root))
        print("bfs:", width_of_binary_tree(root))
        print("---")

"""
Syntax notes (Python):
- q[0][1] peeks at the front pair's index without popping.
- Python ints are unbounded, so raw DFS indices just get big, but the
  normalised BFS is the version that ports to other languages.
- nonlocal best lets the nested dfs rebind the outer variable.
"""
