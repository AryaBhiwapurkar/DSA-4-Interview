"""
0847. Shortest Path Visiting All Nodes  |  Hard  |  Graphs
Link: https://leetcode.com/problems/shortest-path-visiting-all-nodes/

Problem: Connected undirected graph (n <= 12). Length of the shortest walk that
         visits every node; any start/end, revisits allowed.

Examples:
  [[1,2,3],[0],[0],[0]]                 -> 4
  [[1],[0,2,4],[1,3,4],[2],[1,2]]       -> 4
  [[]]                                  -> 0
  [[1],[0]]                             -> 1
  [[1],[0,2],[1,3],[2]]                 -> 3

Approaches:
  1. All-pairs distances + bitmask DP        O(2^n * n^2) time, O(2^n * n) space
  2. Multi-source BFS on (node, mask)  ⭐    O(2^n * n^2) time, O(2^n * n) space   <- go-to
"""

from collections import deque
from math import inf


# ---------- Approach 1: All-pairs Distances + Bitmask DP ----------
def shortest_path_length_dp(g: list[list[int]]) -> int:
    n, full = len(g), (1 << len(g)) - 1
    dist = [[inf] * n for _ in range(n)]
    for s in range(n):  # BFS from each node (unit edges)
        dist[s][s], q = 0, deque([s])
        while q:
            u = q.popleft()
            for v in g[u]:
                if dist[s][v] == inf:
                    dist[s][v] = dist[s][u] + 1
                    q.append(v)
    dp = [[inf] * n for _ in range(1 << n)]
    for i in range(n):
        dp[1 << i][i] = 0
    for mask in range(1, full + 1):  # supersets are always larger numbers
        for i in range(n):
            if dp[mask][i] == inf:
                continue
            for j in range(n):
                if not mask >> j & 1:
                    nm = mask | 1 << j
                    dp[nm][j] = min(dp[nm][j], dp[mask][i] + dist[i][j])
    return min(dp[full])


# ---------- Approach 2: Multi-source BFS on (node, mask) ⭐ ----------
def shortest_path_length(graph: list[list[int]]) -> int:
    n = len(graph)
    full = (1 << n) - 1
    if n == 1:
        return 0
    q = deque((i, 1 << i, 0) for i in range(n))  # every node is a possible start
    seen = {(i, 1 << i) for i in range(n)}
    while q:
        u, mask, d = q.popleft()
        for v in graph[u]:
            nm = mask | 1 << v
            if nm == full:
                return d + 1
            if (v, nm) not in seen:
                seen.add((v, nm))
                q.append((v, nm, d + 1))
    return -1  # unreachable for a connected graph


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 2, 3], [0], [0], [0]], [[1], [0, 2, 4], [1, 3, 4], [2], [1, 2]], [[]], [[1], [0]], [[1], [0, 2], [1, 3], [2]]]
    for g in tests:
        print("dp :", shortest_path_length_dp(g))
        print("bfs:", shortest_path_length(g))
        print("---")

"""
Syntax notes (Python):
- mask >> j & 1 tests bit j; mask | 1 << v sets bit v (shifts bind tighter than & and |).
- deque(generator) seeds a multi-source BFS in one line.
- A set of (node, mask) tuples is the visited structure for an augmented state.
"""
