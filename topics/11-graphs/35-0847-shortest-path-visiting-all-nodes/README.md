---
number: 847
title: Shortest Path Visiting All Nodes
difficulty: Hard
topic: Graphs
pattern: BFS over (node, visited-mask) states, multi-source start
link: https://leetcode.com/problems/shortest-path-visiting-all-nodes/
lists: [Interview Extras]
followup_of: []
related: ["0773 Sliding Puzzle", "0980 Unique Paths III", "0943 Find the Shortest Superstring"]
---

# 0847. Shortest Path Visiting All Nodes

## ⚡ 30-Second Summary
**Pattern:** BFS on an augmented state (where I am, which nodes I've seen)
**Key insight:** You may revisit nodes and edges, so plain BFS over nodes isn't enough. Two walks that stand on the same node but have seen different sets are different situations. Make the state `(node, mask)`, where `mask` is the set of visited nodes as a bitmask (n ≤ 12, so at most 12 · 4096 states). Start BFS from **every** node at once with `mask = 1 << i`. The first time any state has `mask == all`, its distance is the answer.
**Go-to:** Multi-source BFS on (node, mask), O(2ⁿ · n²) time, O(2ⁿ · n) space

## Problem
Given an undirected connected graph of n nodes as an adjacency list, return the length of the shortest walk that visits every node. You may start and end anywhere, and revisit nodes and edges. [LeetCode](https://leetcode.com/problems/shortest-path-visiting-all-nodes/)

**Examples:**
```
Input:  graph = [[1,2,3],[0],[0],[0]]
Output: 4
Why:    A star: 1 → 0 → 2 → 0 → 3 has to come back through the centre.

Input:  graph = [[1],[0,2,4],[1,3,4],[2],[1,2]]
Output: 4
Why:    0 → 1 → 4 → 2 → 3 covers all five nodes with no backtracking.
```

**Constraints:**
- 1 ≤ n ≤ 12; the graph is connected and undirected.

## Hints
<details><summary>Hint 1</summary>
Revisiting is allowed, so "visited node" can't be the BFS visited rule. What extra information describes where a walk stands?
</details>
<details><summary>Hint 2</summary>
n ≤ 12 suggests a bitmask of visited nodes. How many (node, mask) states are there?
</details>
<details><summary>Hint 3</summary>
BFS over (node, mask), seeded with (i, 1 << i) for every i at distance 0. Moving to v gives (v, mask | 1 << v). Return the distance of the first state whose mask has all bits set.
</details>

## Clarifying Questions
- Can I revisit nodes and edges? (Yes.)
- Any start node? (Yes, choose freely.)
- Single node? (Answer 0.)
- Is the graph connected? (Yes, guaranteed.)

## Example Walkthrough
Example 1 (star with centre 0): starting at leaf 1, the walk 1 → 0 → 2 → 0 → 3 reaches mask 1111 after 4 moves. No 3-move walk can visit three leaves because each leaf-to-leaf trip passes the centre.

## Approaches

### 1. All-pairs Distances + Bitmask DP: O(2ⁿ · n²) time, O(2ⁿ · n) space
BFS from each node for `dist[i][j]`. `dp[mask][i]` = shortest walk that has visited `mask` and ends at i, with `dp[1 << i][i] = 0`, and transitions `dp[mask | 1 << j][j] = min(dp[mask][i] + dist[i][j])`. Answer: `min dp[all][i]`. This is the Travelling Salesman DP; it works but needs two phases.

### 2. Multi-source BFS on (node, mask) ⭐ Go-to: O(2ⁿ · n²) time, O(2ⁿ · n) space
Each state is pushed once, and every edge is unit length, so BFS order = distance order.
**Why it's the go-to:** one BFS, no DP indexing, and the state idea transfers to many "collect everything" grid problems.

## Dry Run (Approach 2)
Path graph 0 – 1 – 2 (n = 3, all = 111).

| dist | states popped | new states |
|------|---------------|-----------|
| 0 | (0,001), (1,010), (2,100) | (1,011), (0,011), (2,110), (1,110) |
| 1 | (1,011), (0,011), (2,110), (1,110) | (2,111) from (1,011) → mask full |

The answer is **2** (walk 0 → 1 → 2).

## Edge Case Check
- n = 1 → 0 (the start state already has every bit). ✅
- Star graph → must return through the centre. ✅
- Complete graph → n − 1. ✅

## ⚠️ Pitfalls
- **Visited set over nodes only:** blocks the revisits that the optimal walk needs.
- **Single-source BFS:** you'd have to repeat it for every start; seeding all starts at distance 0 does it in one run.
- **C++ `vector<vector<bool>>` sized `n × (1 << n)`:** fine for n ≤ 12; don't swap the dimensions by mistake.
- **Forgetting the n = 1 case** if you only check `mask == all` when pushing a neighbour.

## 🎯 What the Interviewer Wants
- Recognising that the state must include the visited set.
- Bounding the state space (n · 2ⁿ) to justify it, and explaining why BFS still gives shortest distances.

## Follow-ups
- **TSP-style DP with weighted edges:** LC 0943 Find the Shortest Superstring (not added yet)
- **Visit every cell exactly once (backtracking):** [LC 0980 Unique Paths III](../../10-backtracking/21-0980-unique-paths-iii/)
- **BFS over whole-board states:** [LC 0773 Sliding Puzzle](../34-0773-sliding-puzzle/)
