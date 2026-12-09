"""
0990. Satisfiability of Equality Equations  |  Medium  |  Graphs
Link: https://leetcode.com/problems/satisfiability-of-equality-equations/

Problem: Can integers be assigned to letters so that every "x==y" / "x!=y" holds?

Examples:
  ["a==b","b!=a"]                 -> false
  ["b==a","a==b"]                 -> true
  ["a==b","b==c","a==c"]          -> true
  ["a==b","b!=c","c==a"]          -> false
  ["c==c","b==d","x!=z"]          -> true
  ["a!=a"]                        -> false

Approaches:
  1. Graph + DFS components   O(n + 26) time, O(n) space
  2. Union-Find  ⭐           O(n * alpha(26)) time, O(26) space   <- go-to
"""

from collections import defaultdict


# ---------- Approach 1: Graph + DFS Components ----------
def equations_possible_dfs(eqs: list[str]) -> bool:
    adj = defaultdict(list)
    for e in eqs:
        if e[1] == "=":
            adj[e[0]].append(e[3])
            adj[e[3]].append(e[0])
    comp: dict[str, str] = {}
    for s in "abcdefghijklmnopqrstuvwxyz":
        if s in comp:
            continue
        comp[s], st = s, [s]
        while st:
            u = st.pop()
            for v in adj[u]:
                if v not in comp:
                    comp[v] = s
                    st.append(v)
    return all(comp[e[0]] != comp[e[3]] for e in eqs if e[1] == "!")


# ---------- Approach 2: Union-Find ⭐ ----------
def equations_possible(equations: list[str]) -> bool:
    parent = list(range(26))

    def find(x: int) -> int:
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    idx = lambda ch: ord(ch) - ord("a")
    for e in equations:  # pass 1: all equalities first
        if e[1] == "=":
            parent[find(idx(e[0]))] = find(idx(e[3]))
    return all(find(idx(e[0])) != find(idx(e[3])) for e in equations if e[1] == "!")  # pass 2


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [["a==b", "b!=a"], ["b==a", "a==b"], ["a==b", "b==c", "a==c"], ["a==b", "b!=c", "c==a"],
             ["c==c", "b==d", "x!=z"], ["a!=a"]]
    for t in tests:
        print("dfs:", str(equations_possible_dfs(t)).lower())
        print("dsu:", str(equations_possible(t)).lower())
        print("---")

"""
Syntax notes (Python):
- ord(ch) - ord("a") maps a letter to 0..25.
- all(... for e in eqs if cond) checks only the filtered equations.
- defaultdict(list) builds adjacency lists without key checks.
"""
