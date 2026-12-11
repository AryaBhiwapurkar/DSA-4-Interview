"""
1345. Jump Game IV  |  Hard  |  Graphs
Link: https://leetcode.com/problems/jump-game-iv/

Problem: From i jump to i+1, i-1, or any j with arr[j] == arr[i].
         Min jumps from index 0 to the last index.

Examples:
  [100,-23,-23,404,100,23,23,23,3,404]   -> 3
  [7]                                    -> 0
  [7,6,9,6,9,6,9,7]                      -> 1
  [6,1,9]                                -> 2
  [11,22,7,7,7,7,7,7,7,22,13]            -> 3

Approaches:
  1. BFS, buckets kept                    O(n^2) worst time, O(n) space
  2. BFS, clear each bucket after use  ⭐ O(n) time, O(n) space   <- go-to
"""

from collections import defaultdict


def bfs(arr: list[int], clear_buckets: bool) -> int:
    n = len(arr)
    if n == 1:
        return 0
    same = defaultdict(list)  # value -> indices holding it
    for i, v in enumerate(arr):
        same[v].append(i)
    seen, frontier, steps = {0}, [0], 0
    while frontier:
        steps += 1
        nxt = []
        for i in frontier:
            cand = [i - 1, i + 1] + same.get(arr[i], [])
            if clear_buckets:
                same.pop(arr[i], None)  # every index in it is now queued
            for j in cand:
                if 0 <= j < n and j not in seen:
                    if j == n - 1:  # check on push
                        return steps
                    seen.add(j)
                    nxt.append(j)
        frontier = nxt
    return -1  # unreachable (cannot happen: i+1 always exists)


# ---------- Approach 1: BFS, Buckets Kept ----------
def min_jumps_slow(arr: list[int]) -> int:
    return bfs(arr, False)


# ---------- Approach 2: BFS, Clear Each Bucket After Use ⭐ ----------
def min_jumps(arr: list[int]) -> int:
    return bfs(arr, True)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[100, -23, -23, 404, 100, 23, 23, 23, 3, 404], [7], [7, 6, 9, 6, 9, 6, 9, 7],
             [6, 1, 9], [11, 22, 7, 7, 7, 7, 7, 7, 7, 22, 13]]
    for a in tests:
        print("buckets kept   :", min_jumps_slow(a))
        print("buckets cleared:", min_jumps(a))
        print("---")

"""
Syntax notes (Python):
- d.pop(key, None) removes a key if present without raising KeyError.
- same.get(v, []) reads a bucket without creating it (unlike defaultdict indexing).
- Swapping frontier lists level by level is BFS without a deque.
"""
