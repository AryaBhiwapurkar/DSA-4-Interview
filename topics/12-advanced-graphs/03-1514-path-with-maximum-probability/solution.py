"""
1514. Path with Maximum Probability  |  Medium  |  Advanced Graphs
Link: https://leetcode.com/problems/path-with-maximum-probability/

Problem: Undirected graph with edge success probabilities; max product of
         probabilities on a path start -> end (0 if unreachable).

Examples:
  n=3, [[0,1],[1,2],[0,2]], [0.5,0.5,0.2], 0 -> 2                      -> 0.25000
  n=3, [[0,1],[1,2],[0,2]], [0.5,0.5,0.3], 0 -> 2                      -> 0.30000
  n=3, [[0,1]],             [0.5],         0 -> 2                      -> 0.00000
  n=5, [[0,1],[1,4],[0,2],[2,3],[3,4]], [0.5,0.5,0.9,0.9,0.9], 0 -> 4  -> 0.72900

Approaches:
  1. Bellman-Ford relaxation           O(V * E) time, O(V) space
  2. Dijkstra with a max-heap  ⭐      O(E log V) time, O(V + E) space   <- go-to
"""

import heapq


# ---------- Approach 1: Bellman-Ford Relaxation ----------
def max_probability_bf(n: int, edges: list[list[int]], p: list[float], start: int, end: int) -> float:
    best = [0.0] * n
    best[start] = 1.0
    for _ in range(n - 1):
        changed = False
        for (a, b), w in zip(edges, p):
            if best[a] * w > best[b]:  # both directions
                best[b], changed = best[a] * w, True
            if best[b] * w > best[a]:
                best[a], changed = best[b] * w, True
        if not changed:  # converged early
            break
    return best[end]


# ---------- Approach 2: Dijkstra with a Max-heap ⭐ ----------
def max_probability(n: int, edges: list[list[int]], succ_prob: list[float], start: int, end: int) -> float:
    adj = [[] for _ in range(n)]
    for (a, b), w in zip(edges, succ_prob):
        adj[a].append((b, w))
        adj[b].append((a, w))
    best = [0.0] * n
    best[start] = 1.0
    pq = [(-1.0, start)]  # negate: heapq is a min-heap
    while pq:
        neg, u = heapq.heappop(pq)
        prob = -neg
        if u == end:  # first pop of end is optimal
            return prob
        if prob < best[u]:  # stale entry
            continue
        for v, w in adj[u]:
            if prob * w > best[v]:  # multiply, never increases
                best[v] = prob * w
                heapq.heappush(pq, (-best[v], v))
    return 0.0


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [(3, [[0, 1], [1, 2], [0, 2]], [0.5, 0.5, 0.2], 0, 2), (3, [[0, 1], [1, 2], [0, 2]], [0.5, 0.5, 0.3], 0, 2),
             (3, [[0, 1]], [0.5], 0, 2), (5, [[0, 1], [1, 4], [0, 2], [2, 3], [3, 4]], [0.5, 0.5, 0.9, 0.9, 0.9], 0, 4)]
    for n, e, p, s, t in tests:
        print(f"bellman : {max_probability_bf(n, e, p, s, t):.5f}")
        print(f"dijkstra: {max_probability(n, e, p, s, t):.5f}")
        print("---")

"""
Syntax notes (Python):
- zip(edges, probs) with (a, b), w unpacking walks edges and weights together.
- Push (-prob, node) to use heapq as a max-heap; negate again on pop.
- best[b], changed = new, True updates two variables in one statement.
"""
