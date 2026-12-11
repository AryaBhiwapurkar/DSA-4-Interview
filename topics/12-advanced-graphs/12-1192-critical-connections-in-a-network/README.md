---
number: 1192
title: Critical Connections in a Network
difficulty: Hard
topic: Advanced Graphs
pattern: Tarjan's bridges: discovery time + low-link in one DFS
link: https://leetcode.com/problems/critical-connections-in-a-network/
lists: [Interview Extras]
followup_of: []
related: ["0684 Redundant Connection", "0261 Graph Valid Tree", "1568 Minimum Number of Days to Disconnect Island"]
---

# 1192. Critical Connections in a Network

## ⚡ 30-Second Summary
**Pattern:** Find bridges with Tarjan's low-link values
**Key insight:** DFS the graph, stamping each node with a discovery time `disc[u]`. Let `low[u]` be the earliest discovery time reachable from u's DFS subtree using **one back edge** (not the edge to its parent). A tree edge u → v is a bridge iff `low[v] > disc[u]`: nothing under v can climb back to u or above without that edge.
**Go-to:** Tarjan's algorithm, O(V + E) time, O(V + E) space

## Problem
Given n servers and undirected connections forming a connected network, return all **critical connections**: edges whose removal disconnects some servers. [LeetCode](https://leetcode.com/problems/critical-connections-in-a-network/)

**Examples:**
```
Input:  n = 4, connections = [[0,1],[1,2],[2,0],[1,3]]
Output: [[1,3]]
Why:    0-1-2 form a cycle (no bridges); 1-3 is the only link to server 3.

Input:  n = 2, connections = [[0,1]]
Output: [[0,1]]
Why:    The only edge.
```

**Constraints:**
- 2 ≤ n ≤ 10⁵; n − 1 ≤ E ≤ 10⁵; connected; no repeated connections.

## Hints
<details><summary>Hint 1</summary>
Removing each edge and checking connectivity is O(E · (V + E)). Which edges can never be critical?
</details>
<details><summary>Hint 2</summary>
Edges on a cycle. In a DFS tree, a tree edge u–v lies on a cycle iff some node in v's subtree has a back edge to u or an ancestor of u. How can you compute that in one pass?
</details>
<details><summary>Hint 3</summary>
disc[u] = DFS visit time; low[u] = min(disc[u], disc of back-edge targets, low of children). After visiting child v: if low[v] > disc[u], u–v is a bridge.
</details>

## Clarifying Questions
- Connected graph? (Yes.)
- Output order? (Any; the code prints each edge as [min, max], sorted.)
- Parallel edges? (Not in this problem, but skipping the parent by **edge id** handles them correctly.)

## Example Walkthrough
Example 1 from node 0: disc 0 → 1 → 2 (back edge 2–0 → low[2] = 0) → low[1] = 0. Then 1 → 3: disc[3] = 3, low[3] = 3 > disc[1] = 1 → [1,3] is a bridge. Edge 0–1: low[1] = 0, not > 0 → not a bridge.

## Approaches

### 1. Remove Each Edge, Check Connectivity: O(E · (V + E)) time, O(V + E) space
For every edge, BFS without it and see whether all nodes are still reached.

### 2. Tarjan's Bridges ⭐ Go-to: O(V + E) time, O(V + E) space
One DFS computing disc/low.
**Why it's the go-to:** linear, and the expected answer for "bridges" in interviews.

## Dry Run (Approach 2)
n = 5, edges [[0,1],[1,2],[2,0],[1,3],[3,4]], DFS from 0.

| node | disc | low (final) | tree edge from parent | bridge? (low[child] > disc[parent]) |
|------|------|-------------|-----------------------|--------------------------------------|
| 0 | 0 | 0 | – | – |
| 1 | 1 | 0 | 0–1 | 0 > 0? no |
| 2 | 2 | 0 (back edge to 0) | 1–2 | 0 > 1? no |
| 3 | 3 | 3 | 1–3 | 3 > 1? **yes** |
| 4 | 4 | 4 | 3–4 | 4 > 3? **yes** |

## Edge Case Check
- A tree → every edge is a bridge. ✅
- A single cycle → no bridges. ✅
- Two cycles joined by one edge → just that edge. ✅

## ⚠️ Pitfalls
- **Using `low[v] >= disc[u]`:** that's the articulation-point test; bridges need strict `>`.
- **Updating low through the parent edge:** skip it (by edge id), or every edge looks like it's on a cycle.
- **Back edge update with `low[v]` instead of `disc[v]`:** the textbook uses disc[v] for back edges (both work for bridges, but disc is the safe habit).
- **Recursion depth 10⁵:** Python needs a raised limit (or an iterative DFS); C++ is usually fine.

## 🎯 What the Interviewer Wants
- The disc/low definitions and the bridge condition.
- O(V + E) with correct parent-edge handling.

## Follow-ups
- **Find the one extra edge that makes a cycle:** [LC 0684 Redundant Connection](../../11-graphs/26-0684-redundant-connection/)
- **Tree check:** [LC 0261 Graph Valid Tree](../../11-graphs/27-0261-graph-valid-tree/)
- **Articulation points on a grid:** [LC 1568 Minimum Number of Days to Disconnect Island](../13-1568-minimum-number-of-days-to-disconnect-island/)
