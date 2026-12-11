---
number: 1102
title: Path With Maximum Minimum Value
difficulty: Medium
topic: Advanced Graphs
pattern: Maximin path: Dijkstra with a max-heap, cost = min cell on the path
link: https://leetcode.com/problems/path-with-maximum-minimum-value/
lists: [Interview Extras]
followup_of: ["1631 Path With Minimum Effort"]
related: ["1631 Path With Minimum Effort", "0778 Swim in Rising Water", "1514 Path with Maximum Probability"]
---

# 1102. Path With Maximum Minimum Value

## ⚡ 30-Second Summary
**Pattern:** Bottleneck path ("maximise the minimum")
**Key insight:** A path's score is its smallest cell, and extending a path can only keep or lower that score. That's the monotonicity Dijkstra needs, flipped: use a **max**-heap keyed on the path's score, relax with `min(score, grid[nr][nc])`, and the first time the target is popped its score is optimal. Equivalent views: binary search the score with a BFS check, or add cells from largest to smallest with Union-Find until the corners connect.
**Go-to:** Max-heap Dijkstra, O(mn log(mn)) time, O(mn) space

## Problem
(LeetCode Premium.) In an m × n grid of non-negative integers, move 4-directionally from the top-left to the bottom-right cell. A path's score is the minimum value on it (both ends included). Return the maximum score. [LeetCode](https://leetcode.com/problems/path-with-maximum-minimum-value/)

**Examples:**
```
Input:  grid = [[5,4,5],[1,2,6],[7,4,6]]
Output: 4
Why:    5 → 4 → 5 → 6 → 6 never drops below 4; every other route passes a 1 or 2.

Input:  grid = [[2,2,1,2,2,2],[1,2,2,2,1,2]]
Output: 2
Why:    A zigzag through the 2s avoids every 1.

Input:  grid = [[3,4,6,3,4],[0,2,1,1,7],[8,8,3,2,7],[3,2,4,9,8],[4,1,2,0,0],[4,6,5,4,3]]
Output: 3
Why:    The best route still has to pass some 3 (the start cell is 3 itself).
```

**Constraints:**
- 1 ≤ m, n ≤ 100; 0 ≤ grid[i][j] ≤ 10⁹.

## Hints
<details><summary>Hint 1</summary>
The answer can never exceed grid[0][0] or the target cell. How does the score change as a path grows?
</details>
<details><summary>Hint 2</summary>
It never goes up. Which shortest-path algorithm relies on exactly that kind of monotonicity?
</details>
<details><summary>Hint 3</summary>
Max-heap of (score, r, c) starting with grid[0][0]. Pop the best; if it's the target, return. For each neighbour, ns = min(score, value); push it if it beats the best score recorded there.
</details>

## Clarifying Questions
- 4-directional moves only? (Yes.)
- Do the start and end cells count? (Yes, both are on the path.)
- 1 × 1 grid? (Score is that single value.)

## Example Walkthrough
Example 1: start (5). The heap explores the 4 to the right (score 4), then 5, 6, 6 down the right side, all at score 4. The 1 below the start is never needed. Target popped with score **4**.

## Approaches

### 1. Binary Search on the Score + BFS: O(mn · log V) time, O(mn) space
For a threshold t, BFS using only cells ≥ t. Find the largest t that connects the corners (search over the sorted distinct values, or over 0..min(start, end)).

### 2. Max-heap Dijkstra ⭐ Go-to: O(mn log(mn)) time, O(mn) space
Best-first search on the current bottleneck.
**Why it's the go-to:** the same template as LC 1631 / 0778 with `min` and a max-heap; one pass, no outer search. (Union-Find over cells sorted descending is a third, equally fast option.)

## Dry Run (Approach 2)
grid = [[3,1],[4,2]].

| pop (score, cell) | relax | push |
|-------------------|-------|------|
| (3, (0,0)) | right: min(3,1)=1, down: min(3,4)=3 | (1,(0,1)), (3,(1,0)) |
| (3, (1,0)) | right: min(3,2)=2 | (2,(1,1)) |
| (2, (1,1)) | target | **2** |

## Edge Case Check
- 1 × 1 → grid[0][0]. ✅
- All equal values → that value. ✅
- Low value at the start or end caps the answer. ✅

## ⚠️ Pitfalls
- **Min-heap by habit:** this problem maximises, so pop the largest score first (Python: push the negative).
- **Plain DFS with a visited set:** the first visit to a cell isn't necessarily its best score.
- **Forgetting the start cell's own value** in the initial score.

## 🎯 What the Interviewer Wants
- Spotting the bottleneck structure and adapting Dijkstra (or a sorted Union-Find).
- Comparing it with binary search + BFS and justifying the choice.

## Follow-ups
- **Minimise the maximum step instead:** [LC 1631 Path With Minimum Effort](../04-1631-path-with-minimum-effort/)
- **Minimise the maximum cell (time to swim):** [LC 0778 Swim in Rising Water](../09-0778-swim-in-rising-water/)
- **Maximise a product instead of a minimum:** [LC 1514 Path with Maximum Probability](../03-1514-path-with-maximum-probability/)
