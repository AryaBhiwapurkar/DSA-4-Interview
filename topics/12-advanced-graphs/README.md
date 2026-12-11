# 12. Advanced Graphs

## Core Idea
Once edges have **weights**, or the path has to satisfy a global property, BFS isn't enough. Four tools cover this topic: **Dijkstra** (shortest path, non-negative weights; works for any path cost that never decreases as the path grows, like sum or max), **Bellman-Ford** (relax every edge in rounds; round i = paths with at most i edges, so it handles edge-count limits and negative weights), **MST** (Prim's grows a tree from a node, Kruskal's adds the cheapest edges with Union-Find), and **Eulerian paths** (Hierholzer: use every edge once via post-order DFS). Topological sort from 11 Graphs comes back when the graph has to be built from indirect clues.

## When to Use
- Shortest path / earliest arrival with non-negative weights: Dijkstra (0743).
- Path cost is the max (or min) cell / edge on the path: Dijkstra with `max` instead of `+`, or binary search + flood fill (0778).
- "At most k stops / edges": Bellman-Ford with k+1 rounds on a copied array (0787).
- Connect everything at minimum total cost: MST. Complete graph → array Prim's O(n²) (1584); sparse edge list → Kruskal.
- Use every edge exactly once: Hierholzer (0332).
- Order hidden in sorted data: build edges from adjacent pairs, then topological sort (0269).

## Templates

### Dijkstra (lazy heap)
```cpp
vector<int> dist(n, INT_MAX);
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;   // (dist, node)
dist[src] = 0; pq.push({0, src});
while (!pq.empty()) {
    auto [d, u] = pq.top(); pq.pop();
    if (d > dist[u]) continue;                       // stale entry
    for (auto [v, w] : adj[u])
        if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
}
```
```python
dist = [inf] * n; dist[src] = 0
pq = [(0, src)]
while pq:
    d, u = heapq.heappop(pq)
    if d > dist[u]:
        continue
    for v, w in adj[u]:
        if d + w < dist[v]:
            dist[v] = d + w
            heapq.heappush(pq, (dist[v], v))
```

### Bellman-Ford with an edge limit
```python
price = [inf] * n; price[src] = 0
for _ in range(k + 1):                               # round i: paths with <= i+1 edges
    nxt = price[:]                                   # read old, write new
    for u, v, w in edges:
        nxt[v] = min(nxt[v], price[u] + w)
    price = nxt
```

### Prim's on a complete graph (O(n²))
```cpp
vector<int> dist(n, INT_MAX); vector<bool> in(n, false);
dist[0] = 0; int total = 0;
for (int it = 0; it < n; it++) {
    int u = -1;
    for (int v = 0; v < n; v++) if (!in[v] && (u == -1 || dist[v] < dist[u])) u = v;
    in[u] = true; total += dist[u];
    for (int v = 0; v < n; v++) if (!in[v]) dist[v] = min(dist[v], cost(u, v));
}
```

### Hierholzer (Eulerian path)
```python
for a, b in sorted(edges, reverse=True):             # pop() gives the smallest
    adj[a].append(b)
route = []
def visit(u):
    while adj[u]:
        visit(adj[u].pop())
    route.append(u)                                  # post-order
visit(start)
return route[::-1]
```

## Common Variations
- **Minimax path cost:** key = `max(key, w)` in Dijkstra (0778, 1631).
- **State-augmented Dijkstra:** put extra info (stops used, fuel, time) into the heap entry and dominate on it (0787 approach 1).
- **Kruskal vs Prim:** Kruskal = sort edges + DSU, best for sparse explicit edges; Prim with an array = O(n²), best for dense or complete graphs.
- **Topological sort from comparisons:** first differing letter of adjacent words gives one edge (0269).
- **Lexicographically smallest Eulerian path:** sort the adjacency lists, then Hierholzer (0332).
- **Maximise a product of probabilities:** max-heap Dijkstra with `p * w` (weights ≤ 1 keep it monotone) (1514).
- **Bridges:** Tarjan disc/low; tree edge u→v is a bridge iff `low[v] > disc[u]` (1192).
- **Verify a custom order:** rank map + compare adjacent words only (0953).
- **Maximin path:** max-heap Dijkstra with key = `min(key, cell)` (1102), the mirror of minimax (0778, 1631).
- **Cut vertices:** Tarjan with `low[v] >= disc[u]` for non-roots, ≥ 2 DFS children for the root; when an answer is bounded (≤ 2), just test 0 and 1 directly (1568).

## ⚠️ Pitfalls
- **Dijkstra with negative edges** is wrong; use Bellman-Ford.
- **Plain Dijkstra with a stop limit** fails: the cheapest route to a node may use too many stops (0787).
- **Relaxing in place** in a limited-round Bellman-Ford chains several edges in one round.
- **C++ `INT_MAX + w` overflow:** check reachability before adding.
- **Pre-order append in Hierholzer** produces the greedy (possibly invalid) route; append after the loop.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Custom order check on adjacent words** (Easy): 0953
2. **Dijkstra with a min-heap** (Medium): 0743
3. **Dijkstra variants: products, minimax and maximin paths** (Medium): 1514, 1631, 1102
4. **Minimum spanning tree: Prim's, then Kruskal with DSU** (Medium): 1584, 1135
5. **Bellman-Ford with an edge limit** (Medium): 0787
6. **Minimax Dijkstra on a grid** (Hard): 0778
7. **Build edges from order, then topo sort** (Hard): 0269
8. **Eulerian path with Hierholzer** (Hard): 0332
9. **Tarjan low-link to find bridges** (Hard): 1192
10. **Cut vertices: the answer is always 0, 1 or 2** (Hard): 1568

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0953 | [Verifying an Alien Dictionary](01-0953-verifying-an-alien-dictionary/) | Easy | Rank map, adjacent pairs | ✅ |
| 2 | 0743 | [Network Delay Time](02-0743-network-delay-time/) | Medium | Dijkstra | ✅ |
| 3 | 1514 | [Path with Maximum Probability](03-1514-path-with-maximum-probability/) | Medium | Max-heap Dijkstra, multiply | ✅ |
| 3 | 1631 | [Path With Minimum Effort](04-1631-path-with-minimum-effort/) | Medium | Dijkstra on max edge | ✅ |
| 3 | 1102 | [Path With Maximum Minimum Value](05-1102-path-with-maximum-minimum-value/) | Medium | Maximin Dijkstra with a max-heap | ✅ |
| 4 | 1584 | [Min Cost to Connect All Points](06-1584-min-cost-to-connect-all-points/) | Medium | MST (Prim's) | ✅ |
| 4 | 1135 | [Connecting Cities With Minimum Cost](07-1135-connecting-cities-with-minimum-cost/) | Medium | MST with Kruskal (sort edges + DSU) | ✅ |
| 5 | 0787 | [Cheapest Flights Within K Stops](08-0787-cheapest-flights-within-k-stops/) | Medium | Bellman-Ford, k+1 rounds | ✅ |
| 6 | 0778 | [Swim in Rising Water](09-0778-swim-in-rising-water/) | Hard | Dijkstra on max edge | ✅ |
| 7 | 0269 | [Alien Dictionary](10-0269-alien-dictionary/) | Hard | Topological sort on chars | ✅ |
| 8 | 0332 | [Reconstruct Itinerary](11-0332-reconstruct-itinerary/) | Hard | Hierholzer (Eulerian path) | ✅ |
| 9 | 1192 | [Critical Connections in a Network](12-1192-critical-connections-in-a-network/) | Hard | Tarjan's bridges | ✅ |
| 10 | 1568 | [Minimum Number of Days to Disconnect Island](13-1568-minimum-number-of-days-to-disconnect-island/) | Hard | Answer ≤ 2: try each cell, or articulation points | ✅ |
