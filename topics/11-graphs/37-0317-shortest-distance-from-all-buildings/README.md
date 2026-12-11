---
number: 317
title: Shortest Distance from All Buildings
difficulty: Hard
topic: Graphs
pattern: BFS from every building, accumulate distance + reach count per cell
link: https://leetcode.com/problems/shortest-distance-from-all-buildings/
lists: [Interview Extras]
followup_of: ["0542 01 Matrix"]
related: ["0542 01 Matrix", "0286 Walls and Gates", "0296 Best Meeting Point"]
---

# 0317. Shortest Distance from All Buildings

## ⚡ 30-Second Summary
**Pattern:** Repeated BFS from each source with shared accumulators
**Key insight:** You need, for each empty cell, the **sum** of its distances to all buildings, so a single multi-source BFS (which only gives the nearest) is not enough. Run one BFS per building over empty cells, adding the distance into `total[r][c]` and incrementing `reach[r][c]`. The answer is the minimum `total` among empty cells reached by **every** building, or −1.
**Go-to:** BFS per building, O(B · mn) time, O(mn) space

## Problem
(LeetCode Premium.) In a grid, 0 = empty land, 1 = building, 2 = obstacle. Build a house on an empty cell that minimises the total 4-directional travel distance to all buildings, moving only through empty land. Return that minimum, or −1 if no empty cell reaches every building. [LeetCode](https://leetcode.com/problems/shortest-distance-from-all-buildings/)

**Examples:**
```
Input:  grid = [[1,0,2,0,1],[0,0,0,0,0],[0,0,1,0,0]]
Output: 7
Why:    Cell (1,2) is 3 + 3 + 1 steps from the three buildings.

Input:  grid = [[1,0]]
Output: 1
Why:    The only empty cell is next to the building.

Input:  grid = [[1]]
Output: -1
Why:    No empty land.
```

**Constraints:**
- 1 ≤ m, n ≤ 50; at least one building.

## Hints
<details><summary>Hint 1</summary>
Does multi-source BFS from all buildings help? What does it compute?
</details>
<details><summary>Hint 2</summary>
Only the distance to the nearest building. You need the sum over all of them. How many BFS runs is that?
</details>
<details><summary>Hint 3</summary>
One per building, through empty cells only. Accumulate total distance and a reach counter per cell; answer = min total where reach == number of buildings.
</details>

## Clarifying Questions
- Can paths pass through buildings or obstacles? (No, only empty land.)
- Is the house built on empty land only? (Yes.)
- What if some building is unreachable from every cell? (Return −1.)

## Example Walkthrough
Example 1: BFS from (0,0) gives (1,2) distance 3; from (0,4) also 3; from (2,2) it's 1. Total 7, reached by all 3 buildings. No other cell does better.

## Approaches

### 1. BFS from Each Empty Cell: O(E · mn) time, O(mn) space
For each empty cell, BFS and sum distances to buildings; skip if one is missed. E (empty cells) is usually larger than B.

### 2. BFS from Each Building ⭐ Go-to: O(B · mn) time, O(mn) space
Shared `total` and `reach` grids.
**Why it's the go-to:** usually fewer buildings than empty cells. (Optimisation: on the k-th BFS, only walk cells whose reach == k − 1, which also replaces the visited array.)

## Dry Run (Approach 2)
grid = [[1,0,1]] (buildings at both ends, empty middle).

| BFS from | reaches (0,1) at | total[0][1] | reach[0][1] |
|----------|------------------|-------------|-------------|
| (0,0) | 1 | 1 | 1 |
| (0,2) | 1 | 2 | 2 |

reach = 2 = number of buildings → answer **2**.

## Edge Case Check
- No empty cell → −1. ✅
- An empty cell walled off from one building → excluded by the reach count. ✅
- A building enclosed by obstacles → no cell reaches it → −1. ✅

## ⚠️ Pitfalls
- **Using multi-source BFS:** gives the nearest building's distance, not the sum.
- **Forgetting the reach check:** a cell with a small total may miss a building.
- **Walking through buildings:** BFS expands only into empty cells (buildings are endpoints).

## 🎯 What the Interviewer Wants
- Seeing why one BFS per building is needed, and choosing buildings (not empty cells) as sources.
- The reach-count validity check and the pruning trick.

## Follow-ups
- **Nearest-only distances (multi-source):** [LC 0542 01 Matrix](../14-0542-01-matrix/)
- **Fill distances from gates:** [LC 0286 Walls and Gates](../13-0286-walls-and-gates/)
- **No obstacles, Manhattan distance → medians:** [LC 0296 Best Meeting Point](../38-0296-best-meeting-point/)
