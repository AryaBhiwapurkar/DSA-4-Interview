---
number: 980
title: Unique Paths III
difficulty: Hard
topic: Backtracking
pattern: Grid DFS with visit/unvisit, counting cells left to cover
link: https://leetcode.com/problems/unique-paths-iii/
lists: [Interview Extras]
followup_of: []
related: ["0079 Word Search", "0062 Unique Paths", "0847 Shortest Path Visiting All Nodes"]
---

# 0980. Unique Paths III

## ⚡ 30-Second Summary
**Pattern:** Backtracking on a grid (Hamiltonian paths)
**Key insight:** Count the non-obstacle cells first. DFS from the start, marking cells visited on the way in and unmarking them on the way out. Reaching the end counts as a path only if it is the **last** cell left. The grid has at most 20 cells, so plain backtracking is fast enough.
**Go-to:** Backtracking DFS, O(3^cells) worst case, O(cells) space

## Problem
In a grid, 1 is the start, 2 the end, 0 an empty cell and −1 an obstacle. Count the 4-directional walks from start to end that visit every non-obstacle cell exactly once. [LeetCode](https://leetcode.com/problems/unique-paths-iii/)

**Examples:**
```
Input:  grid = [[1,0,0,0],[0,0,0,0],[0,0,2,-1]]
Output: 2
Why:    Two snake-like routes cover all 11 open cells and finish on the 2.

Input:  grid = [[1,0,0,0],[0,0,0,0],[0,0,0,2]]
Output: 4
Why:    Without the obstacle, four covering routes exist.

Input:  grid = [[0,1],[2,0]]
Output: 0
Why:    You can't visit both 0s and end on the 2.
```

**Constraints:**
- 1 ≤ m·n ≤ 20; exactly one start and one end.

## Hints
<details><summary>Hint 1</summary>
The grid has at most 20 cells. Is trying every path feasible?
</details>
<details><summary>Hint 2</summary>
Yes, with backtracking: mark a cell when entering, unmark it when leaving. How do you know a path covered everything when it reaches the end?
</details>
<details><summary>Hint 3</summary>
Count the open cells (start, end and zeros) beforehand. Pass "cells left" down the DFS; at the end cell, count 1 only if it was the last one.
</details>

## Clarifying Questions
- Is the start counted as visited? (Yes, and the end must be visited last.)
- Moves? (4-directional.)
- Can the path pass through the end early? (No: the end terminates the path.)

## Example Walkthrough
Example 3: open cells 4. Start (0,1) → (0,0) → (1,0) is the end with 1 cell unvisited → 0. Start → (1,1) → (1,0) end, again with 1 left → 0. Total 0.

## Approaches

### 1. Backtracking DFS ⭐ Go-to: O(3^cells) worst case, O(cells) space
Visit, recurse into 4 neighbours, unvisit; count at the end cell when nothing is left.
**Why it's the go-to:** tiny grid, short code, and the expected answer.

### 2. Bitmask Memo DP: O(cells² · 2^cells) time, O(cells · 2^cells) space
f(cell, visitedMask) = number of ways to finish. Memoise on (cell, mask). Better worst-case bound, but heavy memory; worth mentioning, rarely needed.

## Dry Run (Approach 1)
grid = [[1,2]] (2 open cells).

| call | cell | left on entry | action |
|------|------|---------------|--------|
| dfs(start, 2) | (0,0) | 2 | mark, go right |
| dfs(end, 1) | (0,1) | 1 | end and last cell → **1** |

## Edge Case Check
- Start next to the end with other cells unvisited → 0. ✅
- Obstacles splitting the grid → 0 (some cells unreachable). ✅
- Only start and end → 1 if adjacent. ✅

## ⚠️ Pitfalls
- **Forgetting to unmark** on the way back: other paths see a blocked cell.
- **Counting the end too early:** reaching the end with cells left must return 0, and you must not walk through it.
- **Off-by-one in the open-cell count:** include the start and the end.

## 🎯 What the Interviewer Wants
- Clean grid backtracking (mark / recurse / unmark).
- A correct termination condition at the end cell.

## Follow-ups
- **Word on a grid (same visit/unvisit):** [LC 0079 Word Search](../13-0079-word-search/)
- **Count monotone paths (DP):** [LC 0062 Unique Paths](../../14-2d-dp/01-0062-unique-paths/)
- **Visit all nodes, shortest (BFS over masks):** [LC 0847 Shortest Path Visiting All Nodes](../../11-graphs/35-0847-shortest-path-visiting-all-nodes/)
