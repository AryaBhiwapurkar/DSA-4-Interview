"""
1306. Jump Game III  |  Medium  |  Graphs
Link: https://leetcode.com/problems/jump-game-iii/

Problem: From i jump to i + arr[i] or i - arr[i]; can you reach any index with value 0?

Examples:
  [4,2,3,0,3,1,2], start=5   -> true
  [4,2,3,0,3,1,2], start=0   -> true
  [3,0,2,1,2],     start=2   -> false
  [0],             start=0   -> true
  [1,1,1],         start=1   -> false

Approaches:
  1. Recursive DFS   O(n) time, O(n) recursion
  2. BFS  ⭐         O(n) time, O(n) space   <- go-to
"""

from collections import deque


# ---------- Approach 1: Recursive DFS ----------
def can_reach_dfs(arr: list[int], start: int) -> bool:
    seen = set()

    def dfs(i: int) -> bool:
        if not 0 <= i < len(arr) or i in seen:
            return False
        if arr[i] == 0:
            return True
        seen.add(i)
        return dfs(i + arr[i]) or dfs(i - arr[i])

    return dfs(start)


# ---------- Approach 2: BFS ⭐ ----------
def can_reach(arr: list[int], start: int) -> bool:
    n = len(arr)
    seen, q = {start}, deque([start])
    while q:
        i = q.popleft()
        if arr[i] == 0:
            return True
        for j in (i + arr[i], i - arr[i]):
            if 0 <= j < n and j not in seen:  # in bounds and new
                seen.add(j)
                q.append(j)
    return False


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([4, 2, 3, 0, 3, 1, 2], 5), ([4, 2, 3, 0, 3, 1, 2], 0), ([3, 0, 2, 1, 2], 2), ([0], 0), ([1, 1, 1], 1)]
    for arr, s in tests:
        print("dfs:", str(can_reach_dfs(arr, s)).lower())
        print("bfs:", str(can_reach(arr, s)).lower())
        print("---")

"""
Syntax notes (Python):
- not 0 <= i < n is the out-of-bounds test (chained comparison, negated).
- {start} is a one-element set literal; set() is the empty set.
- `a or b` returns as soon as a is truthy, so the second DFS may never run.
"""
