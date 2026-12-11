---
number: 296
title: Best Meeting Point
difficulty: Hard
topic: Graphs
pattern: Manhattan distance splits by axis; the median minimises sum of |x - m|
link: https://leetcode.com/problems/best-meeting-point/
lists: [Interview Extras]
followup_of: ["0317 Shortest Distance from All Buildings"]
related: ["0317 Shortest Distance from All Buildings", "0462 Minimum Moves to Equal Array Elements II"]
---

# 0296. Best Meeting Point

## ⚡ 30-Second Summary
**Pattern:** Separate the axes, then take the median
**Key insight:** With no obstacles, the walking distance is Manhattan distance, and `|r1 − r2| + |c1 − c2|` splits into a **row part** and a **column part** that can be minimised independently. On one axis, the sum of distances to a point is minimised at the **median** of the coordinates. Collect rows in row-major order and columns in column-major order, so both lists come out sorted with no sort. The total is then sum over pairs (a[j] − a[i]), taken from both ends inward.
**Go-to:** Medians per axis, O(mn) time, O(k) space

## Problem
(LeetCode Premium.) A grid has 1s where friends live. Pick a meeting cell (any cell) that minimises the total Manhattan distance from every friend to it, and return that total. [LeetCode](https://leetcode.com/problems/best-meeting-point/)

**Examples:**
```
Input:  grid = [[1,0,0,0,1],[0,0,0,0,0],[0,0,1,0,0]]
Output: 6
Why:    Meet at (0,2): the corner friends walk 2 each and the bottom friend walks 2.

Input:  grid = [[1,1]]
Output: 1
Why:    Meet at either friend; the other walks 1 step.
```

**Constraints:**
- 1 ≤ m, n ≤ 200; at least two friends.

## Hints
<details><summary>Hint 1</summary>
How does Manhattan distance behave if you look at rows and columns separately?
</details>
<details><summary>Hint 2</summary>
On a line, which point minimises the sum of distances to a set of points?
</details>
<details><summary>Hint 3</summary>
The median. Collect friend rows (row-major scan gives them sorted) and friend columns (column-major scan gives them sorted). The cost on an axis is Σ (a[j] − a[i]) pairing the outermost points inward.
</details>

## Clarifying Questions
- Can the meeting point be a friend's home or any cell? (Any cell.)
- Any obstacles? (No; otherwise it becomes LC 317 with a BFS per friend.)
- Distance metric? (Manhattan.)

## Example Walkthrough
Example 1: friends at (0,0), (0,4), (2,2).
- Rows sorted: [0, 0, 2] → median 0 → cost |0−0| + |0−0| + |2−0| = 2.
- Columns sorted: [0, 2, 4] → median 2 → cost 2 + 0 + 2 = 4.
- Total 6.

## Approaches

### 1. Try Every Cell: O(mn · k) time, O(k) space
For each cell, sum the Manhattan distances to all k friends; keep the minimum.

### 2. Medians per Axis ⭐ Go-to: O(mn) time, O(k) space
**Why it's the go-to:** linear, and the "split the axes + median" argument is the whole point of the question.

## Dry Run (Approach 2)
Columns [0, 2, 4] with the two-pointer sum:

| i | j | a[j] − a[i] | running sum |
|---|---|-------------|-------------|
| 0 | 2 | 4 − 0 = 4 | 4 |
| 1 | 1 | stop (i == j) | 4 |

Rows [0, 0, 2]: 2 − 0 = 2. Total **6**.

## Edge Case Check
- Two friends on one row → only the column part counts. ✅
- Even number of friends → any point between the two middle values works; the pair sum doesn't need the median itself. ✅
- All friends in one cell? (Not possible, cells hold one 1, but cost would be 0.) ✅

## ⚠️ Pitfalls
- **Using the mean instead of the median:** the mean minimises squared distance, not absolute.
- **Sorting the columns from a row-major scan:** fine but O(k log k); scanning column-major gives them sorted for free.
- **Assuming the meeting point must be a friend's home:** it can be any cell (here the median is always attainable anyway).

## 🎯 What the Interviewer Wants
- Spotting that Manhattan distance separates by axis.
- Proving the median is optimal (moving away from it adds more to one side than it saves on the other).

## Follow-ups
- **With obstacles, BFS per building:** [LC 0317 Shortest Distance from All Buildings](../37-0317-shortest-distance-from-all-buildings/)
- **Same median argument on a 1-D array:** LC 0462 Minimum Moves to Equal Array Elements II (not added yet)
