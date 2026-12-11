---
number: 785
title: Is Graph Bipartite?
difficulty: Medium
topic: Graphs
pattern: Two-colour BFS/DFS over every component
link: https://leetcode.com/problems/is-graph-bipartite/
lists: [Interview Extras]
followup_of: []
related: ["0886 Possible Bipartition", "0207 Course Schedule", "0261 Graph Valid Tree"]
---

# 0785. Is Graph Bipartite?

## ⚡ 30-Second Summary
**Pattern:** Graph 2-colouring
**Key insight:** A graph is bipartite iff it can be coloured with two colours so that every edge joins different colours, which is the same as having no odd cycle. BFS from every uncoloured node, giving neighbours the opposite colour; an edge between two nodes of the same colour means it's not bipartite. The graph may be disconnected, so start from every node.
**Go-to:** BFS colouring, O(V + E) time, O(V) space

## Problem
Given an undirected graph as an adjacency list, return whether its nodes can be split into two sets so that every edge connects a node from one set to a node from the other. [LeetCode](https://leetcode.com/problems/is-graph-bipartite/)

**Examples:**
```
Input:  graph = [[1,2,3],[0,2],[0,1,3],[0,2]]
Output: false
Why:    0, 1, 2 form a triangle (an odd cycle), which can't be 2-coloured.

Input:  graph = [[1,3],[0,2],[1,3],[0,2]]
Output: true
Why:    Sets {0, 2} and {1, 3}.
```

**Constraints:**
- 1 ≤ n ≤ 100; no self-loops or parallel edges; the graph may be disconnected.

## Hints
<details><summary>Hint 1</summary>
Try to colour the nodes black and white so that every edge has two different colours. When does that fail?
</details>
<details><summary>Hint 2</summary>
When some edge forces two nodes that already share a colour, i.e. an odd cycle. Which traversal spreads colours naturally?
</details>
<details><summary>Hint 3</summary>
BFS/DFS: colour the start 0, neighbours 1 − colour. If a neighbour already has the same colour, return false. Repeat for every uncoloured node (disconnected graphs).
</details>

## Clarifying Questions
- Disconnected graph? (Yes, possible: check every component.)
- Undirected, symmetric adjacency? (Yes.)
- Isolated nodes? (Fine: trivially colourable.)

## Example Walkthrough
Example 1: colour 0 = A; neighbours 1, 2, 3 = B. Then from 1: neighbour 2 is also B → conflict → false.

## Approaches

### 1. Union-Find: O(E · α(V)) time, O(V) space
All neighbours of u must end up on the same side, opposite to u. Union all of u's neighbours together; if u is ever in the same set as one of its neighbours → false.

### 2. BFS Colouring ⭐ Go-to: O(V + E) time, O(V) space
Colour array initialised to −1; BFS each uncoloured component.
**Why it's the go-to:** direct, linear, and easy to explain (odd cycle ⇔ conflict).

## Dry Run (Approach 2)
graph = [[1,3],[0,2],[1,3],[0,2]]

| pop | colour | neighbours | action |
|-----|--------|------------|--------|
| 0 | A | 1, 3 | colour B, push |
| 1 | B | 0 (A ✓), 2 | 2 = A |
| 3 | B | 0 (A ✓), 2 (A ✓) | ok |
| 2 | A | 1 (B ✓), 3 (B ✓) | ok → **true** |

## Edge Case Check
- Isolated nodes → true. ✅
- Disconnected with one bad component (`[[1],[0],[3,4],[2,4],[2,3]]`) → false. ✅
- A single edge → true. ✅

## ⚠️ Pitfalls
- **Starting BFS only from node 0:** misses other components.
- **Using 0 as "uncoloured" while 0 is also a colour:** use −1 for uncoloured.
- **Union-Find variant: uniting u with its neighbours** (wrong): neighbours go together, u goes opposite.

## 🎯 What the Interviewer Wants
- The 2-colouring ⇔ no odd cycle connection.
- Handling disconnected graphs.

## Follow-ups
- **Same check from a "dislikes" edge list:** [LC 0886 Possible Bipartition](../25-0886-possible-bipartition/)
- **Cycle detection in a directed graph:** [LC 0207 Course Schedule](../20-0207-course-schedule/)
- **Tree check (connected + no cycle):** [LC 0261 Graph Valid Tree](../27-0261-graph-valid-tree/)
