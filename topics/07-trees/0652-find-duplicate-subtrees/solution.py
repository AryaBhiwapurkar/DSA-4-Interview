"""
0652. Find Duplicate Subtrees  |  Medium  |  Trees
Link: https://leetcode.com/problems/find-duplicate-subtrees/

Problem: Return one root for every subtree shape that occurs more than once.
         (Output: each root's level-order serialization, sorted.)

Examples:
  [1,2,3,4,null,2,4,null,null,4]        -> [[2,4],[4]]
  [2,1,1]                               -> [[1]]
  [2,2,2,3,null,3,null]                 -> [[2,3],[3]]
  [0,0,0,0,null,null,0,null,null,null,0] -> [[0]]   (left vs right shape differs)
  [1,2,3]                               -> []

Approaches:
  1. String serialization per subtree   O(n^2) time, O(n^2) space
  2. Integer IDs for triples  ⭐        O(n) time, O(n) space   <- go-to
"""

from collections import Counter, deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: String Serialization per Subtree ----------
def find_duplicate_subtrees_strings(root: Optional[TreeNode]) -> list[TreeNode]:
    cnt: Counter[str] = Counter()
    res: list[TreeNode] = []

    def sig(n: Optional[TreeNode]) -> str:
        if not n:
            return "#"  # null marker keeps shapes distinct
        s = f"{n.val},{sig(n.left)},{sig(n.right)}"
        cnt[s] += 1
        if cnt[s] == 2:  # report once
            res.append(n)
        return s

    sig(root)
    return res


# ---------- Approach 2: Integer IDs for Triples ⭐ ----------
def find_duplicate_subtrees(root: Optional[TreeNode]) -> list[TreeNode]:
    ids: dict[tuple[int, int, int], int] = {}
    cnt: Counter[int] = Counter()
    res: list[TreeNode] = []

    def get_id(n: Optional[TreeNode]) -> int:
        if not n:
            return 0  # id 0 = null
        key = (get_id(n.left), n.val, get_id(n.right))
        if key not in ids:
            ids[key] = len(ids) + 1  # new shape: next id
        i = ids[key]
        cnt[i] += 1
        if cnt[i] == 2:
            res.append(n)
        return i

    get_id(root)
    return res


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


def show(roots: list[TreeNode]) -> str:
    return "[" + ",".join(sorted(serialize(r) for r in roots)) + "]"  # stable output order


if __name__ == "__main__":
    N = None
    for v in [[1, 2, 3, 4, N, 2, 4, N, N, 4], [2, 1, 1], [2, 2, 2, 3, N, 3, N],
              [0, 0, 0, 0, N, N, 0, N, N, N, 0], [1, 2, 3]]:
        root = build(v)
        print("strings:", show(find_duplicate_subtrees_strings(root)))
        print("ids    :", show(find_duplicate_subtrees(root)))
        print("---")

"""
Syntax notes (Python):
- Tuples are hashable, so (left_id, val, right_id) is a dict key directly.
- len(ids) + 1 hands out the next id before inserting.
- Counter returns 0 for missing keys, so cnt[i] += 1 needs no setup.
"""
