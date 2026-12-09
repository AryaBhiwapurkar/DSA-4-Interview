"""
0116. Populating Next Right Pointers in Each Node  |  Medium  |  Trees
Link: https://leetcode.com/problems/populating-next-right-pointers-in-each-node/

Problem: In a perfect binary tree, point each node's next to its right
         neighbour on the same level (None at the end of a level).

Examples (output reads levels via next; # ends a level):
  [1,2,3,4,5,6,7]                       -> [1,#,2,3,#,4,5,6,7,#]
  []                                    -> []
  [1]                                   -> [1,#]
  [1,2,3]                               -> [1,#,2,3,#]
  [1..15]                               -> [1,#,2,3,#,4,...,7,#,8,...,15,#]

Approaches:
  1. BFS level by level                    O(n) time, O(n) space
  2. Level walk with next pointers  ⭐     O(n) time, O(1) space   <- go-to
"""

from collections import deque
from typing import Optional


class Node:
    def __init__(self, val: int):
        self.val = val
        self.left: Optional["Node"] = None
        self.right: Optional["Node"] = None
        self.next: Optional["Node"] = None


# ---------- Approach 1: BFS Level by Level ----------
def connect_bfs(root: Optional[Node]) -> Optional[Node]:
    if not root:
        return root
    q = deque([root])
    while q:
        prev = None
        for _ in range(len(q)):
            n = q.popleft()
            if prev:
                prev.next = n  # link to the previous node of this level
            prev = n
            if n.left:
                q.extend((n.left, n.right))
    return root


# ---------- Approach 2: Level Walk with Next Pointers ⭐ ----------
def connect(root: Optional[Node]) -> Optional[Node]:
    lm = root
    while lm and lm.left:  # leftmost of each level
        p = lm
        while p:  # walk the linked level
            p.left.next = p.right  # siblings
            if p.next:
                p.right.next = p.next.left  # across parents
            p = p.next
        lm = lm.left
    return root


# ---------- Driver ----------
def build_perfect(vals: list[int]) -> Optional[Node]:  # children of i at 2i+1, 2i+2
    nodes = [Node(v) for v in vals]
    for i in range(len(nodes)):
        if 2 * i + 2 < len(nodes):
            nodes[i].left, nodes[i].right = nodes[2 * i + 1], nodes[2 * i + 2]
    return nodes[0] if nodes else None


def by_next(root: Optional[Node]) -> str:
    out, lm = [], root
    while lm:
        p = lm
        while p:
            out.append(str(p.val))
            p = p.next
        out.append("#")
        lm = lm.left
    return "[" + ",".join(out) + "]"


if __name__ == "__main__":
    for v in [[1, 2, 3, 4, 5, 6, 7], [], [1], [1, 2, 3], list(range(1, 16))]:
        print("bfs      :", by_next(connect_bfs(build_perfect(v))))
        print("levelWalk:", by_next(connect(build_perfect(v))))
        print("---")

"""
Syntax notes (Python):
- for _ in range(len(q)) fixes the level size before the loop appends children.
- q.extend((a, b)) pushes both children at once.
- list(range(1, 16)) builds 1..15.
"""
