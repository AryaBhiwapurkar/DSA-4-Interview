---
number: 1514
title: Path with Maximum Probability
difficulty: Medium
topic: Advanced Graphs
pattern: Dijkstra with a max-heap and multiplication
link: https://leetcode.com/problems/path-with-maximum-probability/
lists: [Interview Extras]
followup_of: ["0743 Network Delay Time"]
related: ["0743 Network Delay Time", "1631 Path With Minimum Effort", "0787 Cheapest Flights Within K Stops"]
---

# 1514. Path with Maximum Probability

## ⚡ 30-Second Summary
**Pattern:** Dijkstra, flipped to maximise a product
**Key insight:** Edge probabilities are in [0, 1], so multiplying by another edge can only keep or lower a path's probability. That is the monotonicity Dijkstra needs. Use a **max**-heap on probability, relax with `p · w`, and the first time `end` is popped its probability is optimal. (Equivalently, run normal Dijkstra on weights −log p.)
**Go-to:** Dijkstra with a max-heap, O(E log V) time, O(V + E) space

## Problem
In an undirected graph where each edge has a success probability, return the maximum probability of reaching `end` from `start` (the product along the path), or 0 if unreachable. [LeetCode](https://leetcode.com/problems/path-with-maximum-probability/)

**Examples:**
```
Input:  n = 3, edges = [[0,1],[1,2],[0,2]], succProb = [0.5,0.5,0.2], start = 0, end = 2
Output: 0.25000
Why:    0 → 1 → 2 gives 0.5 · 0.5 = 0.25, better than the direct 0.2.

Input:  n = 3, edges = [[0,1],[1,2],[0,2]], succProb = [0.5,0.5,0.3], start = 0, end = 2
Output: 0.30000
Why:    Now the direct edge (0.3) wins.

Input:  n = 3, edges = [[0,1]], succProb = [0.5], start = 0, end = 2
Output: 0.00000
Why:    Node 2 is unreachable.
```

**Constraints:**
- 2 ≤ n ≤ 10⁴; up to 2·10⁴ edges; probabilities in [0, 1].

## Hints
<details><summary>Hint 1</summary>
Which shortest-path algorithm fits non-negative weights? What's the analogue here?
</details>
<details><summary>Hint 2</summary>
Multiplying by a number ≤ 1 never increases the value, just as adding a non-negative weight never decreases a sum. So the greedy "settle the best first" still works.
</details>
<details><summary>Hint 3</summary>
Max-heap of (prob, node), best[start] = 1. Pop; if node == end return; for each edge, np = prob · w; if np > best[v], update and push.
</details>

## Clarifying Questions
- Undirected? (Yes.)
- Output precision? (Within 10⁻⁵.)
- start == end? (Not in the constraints, but the answer would be 1.)

## Example Walkthrough
Example 1: pop (1, 0) → push (0.5, 1), (0.2, 2). Pop (0.5, 1) → 2 via 1 is 0.25 > 0.2 → push. Pop (0.25, 2) = end → 0.25.

## Approaches

### 1. Bellman-Ford Relaxation: O(V · E) time, O(V) space
Relax all edges (both directions) up to V − 1 times, or until nothing changes.

### 2. Dijkstra with a Max-heap ⭐ Go-to: O(E log V) time, O(V + E) space
**Why it's the go-to:** the standard Dijkstra template with two flips (max-heap, multiply).

## Dry Run (Approach 2)
Example 1.

| pop (prob, node) | relax | best after |
|------------------|-------|------------|
| (1, 0) | 1 → 0.5, 2 → 0.2 | [1, 0.5, 0.2] |
| (0.5, 1) | 2 → 0.25 (> 0.2) | [1, 0.5, 0.25] |
| (0.25, 2) | end | **0.25** |

The stale (0.2, 2) entry is never needed.

## Edge Case Check
- Unreachable end → 0. ✅
- Edges with probability 0 → never improve anything. ✅
- Multiple equal-probability routes → same answer. ✅

## ⚠️ Pitfalls
- **Using a min-heap** (copied from distance Dijkstra): it pops the worst path first.
- **Adding instead of multiplying** probabilities.
- **Python `heapq` is a min-heap:** push `-prob`.
- **Treating the graph as directed:** add both directions.

## 🎯 What the Interviewer Wants
- Justifying Dijkstra on products (monotone non-increasing).
- Clean adaptation: max-heap, multiplication, early exit.

## Follow-ups
- **Classic Dijkstra:** [LC 0743 Network Delay Time](../02-0743-network-delay-time/)
- **Minimax variant:** [LC 1631 Path With Minimum Effort](../04-1631-path-with-minimum-effort/)
- **Path length limit (Bellman-Ford rounds):** [LC 0787 Cheapest Flights Within K Stops](../06-0787-cheapest-flights-within-k-stops/)
