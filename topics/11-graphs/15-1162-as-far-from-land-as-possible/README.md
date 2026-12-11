---
number: 1162
title: As Far from Land as Possible
difficulty: Medium
topic: Graphs
pattern: Multi-source BFS from all land; the last layer is the answer
link: https://leetcode.com/problems/as-far-from-land-as-possible/
lists: [Interview Extras]
followup_of: ["0542 01 Matrix"]
related: ["0542 01 Matrix", "0994 Rotting Oranges", "0286 Walls and Gates"]
---

# 1162. As Far from Land as Possible

## ⚡ 30-Second Summary
**Pattern:** Multi-source BFS, read the depth of the last layer
**Key insight:** Each water cell's distance to its **nearest** land is exactly the BFS layer at which a search seeded with **all** land cells reaches it. So the farthest water cell is the one reached last, and the answer is the number of layers − 1. Grid moves of 1 step give Manhattan distance on an obstacle-free grid.
**Go-to:** Multi-source BFS, O(n²) time, O(n²) space

## Problem
In an n × n grid (0 = water, 1 = land), find a water cell whose Manhattan distance to the nearest land is as large as possible and return that distance. Return −1 if the grid has no land or no water. [LeetCode](https://leetcode.com/problems/as-far-from-land-as-possible/)

**Examples:**
```
Input:  grid = [[1,0,1],[0,0,0],[1,0,1]]
Output: 2
Why:    The centre cell is 2 steps from every corner, and every other water cell is 1 step from land.

Input:  grid = [[1,0,0],[0,0,0],[0,0,0]]
Output: 4
Why:    The opposite corner (2,2) is 2 + 2 steps from the only land cell.
```

**Constraints:**
- 1 ≤ n ≤ 100; cells are 0 or 1.

## Hints
<details><summary>Hint 1</summary>
For one water cell, how would you find its nearest land? Now, doing that for every water cell is slow. Flip the direction.
</details>
<details><summary>Hint 2</summary>
Start a BFS from all land cells at once. When does a water cell get its first visit?
</details>
<details><summary>Hint 3</summary>
At distance = its nearest-land distance. Seed the queue with every 1, expand level by level marking water visited, and return the last level index (−1 if the queue never grows or there's no land).
</details>

## Clarifying Questions
- Distance metric? (Manhattan, which equals BFS steps here since nothing blocks movement.)
- All land or all water? (Return −1 in both cases.)
- Can I modify the grid? (Yes, to mark visited water.)

## Example Walkthrough
Example 2: layer 0 = {(0,0)}; layer 1 = {(0,1),(1,0)}; layer 2 = {(0,2),(1,1),(2,0)}; layer 3 = {(1,2),(2,1)}; layer 4 = {(2,2)}. The last layer is 4.

## Approaches

### 1. BFS from Each Water Cell: O(n⁴) time, O(n²) space
For every water cell, BFS until land is found; keep the maximum. Too slow for n = 100 in the worst case (10⁸ steps).

### 2. Multi-source BFS from All Land ⭐ Go-to: O(n²) time, O(n²) space
One BFS, every cell enqueued once.
**Why it's the go-to:** optimal and the same template as 0994/0542. (A two-pass DP, top-left then bottom-right, also works in O(n²) with O(1) extra space.)

## Dry Run (Approach 2)
grid = [[1,0,1],[0,0,0],[1,0,1]]

| layer | cells reached | queue size |
|-------|---------------|------------|
| 0 | four corners (land) | 4 |
| 1 | (0,1), (1,0), (1,2), (2,1) | 4 |
| 2 | (1,1) | 1 |
| 3 | nothing new | 0 |

The last layer that added cells is 2 → answer **2**.

## Edge Case Check
- All land → no water is ever reached → −1. ✅
- All water → nothing to seed → −1. ✅
- n = 1 → either all land or all water → −1. ✅

## ⚠️ Pitfalls
- **Running one BFS per land cell** and taking minima: correct but O(n⁴).
- **Forgetting the −1 cases:** with all land, the "last layer" would be 0, which is wrong.
- **Marking visited on pop** instead of on push: water cells get enqueued many times.

## 🎯 What the Interviewer Wants
- Reversing the search: seed from all land instead of searching from each water cell.
- The layer-by-layer BFS and the two −1 edge cases.

## Follow-ups
- **Distance for every cell (return the matrix):** [LC 0542 01 Matrix](../14-0542-01-matrix/)
- **Time until everything is reached:** [LC 0994 Rotting Oranges](../12-0994-rotting-oranges/)
- **Fill distances in place from gates:** [LC 0286 Walls and Gates](../13-0286-walls-and-gates/)
