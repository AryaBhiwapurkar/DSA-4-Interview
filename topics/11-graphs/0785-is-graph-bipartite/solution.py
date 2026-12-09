"""
0785. Is Graph Bipartite?  |  Medium  |  Graphs
Link: https://leetcode.com/problems/is-graph-bipartite/

Problem: Can the nodes of an undirected graph (adjacency list) be split into
         two sets with every edge crossing between them?

Examples:
  [[1,2,3],[0,2],[0,1,3],[0,2]]        -> false
  [[1,3],[0,2],[1,3],[0,2]]            -> true
  [[],[2],[1],[]]                      -> true
  [[1],[0],[3,4],[2,4],[2,3]]          -> false

Approaches:
  1. Union-Find             O(E * alpha(V)) time, O(V) space
  2. BFS colouring  ⭐      O(V + E) time, O(V) space   <- go-to
"""

from collections import deque


# ---------- Approach 1: Union-Find ----------
def is_bipartite_dsu(g: list[list[int]]) -> bool:
    parent = list(range(len(g)))

    def find(x: int) -> int:
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    for u, nbrs in enumerate(g):
        for v in nbrs:
            if find(u) == find(v):  # u and a neighbour forced to the same side
                return False
            parent[find(v)] = find(nbrs[0])  # all neighbours of u share a side
    return True


# ---------- Approach 2: BFS Colouring ⭐ ----------
def is_bipartite(graph: list[list[int]]) -> bool:
    color = [-1] * len(graph)  # -1 = uncoloured
    for s in range(len(graph)):
        if color[s] != -1:  # every component needs its own start
            continue
        color[s] = 0
        q = deque([s])
        while q:
            u = q.popleft()
            for v in graph[u]:
                if color[v] == -1:
                    color[v] = 1 - color[u]
                    q.append(v)
                elif color[v] == color[u]:  # edge inside one colour: odd cycle
                    return False
    return True


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 2, 3], [0, 2], [0, 1, 3], [0, 2]], [[1, 3], [0, 2], [1, 3], [0, 2]], [[], [2], [1], []],
             [[1], [0], [3, 4], [2, 4], [2, 3]]]
    for g in tests:
        print("dsu:", str(is_bipartite_dsu(g)).lower())
        print("bfs:", str(is_bipartite(g)).lower())
        print("---")

"""
Syntax notes (Python):
- 1 - color[u] flips between colours 0 and 1.
- for u, nbrs in enumerate(g) iterates node ids with their adjacency lists.
- elif after the uncoloured branch keeps the conflict check to already-coloured nodes.
"""
