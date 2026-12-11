"""
0685. Redundant Connection II  |  Hard  |  Graphs
Link: https://leetcode.com/problems/redundant-connection-ii/

Problem: Rooted tree on 1..n plus one extra directed edge [parent, child].
         Return the edge to remove (the last valid one in input order).

Examples:
  [[1,2],[1,3],[2,3]]                  -> [2,3]
  [[1,2],[2,3],[3,4],[4,1],[1,5]]      -> [4,1]
  [[2,1],[3,1],[4,2],[1,4]]            -> [2,1]
  [[1,2],[2,3],[1,3]]                  -> [1,3]

Approaches:
  1. Try removing each edge (last first)   O(n^2) time, O(n) space
  2. Candidates + Union-Find  ⭐           O(n * alpha(n)) time, O(n) space   <- go-to
"""


# ---------- Approach 1: Try Removing Each Edge (Last First) ----------
def is_rooted_tree(n: int, edges: list[list[int]], skip: int) -> bool:
    parent = [0] * (n + 1)
    children = [[] for _ in range(n + 1)]
    for i, (u, v) in enumerate(edges):
        if i == skip:
            continue
        if parent[v]:  # second parent
            return False
        parent[v] = u
        children[u].append(v)
    roots = [v for v in range(1, n + 1) if not parent[v]]
    if len(roots) != 1:
        return False
    seen, stack = {roots[0]}, [roots[0]]  # all nodes reachable from the root?
    while stack:
        for v in children[stack.pop()]:
            if v not in seen:
                seen.add(v)
                stack.append(v)
    return len(seen) == n


def find_redundant_directed_connection_brute(edges: list[list[int]]) -> list[int]:
    n = len(edges)
    for i in range(n - 1, -1, -1):
        if is_rooted_tree(n, edges, i):
            return edges[i]
    return []


# ---------- Approach 2: Candidates + Union-Find ⭐ ----------
def find_redundant_directed_connection(edges: list[list[int]]) -> list[int]:
    n = len(edges)
    parent = [0] * (n + 1)
    cand1 = cand2 = None
    for u, v in edges:
        if parent[v]:  # second parent found
            cand1, cand2 = [parent[v], v], [u, v]
        else:
            parent[v] = u  # keep the first parent for cand1

    p = list(range(n + 1))

    def find(x: int) -> int:
        while p[x] != x:
            p[x] = p[p[x]]
            x = p[x]
        return x

    for u, v in edges:
        if [u, v] == cand2:  # pretend the later edge is gone
            continue
        ru, rv = find(u), find(v)
        if ru == rv:  # already connected: cycle
            return cand1 if cand1 else [u, v]
        p[ru] = rv
    return cand2  # no cycle left: the later edge was the extra one


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 2], [1, 3], [2, 3]], [[1, 2], [2, 3], [3, 4], [4, 1], [1, 5]],
             [[2, 1], [3, 1], [4, 2], [1, 4]], [[1, 2], [2, 3], [1, 3]]]
    for e in tests:
        print("brute:", find_redundant_directed_connection_brute(e))
        print("dsu  :", find_redundant_directed_connection(e))
        print("---")

"""
Syntax notes (Python):
- cand1 = cand2 = None binds both names to the same initial value.
- for i in range(n - 1, -1, -1) walks indices backwards (last edge first).
- List equality [u, v] == cand2 is element-wise; comparing with None is simply False.
"""
