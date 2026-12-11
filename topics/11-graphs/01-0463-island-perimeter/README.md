---
number: 463
title: Island Perimeter
difficulty: Easy
topic: Graphs
pattern: Count edges per land cell (4 minus land neighbours)
link: https://leetcode.com/problems/island-perimeter/
lists: [Interview Extras]
followup_of: []
related: ["0200 Number of Islands", "0695 Max Area of Island", "0827 Making A Large Island"]
---

# 0463. Island Perimeter

## ⚡ 30-Second Summary
**Pattern:** Local counting, no traversal needed
**Key insight:** Each land cell contributes 4 edges, minus one for every land neighbour (a shared edge isn't on the perimeter). Equivalently, perimeter = 4·land − 2·(shared edges), counting each shared edge once by looking only right and down.
**Go-to:** Count, O(mn) time, O(1) space

## Problem
A grid has exactly one island (1s, 4-directionally connected) with no lakes inside. Return the island's perimeter. [LeetCode](https://leetcode.com/problems/island-perimeter/)

**Examples:**
```
Input:  grid = [[0,1,0,0],[1,1,1,0],[0,1,0,0],[1,1,0,0]]
Output: 16
Why:    7 land cells give 28 edges; 6 shared edges remove 12.

Input:  grid = [[1]]
Output: 4
Why:    A single cell has four sides.

Input:  grid = [[1,0]]
Output: 4
Why:    Same single cell.
```

**Constraints:**
- 1 ≤ rows, cols ≤ 100; exactly one island; no lakes.

## Hints
<details><summary>Hint 1</summary>
How many edges does a single land cell have? When does one of them not count?
</details>
<details><summary>Hint 2</summary>
When the neighbour on that side is also land. Can you count without any DFS?
</details>
<details><summary>Hint 3</summary>
For each land cell: add 4, subtract 2 if the cell above is land and 2 if the cell to the left is land (each shared edge removes one side from both cells).
</details>

## Clarifying Questions
- Exactly one island? (Yes; the counting works for several islands anyway.)
- Lakes (water enclosed by land)? (None. With lakes, their borders would count too, and the counting still handles it.)
- Grid edges count as perimeter? (Yes.)

## Example Walkthrough
Example 1: land = 7 → 28. Shared edges: (0,1)-(1,1), (1,0)-(1,1), (1,1)-(1,2), (1,1)-(2,1), (2,1)-(3,1), (3,0)-(3,1) = 6 → 28 − 12 = 16.

## Approaches

### 1. DFS Counting Boundary Crossings: O(mn) time, O(mn) space
Flood the island; every step into water or off the grid adds 1.

### 2. Count Per Cell ⭐ Go-to: O(mn) time, O(1) space
4 per land cell, −2 per shared edge (check up and left).
**Why it's the go-to:** two loops, no recursion, no visited set.

## Dry Run (Approach 2)
grid = [[1,1],[1,0]].

| cell | +4 | up land? | left land? | running |
|------|----|----------|------------|---------|
| (0,0) | 4 | – | – | 4 |
| (0,1) | 4 | – | yes (−2) | 6 |
| (1,0) | 4 | yes (−2) | – | **8** |

## Edge Case Check
- One cell → 4. ✅
- A full row of k cells → 2k + 2. ✅
- Island touching the grid border → border sides still count. ✅

## ⚠️ Pitfalls
- **Subtracting 1 per land neighbour but checking all 4 directions *and* subtracting 2:** double-subtracts. Either "4 − neighbours" (all 4 directions) or "−2 per shared edge" (only up/left).
- **Index out of range** when checking neighbours of border cells.
- **DFS without a visited mark:** infinite loop.

## 🎯 What the Interviewer Wants
- The local counting observation instead of a traversal.
- Clean boundary checks.

## Follow-ups
- **Count islands:** [LC 0200 Number of Islands](../02-0200-number-of-islands/)
- **Island area:** [LC 0695 Max Area of Island](../03-0695-max-area-of-island/)
- **Join islands by flipping a cell:** [LC 0827 Making A Large Island](../36-0827-making-a-large-island/)
