---
number: 1254
title: Number of Closed Islands
difficulty: Medium
topic: Graphs
pattern: Flood from the border, then count the remaining islands
link: https://leetcode.com/problems/number-of-closed-islands/
lists: [Interview Extras]
followup_of: ["1020 Number of Enclaves"]
related: ["1020 Number of Enclaves", "0130 Surrounded Regions", "0200 Number of Islands"]
---

# 1254. Number of Closed Islands

## ⚡ 30-Second Summary
**Pattern:** Reverse thinking from the border, then a normal island count
**Key insight:** An island is closed iff none of its cells touches the grid edge. First flood-fill (and erase) every land region connected to a border cell; whatever land remains is closed. Then count islands the usual way. Note the flipped encoding: **0 is land, 1 is water**.
**Go-to:** Border flood, then count, O(mn) time, O(mn) space

## Problem
In a grid where 0 = land and 1 = water, an island is a 4-connected group of 0s. A closed island is one completely surrounded by water (it touches no grid edge). Return the number of closed islands. [LeetCode](https://leetcode.com/problems/number-of-closed-islands/)

**Examples:**
```
Input:  grid = [[1,1,1,1,1,1,1,0],[1,0,0,0,0,1,1,0],[1,0,1,0,1,1,1,0],[1,0,0,0,0,1,0,1],[1,1,1,1,1,1,1,0]]
Output: 2
Why:    The big ring of 0s and the single 0 at (3,6) are enclosed; the 0s in the last column touch the edge.

Input:  grid = [[0,0,1,0,0],[0,1,0,1,0],[0,1,1,1,0]]
Output: 1
Why:    Only the 0 at (1,2) is enclosed; all other land reaches the border.

Input:  grid = [[1,1,1,1,1,1,1],[1,0,0,0,0,0,1],[1,0,1,1,1,0,1],[1,0,1,0,1,0,1],[1,0,1,1,1,0,1],[1,0,0,0,0,0,1],[1,1,1,1,1,1,1]]
Output: 2
Why:    An outer ring of land and a single land cell inside it, both sealed off by water.
```

**Constraints:**
- 1 ≤ m, n ≤ 100; cells are 0 or 1.

## Hints
<details><summary>Hint 1</summary>
Which islands can never be closed, no matter what?
</details>
<details><summary>Hint 2</summary>
Any island containing a border cell. Can you get rid of all of those first?
</details>
<details><summary>Hint 3</summary>
Flood-fill from every border 0, turning it into 1. Then each remaining flood fill of a 0 is exactly one closed island.
</details>

## Clarifying Questions
- Is 0 land here? (Yes, the opposite of Number of Islands.)
- Diagonal connections? (No, 4-directional.)
- May I modify the grid? (Usually yes; otherwise copy it.)

## Example Walkthrough
Example 2: border 0s at (0,0),(0,1),(1,0),(2,0) form one region; (0,3),(0,4),(1,4),(2,4) form another. Flood both away. The only 0 left is (1,2), so one closed island.

## Approaches

### 1. Flood Each Island, Track Border Contact: O(mn) time, O(mn) space
Flood every island and set a flag if any cell lies on the border. Count islands with the flag unset. You must finish the whole flood even after touching the border, or the rest of the island is counted later.

### 2. Border Flood, Then Count ⭐ Go-to: O(mn) time, O(mn) space
Erase border-connected land, then count islands.
**Why it's the go-to:** two plain flood fills, no flag that can be mishandled; it's the 0130/1020 template.

## Dry Run (Approach 2)
grid = [[1,1,1,1],[1,0,1,0],[1,1,1,1]]

| phase | action | grid after |
|-------|--------|------------|
| border flood | (1,3) is a border 0 → set to 1 | [[1,1,1,1],[1,0,1,1],[1,1,1,1]] |
| count | (1,1) is a 0 → flood, count = 1 | all 1s |

Answer **1**.

## Edge Case Check
- Grid with only one row or column → every cell is a border cell → 0. ✅
- No land → 0. ✅
- Land touching the border only diagonally → still closed (diagonals don't connect). ✅

## ⚠️ Pitfalls
- **Using 1 as land** out of Number of Islands habit.
- **Stopping the flood early** when a border cell is found (Approach 1): the rest of the island is then counted as a separate island.
- **Python recursion limit:** 100 × 100 = 10⁴ cells; use an explicit stack.

## 🎯 What the Interviewer Wants
- Recognising the same border-first idea as 0130 and 1020.
- Clean two-phase code, or a correct single pass that doesn't short-circuit.

## Follow-ups
- **Count enclosed cells instead of islands:** [LC 1020 Number of Enclaves](../06-1020-number-of-enclaves/)
- **Flip enclosed regions:** [LC 0130 Surrounded Regions](../05-0130-surrounded-regions/)
- **Plain island count:** [LC 0200 Number of Islands](../02-0200-number-of-islands/)
