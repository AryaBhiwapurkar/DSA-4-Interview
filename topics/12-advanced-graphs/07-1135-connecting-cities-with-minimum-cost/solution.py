"""
1135. Connecting Cities With Minimum Cost  |  Medium  |  Advanced Graphs  (Premium)
Link: https://leetcode.com/problems/connecting-cities-with-minimum-cost/

Problem: Cities 1..n, undirected weighted connections. Min total cost so all
         cities are connected, or -1 if impossible.

Examples:
  n=3, [[1,2,5],[1,3,6],[2,3,1]]               -> 6
  n=4, [[1,2,3],[3,4,4]]                       -> -1
  n=4, [[1,2,3],[2,3,1],[3,4,4],[1,4,2]]       -> 6
  n=1, []                                      -> 0

Approaches:
  1. Prim with a min-heap          O(E log E) time, O(n + E) space
  2. Kruskal + Union-Find  ⭐      O(E log E) time, O(n) space   <- go-to
"""

import heapq


# ---------- Approach 1: Prim with a Min-heap ----------
def minimum_cost_prim(n: int, connections: list[list[int]]) -> int:
    adj: list[list[tuple[int, int]]] = [[] for _ in range(n + 1)]  # (cost, neighbour)
    for a, b, c in connections:
        adj[a].append((c, b))
        adj[b].append((c, a))
    seen = [False] * (n + 1)
    pq = [(0, 1)]
    total = visited = 0
    while pq and visited < n:
        cost, u = heapq.heappop(pq)
        if seen[u]:  # a cheaper edge already reached u
            continue
        seen[u] = True
        total += cost
        visited += 1
        for w, v in adj[u]:
            if not seen[v]:
                heapq.heappush(pq, (w, v))
    return total if visited == n else -1


# ---------- Approach 2: Kruskal + Union-Find ⭐ ----------
def minimum_cost(n: int, connections: list[list[int]]) -> int:
    parent = list(range(n + 1))  # cities are 1-indexed

    def find(x: int) -> int:
        while parent[x] != x:
            parent[x] = parent[parent[x]]  # path halving
            x = parent[x]
        return x

    total = used = 0
    for a, b, c in sorted(connections, key=lambda e: e[2]):
        if used == n - 1:
            break
        ra, rb = find(a), find(b)
        if ra != rb:  # different components: edge is safe to take
            parent[ra] = rb
            total += c
            used += 1
    return total if used == n - 1 else -1


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(3, [[1, 2, 5], [1, 3, 6], [2, 3, 1]]), (4, [[1, 2, 3], [3, 4, 4]]),
             (4, [[1, 2, 3], [2, 3, 1], [3, 4, 4], [1, 4, 2]]), (1, [])]
    for n, c in tests:
        print("prim   :", minimum_cost_prim(n, c))
        print("kruskal:", minimum_cost(n, c))
        print("---")

"""
Syntax notes (Python):
- sorted(edges, key=lambda e: e[2]) orders edges by cost without mutating the input.
- total = used = 0 initialises two counters in one statement.
- Path halving (parent[x] = parent[parent[x]]) keeps find iterative and fast.
"""
