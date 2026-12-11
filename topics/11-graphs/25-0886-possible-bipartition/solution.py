"""
0886. Possible Bipartition  |  Medium  |  Graphs
Link: https://leetcode.com/problems/possible-bipartition/

Problem: People 1..n; each dislike pair must be in different groups.
         Can everyone be split into two groups?

Examples:
  n=4, [[1,2],[1,3],[2,4]]                  -> true
  n=3, [[1,2],[1,3],[2,3]]                  -> false
  n=5, [[1,2],[2,3],[3,4],[4,5],[1,5]]      -> false   (odd cycle of length 5)
  n=1, []                                   -> true
  n=6, [[1,2],[3,4],[4,5],[5,6],[3,6]]      -> true    (two components, even cycle)

Approaches:
  1. Union-Find                 O((n + E) α(n)) time, O(n + E) space
  2. BFS colouring  ⭐          O(n + E) time, O(n + E) space   <- go-to
"""

from collections import deque


def build_adj(n: int, dislikes: list[list[int]]) -> list[list[int]]:
    adj = [[] for _ in range(n + 1)]  # people are 1-indexed
    for a, b in dislikes:
        adj[a].append(b)
        adj[b].append(a)  # dislikes are mutual
    return adj


# ---------- Approach 1: Union-Find ----------
def possible_bipartition_dsu(n: int, dislikes: list[list[int]]) -> bool:
    adj = build_adj(n, dislikes)
    parent = list(range(n + 1))

    def find(x: int) -> int:
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    for u in range(1, n + 1):
        for v in adj[u]:
            if find(u) == find(v):  # u and someone it dislikes in one group
                return False
            parent[find(v)] = find(adj[u][0])  # all of u's enemies share the other group
    return True


# ---------- Approach 2: BFS Colouring ⭐ ----------
def possible_bipartition(n: int, dislikes: list[list[int]]) -> bool:
    adj = build_adj(n, dislikes)
    color = [-1] * (n + 1)
    for s in range(1, n + 1):
        if color[s] != -1:  # colour every component
            continue
        color[s] = 0
        q = deque([s])
        while q:
            u = q.popleft()
            for v in adj[u]:
                if color[v] == -1:
                    color[v] = 1 - color[u]
                    q.append(v)
                elif color[v] == color[u]:  # odd cycle
                    return False
    return True


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(4, [[1, 2], [1, 3], [2, 4]]), (3, [[1, 2], [1, 3], [2, 3]]),
             (5, [[1, 2], [2, 3], [3, 4], [4, 5], [1, 5]]), (1, []),
             (6, [[1, 2], [3, 4], [4, 5], [5, 6], [3, 6]])]
    for n, d in tests:
        print("dsu:", str(possible_bipartition_dsu(n, d)).lower())
        print("bfs:", str(possible_bipartition(n, d)).lower())
        print("---")

"""
Syntax notes (Python):
- [[] for _ in range(n + 1)] makes independent lists ([[]] * k would share one list).
- 1 - color[u] flips between 0 and 1.
- str(b).lower() prints true/false like the other languages.
"""
