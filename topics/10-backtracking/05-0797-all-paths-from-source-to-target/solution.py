"""
0797. All Paths From Source to Target  |  Medium  |  Backtracking
Link: https://leetcode.com/problems/all-paths-from-source-to-target/

Problem: In a DAG given as an adjacency list, list every path from node 0
         to node n-1 (any order; printed sorted).

Examples:
  [[1,2],[3],[3],[]]                    -> [[0,1,3],[0,2,3]]
  [[4,3,1],[3,2,4],[3],[4],[]]          -> [[0,1,2,3,4],[0,1,3,4],[0,1,4],[0,3,4],[0,4]]
  [[1],[]]                              -> [[0,1]]
  [[2],[2],[]]                          -> [[0,2]]
  [[1,2,3],[2,3],[3],[]]                -> [[0,1,2,3],[0,1,3],[0,2,3],[0,3]]

Approaches:
  1. BFS of partial paths         O(2^n * n) time, O(2^n * n) space
  2. DFS backtracking  ⭐         O(2^n * n) time, O(n) extra space   <- go-to
"""

from collections import deque


# ---------- Approach 1: BFS of Partial Paths ----------
def all_paths_bfs(g: list[list[int]]) -> list[list[int]]:
    target, res = len(g) - 1, []
    q = deque([[0]])
    while q:
        path = q.popleft()
        if path[-1] == target:
            res.append(path)
            continue
        for v in g[path[-1]]:
            q.append(path + [v])  # each queued path is its own list
    return res


# ---------- Approach 2: DFS Backtracking ⭐ ----------
def all_paths_source_target(graph: list[list[int]]) -> list[list[int]]:
    target, res, path = len(graph) - 1, [], [0]

    def dfs(u: int) -> None:
        if u == target:
            res.append(path[:])  # copy at the target
            return
        for v in graph[u]:
            path.append(v)
            dfs(v)  # DAG: no visited set needed
            path.pop()

    dfs(0)
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 2], [3], [3], []], [[4, 3, 1], [3, 2, 4], [3], [4], []], [[1], []], [[2], [2], []],
             [[1, 2, 3], [2, 3], [3], []]]
    for g in tests:
        print("bfs:", sorted(all_paths_bfs(g)))  # any order is valid; sort to compare
        print("dfs:", sorted(all_paths_source_target(g)))
        print("---")

"""
Syntax notes (Python):
- path[:] makes a shallow copy; appending path itself would save a list that keeps changing.
- path + [v] builds a new list, so queued paths never share storage.
- sorted() on a list of lists compares lexicographically.
"""
