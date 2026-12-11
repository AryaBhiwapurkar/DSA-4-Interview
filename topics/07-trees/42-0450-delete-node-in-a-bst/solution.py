"""
0450. Delete Node in a BST  |  Medium  |  Trees
Link: https://leetcode.com/problems/delete-node-in-a-bst/

Problem: Delete the node with value key (if any); return the BST's root.

Examples (both approaches give these shapes; in general they can differ):
  [5,3,6,2,4,null,7], key 3   -> [5,4,6,2,null,null,7]
  [5,3,6,2,4,null,7], key 0   -> [5,3,6,2,4,null,7]
  [],                 key 0   -> []
  [5,3,6,2,4,null,7], key 5   -> [6,3,7,2,4]       (delete the root)
  [5,3,6,2,4,null,7], key 7   -> [5,3,6,2,4]       (leaf)
  [5,3,6,2,4,null,7], key 6   -> [5,3,7,2,4]       (one child)

Approaches:
  1. Splice left subtree under the successor   O(h) time, O(h) space
  2. Successor replacement  ⭐                 O(h) time, O(h) space   <- go-to
"""

from collections import deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Splice Left Subtree under the Successor ----------
def delete_node_splice(root: Optional[TreeNode], key: int) -> Optional[TreeNode]:
    if not root:
        return root
    if key < root.val:
        root.left = delete_node_splice(root.left, key)
        return root
    if key > root.val:
        root.right = delete_node_splice(root.right, key)
        return root
    if not root.left:
        return root.right
    if not root.right:
        return root.left
    m = root.right
    while m.left:  # successor: leftmost of right subtree
        m = m.left
    m.left = root.left  # everything on the left is smaller than m
    return root.right


# ---------- Approach 2: Successor Replacement ⭐ ----------
def delete_node(root: Optional[TreeNode], key: int) -> Optional[TreeNode]:
    if not root:
        return root  # key not found
    if key < root.val:
        root.left = delete_node(root.left, key)
    elif key > root.val:
        root.right = delete_node(root.right, key)
    else:
        if not root.left:  # 0 or 1 child: lift the other side
            return root.right
        if not root.right:
            return root.left
        m = root.right
        while m.left:
            m = m.left
        root.val = m.val  # copy the successor in...
        root.right = delete_node(root.right, m.val)  # ...and remove it below
    return root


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


def serialize(root: Optional[TreeNode]) -> str:  # level order, trailing nulls trimmed
    out, q = [], deque([root])
    while q:
        n = q.popleft()
        out.append(str(n.val) if n else "null")
        if n:
            q.extend([n.left, n.right])
    while out and out[-1] == "null":
        out.pop()
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    t = [5, 3, 6, 2, 4, None, 7]
    for v, key in [(t, 3), (t, 0), ([], 0), (t, 5), (t, 7), (t, 6)]:  # fresh tree each
        print("splice   :", serialize(delete_node_splice(build(v), key)))
        print("successor:", serialize(delete_node(build(v), key)))
        print("---")

"""
Syntax notes (Python):
- root.left = delete_node(root.left, key) lets the child call relink the parent.
- if / elif / else covers less, greater and found.
- Removed nodes are garbage-collected once unreferenced.
"""
