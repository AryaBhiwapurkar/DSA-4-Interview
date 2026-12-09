"""
0310. Minimum Height Trees  |  Medium  |  Graphs
Link: https://leetcode.com/problems/minimum-height-trees/

Problem: In a tree, return all roots that minimise the height (printed sorted).

Examples:
  n=4, [[1,0],[1,2],[1,3]]                 -> [1]
  n=6, [[3,0],[3,1],[3,2],[3,4],[5,4]]     -> [3,4]
  n=1, []                                  -> [0]
  n=2, [[0,1]]                             -> [0,1]
  n=5, [[0,1],[1,2],[2,3],[3,4]]           -> [2]

Approaches:
  1. BFS from every node      O(n^2) time, O(n) space
  2. Leaf trimming  ⭐        O(n) time, O(n) space   <- go-to
"""

from collections import deque


def adj_of(n: int, edges: list[list[int]]) -> list[list[int]]:
    adj = [[] for _ in range(n)]
    for a, b in edges:
        adj[a].append(b)
        adj[b].append(a)
    return adj


# ---------- Approach 1: BFS from Every Node ----------
def find_min_height_trees_brute(n: int, edges: list[list[int]]) -> list[int]:
    adj = adj_of(n, edges)
    heights = []
    for s in range(n):
        d = [-1] * n
        d[s] = 0
        q = deque([s])
        while q:
            u = q.popleft()
            for v in adj[u]:
                if d[v] == -1:
                    d[v] = d[u] + 1
                    q.append(v)
        heights.append(max(d))  # height when rooted at s
    best = min(heights)
    return [i for i, h in enumerate(heights) if h == best]


# ---------- Approach 2: Leaf Trimming ⭐ ----------
def find_min_height_trees(n: int, edges: list[list[int]]) -> list[int]:
    if n == 1:
        return [0]
    adj = adj_of(n, edges)
    deg = [len(a) for a in adj]
    leaves = [i for i in range(n) if deg[i] == 1]
    remaining = n
    while remaining > 2:  # the centre has 1 or 2 nodes
        remaining -= len(leaves)
        nxt = []
        for leaf in leaves:
            for v in adj[leaf]:
                deg[v] -= 1
                if deg[v] == 1:  # neighbour just became a leaf
                    nxt.append(v)
        leaves = nxt
    return sorted(leaves)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(4, [[1, 0], [1, 2], [1, 3]]), (6, [[3, 0], [3, 1], [3, 2], [3, 4], [5, 4]]), (1, []), (2, [[0, 1]]),
             (5, [[0, 1], [1, 2], [2, 3], [3, 4]])]
    for n, e in tests:
        print("brute:", find_min_height_trees_brute(n, e))
        print("trim :", find_min_height_trees(n, e))
        print("---")

"""
Syntax notes (Python):
- [[] for _ in range(n)] creates n independent adjacency lists.
- deg = [len(a) for a in adj] reads degrees straight from the lists.
- max(d) after a BFS is the eccentricity (height) of the start node.
"""
