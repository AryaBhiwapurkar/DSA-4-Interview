---
number: 1631
title: Path With Minimum Effort
difficulty: Medium
topic: Advanced Graphs
pattern: Minimax path: Dijkstra where path cost = max edge, not sum
link: https://leetcode.com/problems/path-with-minimum-effort/
lists: [Interview Extras]
followup_of: ["0778 Swim in Rising Water"]
related: ["0778 Swim in Rising Water", "0743 Network Delay Time", "1102 Path With Maximum Minimum Value"]
---

# 1631. Path With Minimum Effort

## ⚡ 30-Second Summary
**Pattern:** Dijkstra with a "bottleneck" cost
**Key insight:** A path's effort is its **largest** step `|h[a] − h[b]|`. Dijkstra still works because extending a path can never lower its max. So use `newCost = max(cost, |Δh|)` instead of `cost + w`. The first time the target is popped, its effort is optimal. Alternatives: binary search the effort with a BFS feasibility check, or union cells in order of edge weight until the corners connect.
**Go-to:** Dijkstra (minimax), O(mn log(mn)) time, O(mn) space

## Problem
In a grid of heights, move 4-directionally from the top-left to the bottom-right. A route's effort is the maximum absolute height difference between consecutive cells. Return the minimum effort. [LeetCode](https://leetcode.com/problems/path-with-minimum-effort/)

**Examples:**
```
Input:  heights = [[1,2,2],[3,8,2],[5,3,5]]
Output: 2
Why:    1 → 3 → 5 → 3 → 5 never steps by more than 2.

Input:  heights = [[1,2,3],[3,8,4],[5,3,5]]
Output: 1
Why:    1 → 2 → 3 → 4 → 5 steps by 1 each time.

Input:  heights = [[1,2,1,1,1],[1,2,1,2,1],[1,2,1,2,1],[1,2,1,2,1],[1,1,1,2,1]]
Output: 0
Why:    A snake of 1s connects the corners.
```

**Constraints:**
- 1 ≤ rows, cols ≤ 100; heights ≤ 10⁶.

## Hints
<details><summary>Hint 1</summary>
How does the cost of a path change when you append one more step?
</details>
<details><summary>Hint 2</summary>
cost' = max(cost, step). It never decreases, so Dijkstra's greedy choice is still valid. What replaces "+"?
</details>
<details><summary>Hint 3</summary>
Min-heap of (effort, r, c). Pop; if it's the target, return. For each neighbour, ne = max(effort, |Δh|); if ne < best[neighbour], update and push.
</details>

## Clarifying Questions
- 4-directional moves? (Yes.)
- A 1 × 1 grid? (Effort 0.)
- Is effort the sum or the max? (Max.)

## Example Walkthrough
Example 1: from 1, going down to 3 costs 2 and going right to 2 costs 1. Dijkstra explores the cheap 2s first, but the right column jumps to 8 or 5 (cost ≥ 3). The left route 1-3-5-3-5 settles at 2.

## Approaches

### 1. Binary Search on Effort + BFS: O(mn · log H) time, O(mn) space
For a limit L, BFS using only steps ≤ L; find the smallest L that connects the corners.

### 2. Dijkstra (Minimax) ⭐ Go-to: O(mn log(mn)) time, O(mn) space
Standard Dijkstra with `max` instead of `+`.
**Why it's the go-to:** the same template as LC 743/778; one line changes. (Kruskal-style Union-Find on sorted edges is a third option.)

## Dry Run (Approach 2)
heights = [[1,10],[2,3]].

| pop (effort, cell) | relax | push |
|--------------------|-------|------|
| (0, (0,0)) | right: max(0,9)=9, down: max(0,1)=1 | (9,(0,1)), (1,(1,0)) |
| (1, (1,0)) | right: max(1,1)=1 | (1,(1,1)) |
| (1, (1,1)) | target | **1** |

## Edge Case Check
- 1 × 1 → 0. ✅
- Flat grid → 0. ✅
- Single row → the max adjacent difference. ✅

## ⚠️ Pitfalls
- **Summing differences:** that's a different problem (shortest path).
- **Plain BFS/DFS with a visited set and no costs:** visiting a cell first doesn't mean it was reached with the least effort.
- **Skipping the stale-entry check** (`if effort > best[cell] continue`): correct but slower.

## 🎯 What the Interviewer Wants
- Recognising a minimax path and adapting Dijkstra.
- Binary search + BFS (or Union-Find) as alternatives, with trade-offs.

## Follow-ups
- **Same minimax on cell heights:** [LC 0778 Swim in Rising Water](../09-0778-swim-in-rising-water/)
- **Plain Dijkstra (sum of weights):** [LC 0743 Network Delay Time](../02-0743-network-delay-time/)
- **Maximise the minimum instead:** [LC 1102 Path With Maximum Minimum Value](../05-1102-path-with-maximum-minimum-value/)
