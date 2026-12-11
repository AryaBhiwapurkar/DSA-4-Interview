"""
1650. Lowest Common Ancestor of a Binary Tree III  |  Medium  |  Trees  (Premium)
Link: https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree-iii/

Problem: Nodes have parent pointers; given only p and q, return their LCA.

Examples:
  [3,5,1,6,2,0,8,null,null,7,4], p=5, q=1   -> 3
  [3,5,1,6,2,0,8,null,null,7,4], p=5, q=4   -> 5
  [1,2],                         p=1, q=2   -> 1
  [3,5,1,6,2,0,8,null,null,7,4], p=6, q=4   -> 5
  [3,5,1,6,2,0,8,null,null,7,4], p=7, q=8   -> 3

Approaches:
  1. Ancestor set             O(h) time, O(h) space
  2. Two-pointer switch  ⭐   O(h) time, O(1) space   <- go-to
"""

from collections import deque
from typing import Optional


class Node:
    def __init__(self, val: int):
        self.val = val
        self.left: Optional["Node"] = None
        self.right: Optional["Node"] = None
        self.parent: Optional["Node"] = None


# ---------- Approach 1: Ancestor Set ----------
def lowest_common_ancestor_set(p: Node, q: Node) -> Optional[Node]:
    anc, a = set(), p
    while a:
        anc.add(a)
        a = a.parent
    b = q
    while b:
        if b in anc:
            return b
        b = b.parent
    return None  # unreachable: same tree is guaranteed


# ---------- Approach 2: Two-Pointer Switch ⭐ ----------
def lowest_common_ancestor(p: Node, q: Node) -> Node:
    a, b = p, q
    while a is not b:
        a = a.parent if a else q  # fell off the top: restart at the OTHER node
        b = b.parent if b else p
    return a


# ---------- Driver ----------
def build(vals: list[Optional[int]]) -> Optional[Node]:  # LeetCode level order, sets parents
    if not vals or vals[0] is None:
        return None
    root = Node(vals[0])
    q = deque([root])
    for i in range(1, len(vals), 2):
        n = q.popleft()
        if vals[i] is not None:
            n.left = Node(vals[i])
            n.left.parent = n
            q.append(n.left)
        if i + 1 < len(vals) and vals[i + 1] is not None:
            n.right = Node(vals[i + 1])
            n.right.parent = n
            q.append(n.right)
    return root


def find_val(n: Optional[Node], val: int) -> Optional[Node]:
    if not n or n.val == val:
        return n
    return find_val(n.left, val) or find_val(n.right, val)


if __name__ == "__main__":
    N = None
    big = [3, 5, 1, 6, 2, 0, 8, N, N, 7, 4]
    for v, pv, qv in [(big, 5, 1), (big, 5, 4), ([1, 2], 1, 2), (big, 6, 4), (big, 7, 8)]:
        root = build(v)
        p, q = find_val(root, pv), find_val(root, qv)
        print("set    :", lowest_common_ancestor_set(p, q).val)
        print("switch :", lowest_common_ancestor(p, q).val)
        print("---")

"""
Syntax notes (Python):
- `a is not b` compares node identity, not value.
- Objects hash by identity by default, so a set of nodes works out of the box.
- `find(l) or find(r)` returns the first non-None result.
"""
