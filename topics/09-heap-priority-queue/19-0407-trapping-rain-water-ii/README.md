---
number: 407
title: Trapping Rain Water II
difficulty: Hard
topic: Heap / Priority Queue
pattern: Min-heap flood fill from the boundary inward (Dijkstra-like)
link: https://leetcode.com/problems/trapping-rain-water-ii/
lists: [Interview Extras]
followup_of: ["0042 Trapping Rain Water"]
related: ["0042 Trapping Rain Water", "0778 Swim in Rising Water", "0417 Pacific Atlantic Water Flow"]
---

# 0407. Trapping Rain Water II

## ⚡ 30-Second Summary
**Pattern:** Process cells lowest-wall-first from the outside in
**Key insight:** Water leaves through the lowest point of whatever wall surrounds it. Put all border cells into a min-heap. Pop the lowest boundary cell; any unvisited neighbour lower than it fills up to its level, since that is the lowest exit. Push the neighbour with level `max(its height, popped level)`. This is the 2-D version of the two-pointer "process the lower side" rule in LC 42.
**Go-to:** Min-heap from the border, O(mn log(mn)) time, O(mn) space

## Problem
Given an m × n grid of heights, return how much rainwater it can trap. Water at a cell rises until it would spill over the lowest wall on some path to the outside. [LeetCode](https://leetcode.com/problems/trapping-rain-water-ii/)

**Examples:**
```
Input:  heightMap = [[1,4,3,1,3,2],[3,2,1,3,2,4],[2,3,3,2,3,1]]
Output: 4
Why:    Two pools: one 1-unit cell next to the 4, and a 2-deep cell plus a 1-deep cell held in by 3s.

Input:  heightMap = [[3,3,3,3,3],[3,2,2,2,3],[3,2,1,2,3],[3,2,2,2,3],[3,3,3,3,3]]
Output: 10
Why:    The ring of 3s holds everything at level 3: eight cells gain 1 and the centre gains 2.
```

**Constraints:**
- 1 ≤ m, n ≤ 200; heights in [0, 2·10⁴].

## Hints
<details><summary>Hint 1</summary>
In 1-D, why could you settle the side with the lower wall first? What is the 2-D equivalent of "the outside walls"?
</details>
<details><summary>Hint 2</summary>
The border cells. The lowest border cell determines the water level of whatever unvisited cell is next to it. Which structure gives you the lowest border cell?
</details>
<details><summary>Hint 3</summary>
Min-heap of (level, r, c) with all border cells. Pop; for each unvisited neighbour, add max(0, level − height), mark it visited, push (max(level, height), neighbour).
</details>

## Clarifying Questions
- Water flows off the grid edges? (Yes, border cells hold nothing.)
- Grids with fewer than 3 rows or columns? (No interior, so the answer is 0.)
- Four-directional flow only? (Yes.)

## Example Walkthrough
Example 2: all border cells are 3. Popping a 3 reaches a 2 next to it → +1, push it at level 3. All inner cells end up at level 3: 8·1 + 1·2 = 10.

## Approaches

### 1. Iterative Relaxation: O((mn)²) worst case time, O(mn) space
level = height on the border, ∞ inside. Repeat until stable: level[c] = max(height[c], min(level of its 4 neighbours)). Answer Σ(level − height). Correct but slow (like Bellman-Ford).

### 2. Min-heap from the Border ⭐ Go-to: O(mn log(mn)) time, O(mn) space
Each cell is pushed and popped once, in increasing order of level (like Dijkstra on the "max along the path" metric).
**Why it's the go-to:** the standard answer. It follows directly from LC 42's lower-side rule.

## Dry Run (Approach 2)
Grid (4×4): `[[5,5,5,5],[5,1,1,5],[5,1,5,5],[5,2,5,8]]`, which drains through the 2.

| pop (level, cell) | neighbour | height | water | push |
|-------------------|-----------|--------|-------|------|
| (2, r3c1) | r2c1 | 1 | +1 | (2, r2c1) |
| (2, r2c1) | r1c1 / r2c2 | 1 / 5 | +1 / 0 | (2, r1c1), (5, r2c2) |
| (2, r1c1) | r1c2 | 1 | +1 | (2, r1c2) |
| (2, r1c2) | all visited | – | – | – → total **3** |

## Edge Case Check
- m or n ≤ 2 → no interior → 0. ✅
- A basin with a leak (the dry-run grid) → the level is the leak height, not the surrounding 5s. ✅
- Flat grid → 0. ✅

## ⚠️ Pitfalls
- **Using a 1-D style "min of row max and column max":** wrong in 2-D; water can escape diagonally around obstacles.
- **Pushing the neighbour with its own height** instead of `max(level, height)`: a filled cell acts as a wall at the water level, not at its floor.
- **Marking visited on pop instead of on push:** cells get added (and counted) more than once.

## 🎯 What the Interviewer Wants
- Recognising the 2-D generalisation of LC 42's two-pointer rule.
- Heap flood fill with correct level propagation.

## Follow-ups
- **1-D version:** [LC 0042 Trapping Rain Water](../../02-two-pointers/17-0042-trapping-rain-water/)
- **Min-max path with a heap:** [LC 0778 Swim in Rising Water](../../12-advanced-graphs/07-0778-swim-in-rising-water/)
- **Flow from the borders inward:** [LC 0417 Pacific Atlantic Water Flow](../../11-graphs/06-0417-pacific-atlantic-water-flow/)
