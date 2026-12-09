---
number: 547
title: Number of Provinces
difficulty: Medium
topic: Graphs
pattern: Count connected components (DFS or Union-Find) on an adjacency matrix
link: https://leetcode.com/problems/number-of-provinces/
lists: [Interview Extras]
followup_of: []
related: ["0323 Number of Connected Components in an Undirected Graph", "0200 Number of Islands", "0684 Redundant Connection"]
---

# 0547. Number of Provinces

## ⚡ 30-Second Summary
**Pattern:** Connected components
**Key insight:** Cities are nodes and `isConnected[i][j] = 1` is an edge. A province is a connected component. Start a DFS from every unvisited city; each start is one new province. The input is an n × n matrix, so the scan alone is O(n²).
**Go-to:** DFS over the matrix, O(n²) time, O(n) space

## Problem
Given an n × n symmetric matrix where `isConnected[i][j] = 1` means cities i and j are directly connected, return the number of groups of cities connected directly or indirectly. [LeetCode](https://leetcode.com/problems/number-of-provinces/)

**Examples:**
```
Input:  isConnected = [[1,1,0],[1,1,0],[0,0,1]]
Output: 2
Why:    Cities 0 and 1 form one group; city 2 is alone.

Input:  isConnected = [[1,0,0],[0,1,0],[0,0,1]]
Output: 3
Why:    No connections, so every city is its own province.
```

**Constraints:**
- 1 ≤ n ≤ 200; the matrix is symmetric with 1s on the diagonal.

## Hints
<details><summary>Hint 1</summary>
Draw it as a graph. What is a province in graph terms?
</details>
<details><summary>Hint 2</summary>
A connected component. How do you count components?
</details>
<details><summary>Hint 3</summary>
For each city not yet visited: count += 1, then DFS/BFS marking everything reachable (row i of the matrix lists i's neighbours). Union-Find works too: n minus the number of successful unions.
</details>

## Clarifying Questions
- Is the matrix symmetric? (Yes, connections are undirected.)
- Diagonal always 1? (Yes; ignore it.)
- Size? (n ≤ 200, so O(n²) is trivial.)

## Example Walkthrough
Example 1: start at 0 → visit 1 (row 0 has a 1 at column 1) → province 1. City 2 unvisited → province 2. Total 2.

## Approaches

### 1. DFS ⭐ Go-to: O(n²) time, O(n) space
Visited array; DFS along row i of the matrix.
**Why it's the go-to:** the shortest code; the matrix already is the adjacency structure.

### 2. Union-Find: O(n² · α(n)) time, O(n) space
Union every pair with a 1; the answer is n minus the successful unions. Better if edges arrive one at a time.

## Dry Run (Approach 1)
`[[1,0,0,1],[0,1,1,0],[0,1,1,1],[1,0,1,1]]`

| start | DFS visits | provinces |
|-------|------------|-----------|
| 0 | 0 → 3 → 2 → 1 | 1 |
| 1, 2, 3 | already visited | **1** |

## Edge Case Check
- n = 1 → 1. ✅
- No connections → n. ✅
- Fully connected → 1. ✅

## ⚠️ Pitfalls
- **Treating it as a grid problem (islands):** `isConnected[i][j]` is an edge between cities i and j, not a cell.
- **Counting the diagonal as an edge:** harmless for DFS (the node is already visited), but don't count it as a union.
- **Union-Find without path compression or union by rank:** fine at n = 200, but know the optimisations.

## 🎯 What the Interviewer Wants
- Recognising components on an adjacency matrix.
- Either DFS or Union-Find, with complexity.

## Follow-ups
- **Edge list input:** [LC 0323 Number of Connected Components in an Undirected Graph](../08-0323-number-of-connected-components-in-an-undirected-graph/)
- **Components on a grid:** [LC 0200 Number of Islands](../02-0200-number-of-islands/)
- **Union-Find to detect the extra edge:** [LC 0684 Redundant Connection](../22-0684-redundant-connection/)
