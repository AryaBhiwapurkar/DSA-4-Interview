"""
0437. Path Sum III  |  Medium  |  Trees
Link: https://leetcode.com/problems/path-sum-iii/

Problem: Count downward paths (any start, any end) whose values sum to targetSum.

Examples:
  [10,5,-3,3,2,null,11,3,-2,null,1], 8           -> 3
  [5,4,8,11,null,13,4,7,2,null,null,5,1], 22     -> 3
  [], 0                                          -> 0
  [0,0], 0                                       -> 3
  [1000000000,1000000000,null,294967296,null,1000000000,null,1000000000,null,1000000000], 0
                                                 -> 0   (int sums would wrap in C++)

Approaches:
  1. Start a path at every node                 O(n^2) time, O(h) space
  2. Prefix-sum hashmap with backtracking  ⭐   O(n) time, O(h) space   <- go-to
"""

from collections import defaultdict, deque
from typing import Optional


class TreeNode:
    def __init__(self, val: int = 0, left: Optional["TreeNode"] = None, right: Optional["TreeNode"] = None):
        self.val, self.left, self.right = val, left, right


# ---------- Approach 1: Start a Path at Every Node ----------
def count_from(n: Optional[TreeNode], remain: int) -> int:  # paths starting exactly at n
    if not n:
        return 0
    remain -= n.val
    return (remain == 0) + count_from(n.left, remain) + count_from(n.right, remain)


def path_sum_brute(root: Optional[TreeNode], target: int) -> int:
    if not root:
        return 0
    return count_from(root, target) + path_sum_brute(root.left, target) + path_sum_brute(root.right, target)


# ---------- Approach 2: Prefix-sum Hashmap with Backtracking ⭐ ----------
def path_sum(root: Optional[TreeNode], target_sum: int) -> int:
    seen: defaultdict[int, int] = defaultdict(int)
    seen[0] = 1  # empty prefix: paths from the root

    def dfs(n: Optional[TreeNode], cur: int) -> int:
        if not n:
            return 0
        cur += n.val
        cnt = seen.get(cur - target_sum, 0)  # look up BEFORE adding cur
        seen[cur] += 1
        cnt += dfs(n.left, cur) + dfs(n.right, cur)
        seen[cur] -= 1  # leave the path: undo
        return cnt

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
    N, B = None, 10**9
    tests = [([10, 5, -3, 3, 2, N, 11, 3, -2, N, 1], 8), ([5, 4, 8, 11, N, 13, 4, 7, 2, N, N, 5, 1], 22),
             ([], 0), ([0, 0], 0), ([B, B, N, 294967296, N, B, N, B, N, B], 0)]
    for v, t in tests:
        root = build(v)
        print("everyStart:", path_sum_brute(root, t))
        print("prefixMap :", path_sum(root, t))
        print("---")

"""
Syntax notes (Python):
- seen.get(k, 0) reads without inserting; seen[k] += 1 on a defaultdict inserts.
- True + 0 == 1: a bool adds as an int.
- 10**9: Python ints never overflow, but the C++ version needs long long.
"""
