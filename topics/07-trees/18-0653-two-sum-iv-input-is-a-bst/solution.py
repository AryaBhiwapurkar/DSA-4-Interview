"""
0653. Two Sum IV - Input is a BST  |  Easy  |  Trees
Link: https://leetcode.com/problems/two-sum-iv-input-is-a-bst/

Problem: Do two different nodes of the BST sum to k?

Examples:
  [5,3,6,2,4,null,7], k=9    -> true
  [5,3,6,2,4,null,7], k=28   -> false
  [2,1,3], k=4               -> true
  [1], k=2                   -> false

Approaches:
  1. Search BST for complement    O(n*h) time, O(h) space
  2. Inorder + two pointers       O(n) time, O(n) space
  3. DFS + hash set  ⭐           O(n) time, O(n) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Search the BST for the Complement ----------
def find_target_search(root: Optional[TreeNode], k: int) -> bool:
    def search(x: int) -> Optional[TreeNode]:
        n = root
        while n and n.val != x:
            n = n.left if x < n.val else n.right
        return n

    def walk(n: Optional[TreeNode]) -> bool:
        if not n:
            return False
        hit = search(k - n.val)
        if hit and hit is not n:  # a different node, not itself
            return True
        return walk(n.left) or walk(n.right)

    return walk(root)


# ---------- Approach 2: Inorder + Two Pointers ----------
def find_target_two_pointers(root: Optional[TreeNode], k: int) -> bool:
    a: list[int] = []

    def inorder(n: Optional[TreeNode]) -> None:
        if n:
            inorder(n.left)
            a.append(n.val)
            inorder(n.right)

    inorder(root)  # sorted because it's a BST
    lo, hi = 0, len(a) - 1
    while lo < hi:
        s = a[lo] + a[hi]
        if s == k:
            return True
        if s < k:
            lo += 1
        else:
            hi -= 1
    return False


# ---------- Approach 3: DFS + Hash Set ⭐ ----------
def find_target(root: Optional[TreeNode], k: int) -> bool:
    seen: set[int] = set()

    def dfs(n: Optional[TreeNode]) -> bool:
        if not n:
            return False
        if k - n.val in seen:  # check before inserting: no self-pair
            return True
        seen.add(n.val)
        return dfs(n.left) or dfs(n.right)

    return dfs(root)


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
    for v, k in [([5, 3, 6, 2, 4, N, 7], 9), ([5, 3, 6, 2, 4, N, 7], 28), ([2, 1, 3], 4), ([1], 2)]:
        root = build(v)
        print("search     :", str(find_target_search(root, k)).lower())
        print("twoPointers:", str(find_target_two_pointers(root, k)).lower())
        print("hashSet    :", str(find_target(root, k)).lower())
        print("---")

"""
Syntax notes (Python):
- `hit is not n` compares object identity, so an equal value on the same node doesn't count.
- `k - n.val in seen` parses as `(k - n.val) in seen` (arithmetic binds tighter than `in`).
- A nested function can mutate an outer list or set (a.append, seen.add) without nonlocal.
"""
