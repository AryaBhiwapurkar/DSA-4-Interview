"""
1462. Course Schedule IV  |  Medium  |  Graphs
Link: https://leetcode.com/problems/course-schedule-iv/

Problem: For each query [u, v], is u a (direct or indirect) prerequisite of v?

Examples:
  n=2, [[1,0]],               [[0,1],[1,0]]          -> [false,true]
  n=2, [],                    [[1,0],[0,1]]          -> [false,false]
  n=3, [[1,2],[1,0],[2,0]],   [[1,0],[1,2]]          -> [true,true]
  n=4, [[0,1],[1,2],[2,3]],   [[0,3],[3,0],[1,3]]    -> [true,false,true]

Approaches:
  1. DFS per query                  O(q * (n + E)) time, O(n + E) space
  2. Floyd-Warshall closure  ⭐     O(n^3 + q) time, O(n^2) space   <- go-to
"""


# ---------- Approach 1: DFS per Query ----------
def check_if_prerequisite_dfs(n: int, pre: list[list[int]], queries: list[list[int]]) -> list[bool]:
    adj = [[] for _ in range(n)]
    for a, b in pre:
        adj[a].append(b)  # a -> b: a comes first

    def reaches(u: int, target: int, seen: set[int]) -> bool:
        if u == target:
            return True
        seen.add(u)
        return any(v not in seen and reaches(v, target, seen) for v in adj[u])

    return [reaches(u, v, set()) for u, v in queries]


# ---------- Approach 2: Floyd-Warshall Closure ⭐ ----------
def check_if_prerequisite(n: int, prerequisites: list[list[int]], queries: list[list[int]]) -> list[bool]:
    reach = [[False] * n for _ in range(n)]
    for a, b in prerequisites:
        reach[a][b] = True
    for k in range(n):  # k outermost: paths through 0..k are done
        for i in range(n):
            if reach[i][k]:
                for j in range(n):
                    if reach[k][j]:
                        reach[i][j] = True
    return [reach[u][v] for u, v in queries]


# ---------- Driver ----------
def fmt(v: list[bool]) -> str:
    return "[" + ",".join(str(x).lower() for x in v) + "]"


if __name__ == "__main__":
    tests = [(2, [[1, 0]], [[0, 1], [1, 0]]), (2, [], [[1, 0], [0, 1]]), (3, [[1, 2], [1, 0], [2, 0]], [[1, 0], [1, 2]]),
             (4, [[0, 1], [1, 2], [2, 3]], [[0, 3], [3, 0], [1, 3]])]
    for n, pre, qs in tests:
        print("dfs  :", fmt(check_if_prerequisite_dfs(n, pre, qs)))
        print("floyd:", fmt(check_if_prerequisite(n, pre, qs)))
        print("---")

"""
Syntax notes (Python):
- any(generator) short-circuits on the first True, like an early return in a loop.
- [[False] * n for _ in range(n)] builds independent rows.
- Python ints as bitsets also work: reach[i] |= reach[k] when bit k of reach[i] is set.
"""
