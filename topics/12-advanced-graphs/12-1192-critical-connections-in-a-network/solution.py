"""
1192. Critical Connections in a Network  |  Hard  |  Advanced Graphs
Link: https://leetcode.com/problems/critical-connections-in-a-network/

Problem: All bridges of a connected undirected graph (printed as [min,max], sorted).

Examples:
  n=4, [[0,1],[1,2],[2,0],[1,3]]                          -> [[1,3]]
  n=2, [[0,1]]                                            -> [[0,1]]
  n=5, [[0,1],[1,2],[2,0],[1,3],[3,4]]                    -> [[1,3],[3,4]]
  n=6, [[0,1],[1,2],[2,0],[3,4],[4,5],[5,3],[2,3]]        -> [[2,3]]

Approaches:
  1. Remove each edge, check connectivity   O(E * (V + E)) time, O(V + E) space
  2. Tarjan's bridges  ⭐                   O(V + E) time, O(V + E) space   <- go-to
"""

import sys
from collections import deque

sys.setrecursionlimit(1 << 20)  # DFS depth can reach n (10^5) on LeetCode


def normalised(es: list[list[int]]) -> list[list[int]]:
    return sorted(sorted(e) for e in es)


# ---------- Approach 1: Remove Each Edge, Check Connectivity ----------
def critical_connections_brute(n: int, conns: list[list[int]]) -> list[list[int]]:
    res = []
    for skip in range(len(conns)):
        adj = [[] for _ in range(n)]
        for i, (a, b) in enumerate(conns):
            if i != skip:
                adj[a].append(b)
                adj[b].append(a)
        seen, q = {0}, deque([0])
        while q:
            u = q.popleft()
            for v in adj[u]:
                if v not in seen:
                    seen.add(v)
                    q.append(v)
        if len(seen) < n:  # removing it disconnected something
            res.append(conns[skip])
    return normalised(res)


# ---------- Approach 2: Tarjan's Bridges ⭐ ----------
def critical_connections(n: int, connections: list[list[int]]) -> list[list[int]]:
    adj = [[] for _ in range(n)]  # (neighbour, edge id)
    for i, (a, b) in enumerate(connections):
        adj[a].append((b, i))
        adj[b].append((a, i))
    disc, low, bridges = [-1] * n, [0] * n, []
    timer = 0

    def dfs(u: int, parent_edge: int) -> None:
        nonlocal timer
        disc[u] = low[u] = timer
        timer += 1
        for v, eid in adj[u]:
            if eid == parent_edge:  # don't climb back through the tree edge itself
                continue
            if disc[v] == -1:
                dfs(v, eid)
                low[u] = min(low[u], low[v])
                if low[v] > disc[u]:  # v's subtree can't reach u or above
                    bridges.append([u, v])
            else:
                low[u] = min(low[u], disc[v])  # back edge

    dfs(0, -1)  # graph is connected
    return normalised(bridges)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(4, [[0, 1], [1, 2], [2, 0], [1, 3]]), (2, [[0, 1]]), (5, [[0, 1], [1, 2], [2, 0], [1, 3], [3, 4]]),
             (6, [[0, 1], [1, 2], [2, 0], [3, 4], [4, 5], [5, 3], [2, 3]])]
    for n, c in tests:
        print("brute :", critical_connections_brute(n, c))
        print("tarjan:", critical_connections(n, c))
        print("---")

"""
Syntax notes (Python):
- sys.setrecursionlimit raises the cap; very deep graphs may still need an iterative DFS
  (or threading.stack_size + a worker thread).
- disc[u] = low[u] = timer assigns both from one value (chained assignment).
- sorted(sorted(e) for e in es) normalises each edge, then orders the list.
"""
