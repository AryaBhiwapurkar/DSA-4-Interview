---
number: 1020
title: Number of Enclaves
difficulty: Medium
topic: Graphs
pattern: Flood fill from the border, count what's left
link: https://leetcode.com/problems/number-of-enclaves/
lists: [Interview Extras]
followup_of: ["0130 Surrounded Regions"]
related: ["0130 Surrounded Regions", "0417 Pacific Atlantic Water Flow", "1254 Number of Closed Islands"]
---

# 1020. Number of Enclaves

## ⚡ 30-Second Summary
**Pattern:** Reverse thinking: start from the exits
**Key insight:** A land cell can walk off the grid iff it is connected to a border land cell. Flood-fill from every border land cell and erase (or mark) everything reached. The land that remains can't escape; count it.
**Go-to:** Border flood fill, O(mn) time, O(mn) space

## Problem
In a binary grid (1 = land), a move goes to an adjacent land cell or off the grid edge. Return the number of land cells from which you can't walk off the grid. [LeetCode](https://leetcode.com/problems/number-of-enclaves/)

**Examples:**
```
Input:  grid = [[0,0,0,0],[1,0,1,0],[0,1,1,0],[0,0,0,0]]
Output: 3
Why:    The left 1 sits on the border; the other three cells are enclosed by water.

Input:  grid = [[0,1,1,0],[0,0,1,0],[0,0,1,0],[0,0,0,0]]
Output: 0
Why:    That island touches the top edge, so every cell can escape.
```

**Constraints:**
- 1 ≤ m, n ≤ 500 (250k cells): use an iterative flood fill.

## Hints
<details><summary>Hint 1</summary>
Checking "can this cell escape" from each cell separately is wasteful. Which cells can escape trivially?
</details>
<details><summary>Hint 2</summary>
Land cells on the border. Which other cells can escape?
</details>
<details><summary>Hint 3</summary>
Everything connected to them. Flood from all border land cells, marking reached cells; count the unmarked land.
</details>

## Clarifying Questions
- 4-directional moves? (Yes.)
- Count cells or islands? (Cells. LC 1254 counts islands.)
- May I modify the grid? (Here: work on a copy.)

## Example Walkthrough
Example 1: the border land is (1,0) → flood erases just it. Remaining land: (1,2), (2,1), (2,2) → 3.

## Approaches

### 1. Flood Each Island, Check if It Touches the Border: O(mn) time, O(mn) space
For each unvisited land cell, flood its island; add its size if no cell is on the border.

### 2. Flood from the Border ⭐ Go-to: O(mn) time, O(mn) space
Sink border-connected land, then count the rest.
**Why it's the go-to:** one simple flood from known sources; no per-island bookkeeping. (Same idea as LC 130.)

## Dry Run (Approach 2)
grid = [[0,1,1,0],[0,0,1,0],[0,0,1,0],[0,0,0,0]]

| step | action | land left |
|------|--------|-----------|
| border scan | (0,1), (0,2) are border land → flood | – |
| flood | erases (0,1), (0,2), (1,2), (2,2) | 0 |
| count | – | **0** |

## Edge Case Check
- All land on the border → 0. ✅
- Grid of one row or column → everything is border → 0. ✅
- No land → 0. ✅

## ⚠️ Pitfalls
- **Recursive DFS on 250k cells:** Python's recursion limit (and C++'s stack) can break. Use an explicit stack.
- **Only flooding from border cells of the first/last row:** include the first/last column too.
- **Counting islands instead of cells.**

## 🎯 What the Interviewer Wants
- Reversing the question (flood from the exits).
- An iterative flood fill that survives large grids.

## Follow-ups
- **Flip enclosed regions in place:** [LC 0130 Surrounded Regions](../05-0130-surrounded-regions/)
- **Flood from two borders:** [LC 0417 Pacific Atlantic Water Flow](../08-0417-pacific-atlantic-water-flow/)
- **Count enclosed islands instead of cells:** [LC 1254 Number of Closed Islands](../07-1254-number-of-closed-islands/)
