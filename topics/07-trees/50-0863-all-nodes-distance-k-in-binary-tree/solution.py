"""
0863. All Nodes Distance K in Binary Tree  |  Medium  |  Trees
Link: https://leetcode.com/problems/all-nodes-distance-k-in-binary-tree/

Problem: Return the values of all nodes exactly k edges from the target
         (output sorted here; any order is accepted).

Examples:
  [3,5,1,6,2,0,8,null,null,7,4], target 5, k 2   -> [1,4,7]
  [1],                           target 1, k 3   -> []
  [3,5,1,6,2,0,8,null,null,7,4], target 5, k 0   -> [5]
  [3,5,1,6,2,0,8,null,null,7,4], target 7, k 3   -> [3,6]
  [3,5,1,6,2,0,8,null,null,7,4], target 3, k 1   -> [1,5]

Approaches:
  1. Parent map + BFS  ⭐                  O(n) time, O(n) space   <- go-to
  2. One-pass DFS returning the distance    O(n) time, O(h) space
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Parent Map + BFS ⭐ ----------
def distance_k(root: TreeNode, target: TreeNode, k: int) -> list[int]:
    parent: dict[TreeNode, Optional[TreeNode]] = {root: None}
    st = [root]
    while st:
        n = st.pop()
        for c in (n.left, n.right):
            if c:
                parent[c] = n
                st.append(c)
    seen = {target}
    level = [target]
    for _ in range(k):
        nxt = []
        for n in level:
            for m in (n.left, n.right, parent[n]):
                if m and m not in seen:
                    seen.add(m)
                    nxt.append(m)
        level = nxt
    return [n.val for n in level]


# ---------- Approach 2: One-pass DFS Returning the Distance ----------
def distance_k_dfs(root: TreeNode, target: TreeNode, k: int) -> list[int]:
    out: list[int] = []

    def collect_down(n: Optional[TreeNode], depth: int) -> None:  # nodes `depth` below n
        if not n or depth < 0:
            return
        if depth == 0:
            out.append(n.val)
            return
        collect_down(n.left, depth - 1)
        collect_down(n.right, depth - 1)

    def find(n: Optional[TreeNode]) -> int:  # distance from n down to target, or -1
        if not n:
            return -1
        if n is target:
            collect_down(n, k)
            return 0
        for near, far in ((n.left, n.right), (n.right, n.left)):
            d = find(near)
            if d >= 0:
                if d + 1 == k:
                    out.append(n.val)
                else:
                    collect_down(far, k - d - 2)  # across n into the other side
                return d + 1
        return -1

    find(root)
    return out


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


def find_val(n: Optional[TreeNode], v: int) -> Optional[TreeNode]:
    if not n or n.val == v:
        return n
    return find_val(n.left, v) or find_val(n.right, v)


if __name__ == "__main__":
    big = [3, 5, 1, 6, 2, 0, 8, None, None, 7, 4]
    for v, t, k in [(big, 5, 2), ([1], 1, 3), (big, 5, 0), (big, 7, 3), (big, 3, 1)]:
        root = build(v)
        target = find_val(root, t)
        print("parentBfs:", sorted(distance_k(root, target, k)))
        print("onePass  :", sorted(distance_k_dfs(root, target, k)))
        print("---")

"""
Syntax notes (Python):
- parent seeded with {root: None} so parent[n] works for every node.
- Looping over ((near, far), (far, near)) pairs removes the left/right duplication.
- Nested functions append to `out` without nonlocal (mutation, not rebinding).
"""
