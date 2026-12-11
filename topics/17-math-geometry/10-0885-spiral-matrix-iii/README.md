---
number: 885
title: Spiral Matrix III
difficulty: Medium
topic: Math & Geometry
pattern: Walk an unbounded spiral (run lengths 1,1,2,2,3,3,...) and keep in-grid cells
link: https://leetcode.com/problems/spiral-matrix-iii/
lists: [Interview Extras]
followup_of: ["0054 Spiral Matrix"]
related: ["0054 Spiral Matrix", "0059 Spiral Matrix II"]
---

# 0885. Spiral Matrix III

## ⚡ 30-Second Summary
**Pattern:** Simulation of an outward spiral
**Key insight:** The spiral from a start cell moves east, south, west, north with run lengths **1, 1, 2, 2, 3, 3, ...**: the length grows by one after every two turns. Walk it ignoring the grid edges, record a cell only when it lies inside the grid, and stop once all rows × cols cells are recorded. Unlike 0054, there are no shrinking bounds: the walk is allowed to leave the grid.
**Go-to:** Walk the spiral, O(max(rows, cols)²) time, O(1) extra space

## Problem
In a rows × cols grid, start at (rStart, cStart) facing east and walk a clockwise spiral outward, possibly leaving the grid and coming back. Return the coordinates of the grid cells in the order they are first visited, until every cell is visited. [LeetCode](https://leetcode.com/problems/spiral-matrix-iii/)

**Examples:**
```
Input:  rows = 1, cols = 4, rStart = 0, cStart = 0
Output: [[0,0],[0,1],[0,2],[0,3]]
Why:    Walking east covers the whole single row before the spiral ever needs to turn back in.

Input:  rows = 5, cols = 6, rStart = 1, cStart = 4
Output: [[1,4],[1,5],[2,5],[2,4],[2,3],[1,3],[0,3],[0,4],[0,5],[3,5],[3,4],[3,3],[3,2],[2,2],[1,2],[0,2],
         [4,5],[4,4],[4,3],[4,2],[4,1],[3,1],[2,1],[1,1],[0,1],[4,0],[3,0],[2,0],[1,0],[0,0]]
Why:    Rings around (1,4) are traced outward; steps that fall off the right or top edge are skipped, not recorded.
```

**Constraints:**
- 1 ≤ rows, cols ≤ 100; the start cell is inside the grid.

## Hints
<details><summary>Hint 1</summary>
Ignore the grid for a moment. What are the lengths of the straight runs in an outward spiral?
</details>
<details><summary>Hint 2</summary>
1, 1, 2, 2, 3, 3, ...: two runs per length, turning right after each run. What do you do with steps that leave the grid?
</details>
<details><summary>Hint 3</summary>
Keep walking but only record in-bounds cells. Loop: for each of the two runs of the current length, take that many steps in the current direction, then turn; then length++. Stop at rows·cols recorded cells.
</details>

## Clarifying Questions
- Does the spiral start facing east and turn clockwise? (Yes.)
- Are out-of-grid positions just skipped? (Yes, the walk continues through them.)
- Stop condition? (When all rows · cols cells have been recorded.)

## Example Walkthrough
Example 2 from (1,4): east 1 → (1,5); south 1 → (2,5); west 2 → (2,4),(2,3); north 2 → (1,3),(0,3); east 3 → (0,4),(0,5),(0,6 skipped); south 3 → (1,6),(2,6) skipped, (3,6) skipped... then west 4 along row 3 from (3,5), and so on.

## Approaches

### 1. Sort Cells by Spiral Position: O(RC log RC) time, O(RC) space
For each cell compute its ring d = max(|dr|, |dc|) from the start and its offset along that ring in walk order, then sort by (d, offset). Correct and a good cross-check, but the offset formula is easy to get wrong.

### 2. Walk the Spiral ⭐ Go-to: O(max(rows, cols)²) time, O(1) extra space
Simulate the run lengths 1,1,2,2,...; record in-bounds cells.
**Why it's the go-to:** a few lines, no case analysis; the walk covers at most a (2·max)² square.

## Dry Run (Approach 2)
rows = 2, cols = 2, start (0,0).

| run | dir | length | positions | recorded | count |
|-----|-----|--------|-----------|----------|-------|
| start | – | – | (0,0) | (0,0) | 1 |
| 1 | E | 1 | (0,1) | (0,1) | 2 |
| 2 | S | 1 | (1,1) | (1,1) | 3 |
| 3 | W | 2 | (1,0), (1,−1) | (1,0) | 4 |
| 4 | N | 2 | (0,−1), (−1,−1) | – | 4 |

Count reached rows · cols = 4 after length 2, so the loop stops: **[[0,0],[0,1],[1,1],[1,0]]**.

## Edge Case Check
- 1 × 1 grid → just the start cell. ✅
- Start in a corner → most of each ring is outside, still terminates. ✅
- Single row or column → the walk zig-zags outside and comes back. ✅

## ⚠️ Pitfalls
- **Using shrinking bounds like 0054:** the spiral must go outside the grid to reach far cells.
- **Increasing the run length after every run:** it increases after every **two** runs.
- **Adding a visited set:** not needed; the spiral passes each lattice point once, so in-grid cells are never recorded twice. Just stop when the count reaches rows · cols.

## 🎯 What the Interviewer Wants
- Spotting the 1,1,2,2,... run-length pattern.
- A clean simulation with a direction array and a stop condition.

## Follow-ups
- **Read a matrix in spiral order from the corner:** [LC 0054 Spiral Matrix](../08-0054-spiral-matrix/)
- **Fill a matrix in spiral order:** [LC 0059 Spiral Matrix II](../09-0059-spiral-matrix-ii/)
