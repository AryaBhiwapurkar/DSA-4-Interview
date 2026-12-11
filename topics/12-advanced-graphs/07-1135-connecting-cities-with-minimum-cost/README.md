---
number: 1135
title: Connecting Cities With Minimum Cost
difficulty: Medium
topic: Advanced Graphs
pattern: Minimum spanning tree with Kruskal (sort edges + Union-Find)
link: https://leetcode.com/problems/connecting-cities-with-minimum-cost/
lists: [Interview Extras]
followup_of: ["1584 Min Cost to Connect All Points"]
related: ["1584 Min Cost to Connect All Points", "0684 Redundant Connection", "0323 Number of Connected Components in an Undirected Graph"]
---

# 1135. Connecting Cities With Minimum Cost

## ⚡ 30-Second Summary
**Pattern:** Minimum spanning tree over an explicit edge list
**Key insight:** The cheapest way to connect every city is an MST. With the edges given as a list, Kruskal is the natural fit: sort edges by cost and take each edge that joins two different components (Union-Find). Stop after n − 1 edges; if you run out first, the graph is disconnected → −1.
**Go-to:** Kruskal + Union-Find, O(E log E) time, O(n) space

## Problem
(LeetCode Premium.) There are `n` cities labelled 1..n and a list of possible connections `[a, b, cost]` (undirected). Return the minimum total cost to connect all cities so every pair is reachable, or −1 if that's impossible. [LeetCode](https://leetcode.com/problems/connecting-cities-with-minimum-cost/)

**Examples:**
```
Input:  n = 3, connections = [[1,2,5],[1,3,6],[2,3,1]]
Output: 6
Why:    Take 2–3 (1) and 1–2 (5); the 1–3 edge (6) would only close a cycle.

Input:  n = 4, connections = [[1,2,3],[3,4,4]]
Output: -1
Why:    {1,2} and {3,4} have no edge between them.
```

**Constraints:**
- 1 ≤ n ≤ 10⁴; 1 ≤ connections.length ≤ 10⁴; cost ≤ 10⁵.
- Cities are 1-indexed.

## Hints
<details><summary>Hint 1</summary>
What kind of subgraph connects all nodes with the least total weight?
</details>
<details><summary>Hint 2</summary>
A minimum spanning tree. Given a plain edge list, which MST algorithm is simplest?
</details>
<details><summary>Hint 3</summary>
Sort edges by cost. For each edge, union its endpoints if they're in different sets and add the cost. Count accepted edges; n − 1 accepted means connected, otherwise −1.
</details>

## Clarifying Questions
- Are cities 0- or 1-indexed? (1-indexed.)
- Can there be several edges between the same pair? (Yes; the cheaper one wins naturally.)
- n = 1? (Already connected, cost 0.)

## Example Walkthrough
Example 1: sorted edges (2,3,1), (1,2,5), (1,3,6). Take 2–3 (total 1), take 1–2 (total 6, 2 edges = n − 1) → stop → 6.

## Approaches

### 1. Prim with a Min-heap: O(E log E) time, O(n + E) space
Build an adjacency list, start from city 1, repeatedly pop the cheapest edge to an unvisited city. If fewer than n cities get visited → −1.

### 2. Kruskal + Union-Find ⭐ Go-to: O(E log E) time, O(n) space
Sort edges, union across components, stop at n − 1 edges.
**Why it's the go-to:** the input is already an edge list, so there's no adjacency list to build, and the −1 check falls out of the edge count.

## Dry Run (Approach 2)
n = 4, edges [[1,2,3],[2,3,1],[3,4,4],[1,4,2]] → sorted by cost: (2,3,1), (1,4,2), (1,2,3), (3,4,4).

| edge | find(a), find(b) | action | total | edges used |
|------|------------------|--------|-------|------------|
| 2–3 (1) | 2, 3 | union | 1 | 1 |
| 1–4 (2) | 1, 4 | union | 3 | 2 |
| 1–2 (3) | 1, 2 (different) | union | 6 | 3 = n − 1 → stop |

Answer **6**.

## Edge Case Check
- n = 1 → 0 (no edge needed). ✅
- Disconnected graph → fewer than n − 1 unions → −1. ✅
- Duplicate edges between the same pair → the second is skipped as a cycle. ✅

## ⚠️ Pitfalls
- **1-indexed cities:** size the DSU n + 1, or subtract 1.
- **Forgetting the −1 case:** check the accepted-edge count, not just the total.
- **Union-Find without path compression:** still passes here, but it's O(n) per find in the worst case.

## 🎯 What the Interviewer Wants
- Recognising MST, and choosing Kruskal for an edge list (Prim for dense / implicit graphs).
- A clean Union-Find with the connectivity check.

## Follow-ups
- **Complete graph of points (Prim is better there):** [LC 1584 Min Cost to Connect All Points](../06-1584-min-cost-to-connect-all-points/)
- **Union-Find to detect the cycle edge:** [LC 0684 Redundant Connection](../../11-graphs/26-0684-redundant-connection/)
- **Count components with Union-Find:** [LC 0323 Number of Connected Components in an Undirected Graph](../../11-graphs/10-0323-number-of-connected-components-in-an-undirected-graph/)
