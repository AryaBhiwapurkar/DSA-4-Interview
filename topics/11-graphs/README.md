# 11. Graphs

## Core Idea
A graph problem is usually three decisions: **what the nodes and edges are** (grid cells, words, courses, variables), **which traversal** (DFS for reachability and components, BFS for shortest paths in unweighted graphs, topological sort for dependencies, Union-Find for incremental connectivity), and **how to mark visited** (a set, a distance array, or overwriting the input). Most grid and implicit-graph problems are one of these templates with a custom neighbour function.

## When to Use
- Count or measure connected regions: flood fill (0200, 0695, 0323).
- "Fewest steps / minimum moves" with equal-cost moves: BFS (0127, 0433, 0909).
- Spreading from many places at once, nearest of many sources: multi-source BFS (0994, 0286).
- Prerequisites, ordering, "is there a cycle in a directed graph": topological sort (0207, 0210).
- Edges arrive one at a time, "does this edge close a cycle", component counts: Union-Find (0684, 0261, 0323).
- Cells that can reach a border / target: reverse search from the target (0130, 0417).
- Ratios or weighted relations: weighted edges, multiply along paths (0399).

## Templates

### Grid DFS / flood fill
```cpp
void dfs(vector<vector<char>>& g, int r, int c) {
    if (r < 0 || c < 0 || r >= (int)g.size() || c >= (int)g[0].size() || g[r][c] != '1') return;
    g[r][c] = '0';                                   // mark visited
    for (int d = 0; d < 4; d++) dfs(g, r + DR[d], c + DC[d]);
}
```
```python
def dfs(r, c):                                       # iterative: no recursion limit
    st = [(r, c)]
    while st:
        r, c = st.pop()
        if 0 <= r < m and 0 <= c < n and g[r][c] == "1":
            g[r][c] = "0"
            st.extend((r + dr, c + dc) for dr, dc in DIRS)
```

### BFS shortest path (single or multi-source)
```cpp
queue<pair<int, int>> q;                             // push every source first for multi-source
for (auto s : sources) { q.push(s); dist[s] = 0; }
while (!q.empty()) {
    auto [r, c] = q.front(); q.pop();
    for (int d = 0; d < 4; d++) {
        int nr = r + DR[d], nc = c + DC[d];
        if (!inside(nr, nc) || blocked(nr, nc) || dist[nr][nc] != -1) continue;
        dist[nr][nc] = dist[r][c] + 1;               // mark on push
        q.push({nr, nc});
    }
}
```
```python
q = deque(sources)
while q:
    for _ in range(len(q)):                          # one level = one step / minute
        u = q.popleft()
        for v in neighbours(u):
            if v not in seen:
                seen.add(v)
                q.append(v)
    steps += 1
```

### Topological sort (Kahn's)
```python
indeg = [0] * n
for a, b in pre:                                     # b -> a
    adj[b].append(a); indeg[a] += 1
q = deque(u for u in range(n) if indeg[u] == 0)
order = []
while q:
    u = q.popleft(); order.append(u)
    for v in adj[u]:
        indeg[v] -= 1
        if indeg[v] == 0:
            q.append(v)
return order if len(order) == n else []              # shorter -> cycle
```

### Union-Find
```cpp
struct DSU {
    vector<int> parent, rank_;
    DSU(int n) : parent(n), rank_(n, 0) { iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    bool unite(int a, int b) {                       // false: already connected (cycle edge)
        a = find(a), b = find(b);
        if (a == b) return false;
        if (rank_[a] < rank_[b]) swap(a, b);
        parent[b] = a;
        if (rank_[a] == rank_[b]) rank_[a]++;
        return true;
    }
};
```
```python
parent = list(range(n))
def find(x):
    while parent[x] != x:
        parent[x] = parent[parent[x]]                # path halving
        x = parent[x]
    return x
```

## Common Variations
- **Return a size, not a count:** DFS returns `1 + sum(neighbours)` (0695).
- **Reverse the direction:** start from the border / ocean and walk the allowed moves backwards (0130, 0417).
- **Implicit graph of strings:** neighbours by single-letter substitution, or wildcard buckets (`h*t`) to avoid the alphabet factor (0433, 0127).
- **Board numbering quirks:** flatten to a 1-D array first, then BFS on integers (0909).
- **Directed cycle detection by DFS:** three colors (new / on path / done); two colors give false positives.
- **Count components with Union-Find:** start at n, decrement on each successful union (0323).
- **Tree check:** exactly n - 1 edges and no failed union (0261).
- **Deep copy:** old → new map doubles as the visited set (0133).
- **Nearest source for every cell:** multi-source BFS seeded with all sources at distance 0 (0542, 0286); a **sum** over all sources needs one BFS per source (0317).
- **Bipartite check:** 2-colour by BFS; a same-colour edge means an odd cycle (0785).
- **Centre of a tree:** trim leaves layer by layer; the last 1-2 nodes are the roots of minimum height (0310).
- **Label islands, then combine:** give each island an id and a size, then each 0 sums its distinct neighbour ids (0827).
- **Equalities then inequalities:** union every `==` first, then check each `!=` against the components (0990).
- **Online Union-Find:** cells added one at a time; count +1 per new land, -1 per successful union (0305).
- **All-pairs reachability on small n:** Floyd–Warshall with booleans, O(n³) (1462).
- **State = node + extra info:** when revisits are allowed, BFS over (node, visited-mask) (0847) or whole board strings (0773) instead of plain nodes.
- **All shortest paths, not one:** level BFS that records parents and removes a level's words only after the level ends, then DFS back from the target (0126).
- **Kill the O(n²) edges:** after expanding a value bucket once, clear it so equal-value teleports are never rescanned (1345).

## ⚠️ Pitfalls
- **Python recursion limit** (~1000) on grids up to 300 × 300: use an explicit stack or BFS.
- **Marking visited on pop** instead of on push makes BFS enqueue the same node many times.
- **Edge direction** in prerequisite pairs: [a, b] means b → a.
- **C++ `map[key]` inserts** a default; use `count`/`find` for existence (e.g. unknown variables in 0399).
- **Off-by-one in level counting:** decide whether the answer counts nodes (0127) or edges (0433).

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Walk a grid and count neighbours** (Easy): 0463
2. **Flood fill a grid with DFS/BFS** (Medium): 0200, 0695
3. **Flood fill with a canonical shape key** (Medium): 0694
4. **Flood from the border, reverse thinking** (Medium): 0130, 1020, 1254, 0417
5. **Count components in an explicit graph** (Medium): 0547, 0323
6. **Graph traversal with an old→new map** (Medium): 0133
7. **Multi-source BFS, distances by levels** (Medium): 0994, 0286, 0542, 1162
8. **BFS on implicit index and board graphs** (Medium): 1306, 0909
9. **BFS over string states** (Medium): 0433, 0752
10. **Topological sort and directed cycle detection** (Medium): 0207, 0210
11. **Reachability closure and leaf trimming on DAGs/trees** (Medium): 1462, 0310
12. **Two-colouring for bipartite checks** (Medium): 0785, 0886
13. **Union-Find for cycles and constraints** (Medium): 0684, 0261, 0990
14. **Union-Find over shared keys** (Medium): 0721
15. **Weighted edges, multiply along paths** (Medium): 0399
16. **Large BFS with wildcard buckets** (Hard): 0127
17. **All shortest paths: BFS parents, then backtrack** (Hard): 0126
18. **BFS with value buckets cleared after use** (Hard): 1345
19. **BFS over whole board configurations** (Hard): 0773
20. **BFS over (node, visited-mask) states** (Hard): 0847
21. **Label islands, then combine neighbours** (Hard): 0827
22. **One BFS per source, accumulate totals** (Hard): 0317
23. **Manhattan distance splits by axis: medians** (Hard): 0296
24. **Online Union-Find as cells appear** (Hard): 0305
25. **Directed extra edge: two parents + Union-Find** (Hard): 0685

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0463 | [Island Perimeter](01-0463-island-perimeter/) | Easy | Count exposed sides per cell | ✅ |
| 2 | 0200 | [Number of Islands](02-0200-number-of-islands/) | Medium | Grid DFS/BFS flood fill | ✅ |
| 2 | 0695 | [Max Area of Island](03-0695-max-area-of-island/) | Medium | Grid DFS | ✅ |
| 3 | 0694 | [Number of Distinct Islands](04-0694-number-of-distinct-islands/) | Medium | Flood fill + canonical shape key | ✅ |
| 4 | 0130 | [Surrounded Regions](05-0130-surrounded-regions/) | Medium | DFS from border | ✅ |
| 4 | 1020 | [Number of Enclaves](06-1020-number-of-enclaves/) | Medium | Flood from border | ✅ |
| 4 | 1254 | [Number of Closed Islands](07-1254-number-of-closed-islands/) | Medium | Flood from the border, count the rest | ✅ |
| 4 | 0417 | [Pacific Atlantic Water Flow](08-0417-pacific-atlantic-water-flow/) | Medium | Reverse DFS from both oceans | ✅ |
| 5 | 0547 | [Number of Provinces](09-0547-number-of-provinces/) | Medium | DFS components / Union-Find | ✅ |
| 5 | 0323 | [Number of Connected Components in an Undirected Graph](10-0323-number-of-connected-components-in-an-undirected-graph/) | Medium | Union-Find / DFS | ✅ |
| 6 | 0133 | [Clone Graph](11-0133-clone-graph/) | Medium | DFS + hashmap old→new | ✅ |
| 7 | 0994 | [Rotting Oranges](12-0994-rotting-oranges/) | Medium | Multi-source BFS | ✅ |
| 7 | 0286 | [Walls and Gates](13-0286-walls-and-gates/) | Medium | Multi-source BFS | ✅ |
| 7 | 0542 | [01 Matrix](14-0542-01-matrix/) | Medium | Multi-source BFS from 0s | ✅ |
| 7 | 1162 | [As Far from Land as Possible](15-1162-as-far-from-land-as-possible/) | Medium | Multi-source BFS from all land | ✅ |
| 8 | 1306 | [Jump Game III](16-1306-jump-game-iii/) | Medium | BFS over indices | ✅ |
| 8 | 0909 | [Snakes and Ladders](17-0909-snakes-and-ladders/) | Medium | BFS on board | ✅ |
| 9 | 0433 | [Minimum Genetic Mutation](18-0433-minimum-genetic-mutation/) | Medium | BFS over strings | ✅ |
| 9 | 0752 | [Open the Lock](19-0752-open-the-lock/) | Medium | BFS on implicit state graph | ✅ |
| 10 | 0207 | [Course Schedule](20-0207-course-schedule/) | Medium | Cycle detection / Kahn's | ✅ |
| 10 | 0210 | [Course Schedule II](21-0210-course-schedule-ii/) | Medium | Topological sort | ✅ |
| 11 | 1462 | [Course Schedule IV](22-1462-course-schedule-iv/) | Medium | Floyd–Warshall reachability | ✅ |
| 11 | 0310 | [Minimum Height Trees](23-0310-minimum-height-trees/) | Medium | Leaf trimming (tree centre) | ✅ |
| 12 | 0785 | [Is Graph Bipartite?](24-0785-is-graph-bipartite/) | Medium | BFS 2-colouring | ✅ |
| 12 | 0886 | [Possible Bipartition](25-0886-possible-bipartition/) | Medium | BFS 2-colouring on the dislike graph | ✅ |
| 13 | 0684 | [Redundant Connection](26-0684-redundant-connection/) | Medium | Union-Find | ✅ |
| 13 | 0261 | [Graph Valid Tree](27-0261-graph-valid-tree/) | Medium | n-1 edges + connected | ✅ |
| 13 | 0990 | [Satisfiability of Equality Equations](28-0990-satisfiability-of-equality-equations/) | Medium | Union-Find, == then != | ✅ |
| 14 | 0721 | [Accounts Merge](29-0721-accounts-merge/) | Medium | Union-Find over shared emails | ✅ |
| 15 | 0399 | [Evaluate Division](30-0399-evaluate-division/) | Medium | Weighted graph DFS / weighted Union-Find | ✅ |
| 16 | 0127 | [Word Ladder](31-0127-word-ladder/) | Hard | BFS with wildcard buckets | ✅ |
| 17 | 0126 | [Word Ladder II](32-0126-word-ladder-ii/) | Hard | Level BFS + parents map, backtrack paths | ✅ |
| 18 | 1345 | [Jump Game IV](33-1345-jump-game-iv/) | Hard | BFS with value buckets cleared after use | ✅ |
| 19 | 0773 | [Sliding Puzzle](34-0773-sliding-puzzle/) | Hard | BFS over board strings | ✅ |
| 20 | 0847 | [Shortest Path Visiting All Nodes](35-0847-shortest-path-visiting-all-nodes/) | Hard | BFS over (node, mask) states | ✅ |
| 21 | 0827 | [Making A Large Island](36-0827-making-a-large-island/) | Hard | Label islands + sizes, try each 0 | ✅ |
| 22 | 0317 | [Shortest Distance from All Buildings](37-0317-shortest-distance-from-all-buildings/) | Hard | BFS per building + reach count | ✅ |
| 23 | 0296 | [Best Meeting Point](38-0296-best-meeting-point/) | Hard | Median per axis (Manhattan splits) | ✅ |
| 24 | 0305 | [Number of Islands II](39-0305-number-of-islands-ii/) | Hard | Online Union-Find | ✅ |
| 25 | 0685 | [Redundant Connection II](40-0685-redundant-connection-ii/) | Hard | Two-parent candidates + Union-Find | ✅ |
