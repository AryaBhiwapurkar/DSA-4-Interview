"""
0547. Number of Provinces  |  Medium  |  Graphs
Link: https://leetcode.com/problems/number-of-provinces/

Problem: Count connected components given an n x n adjacency matrix.

Examples:
  [[1,1,0],[1,1,0],[0,0,1]]                     -> 2
  [[1,0,0],[0,1,0],[0,0,1]]                     -> 3
  [[1]]                                         -> 1
  [[1,0,0,1],[0,1,1,0],[0,1,1,1],[1,0,1,1]]     -> 1

Approaches:
  1. DFS  ⭐         O(n^2) time, O(n) space   <- go-to
  2. Union-Find      O(n^2 * alpha(n)) time, O(n) space
"""


# ---------- Approach 1: DFS ⭐ ----------
def find_circle_num(is_connected: list[list[int]]) -> int:
    n = len(is_connected)
    seen = [False] * n

    def dfs(u: int) -> None:
        seen[u] = True
        for v in range(n):
            if is_connected[u][v] and not seen[v]:  # row u lists u's neighbours
                dfs(v)

    provinces = 0
    for i in range(n):
        if not seen[i]:
            provinces += 1  # new component starts here
            dfs(i)
    return provinces


# ---------- Approach 2: Union-Find ----------
def find_circle_num_dsu(g: list[list[int]]) -> int:
    n = len(g)
    parent = list(range(n))

    def find(x: int) -> int:
        while parent[x] != x:
            parent[x] = parent[parent[x]]  # path halving
            x = parent[x]
        return x

    comps = n
    for i in range(n):
        for j in range(i + 1, n):  # upper triangle: matrix is symmetric
            if g[i][j]:
                a, b = find(i), find(j)
                if a != b:
                    parent[b] = a
                    comps -= 1
    return comps


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 1, 0], [1, 1, 0], [0, 0, 1]], [[1, 0, 0], [0, 1, 0], [0, 0, 1]], [[1]],
             [[1, 0, 0, 1], [0, 1, 1, 0], [0, 1, 1, 1], [1, 0, 1, 1]]]
    for g in tests:
        print("dfs:", find_circle_num(g))
        print("dsu:", find_circle_num_dsu(g))
        print("---")

"""
Syntax notes (Python):
- parent = list(range(n)) initialises each node as its own root.
- Path halving (parent[x] = parent[parent[x]]) is an iterative compression; no recursion.
- Recursive DFS is fine at n <= 200 (well under the 1000 recursion limit).
"""
