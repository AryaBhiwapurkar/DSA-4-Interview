---
number: 1289
title: Minimum Falling Path Sum II
difficulty: Hard
topic: 2-D Dynamic Programming
pattern: Row DP keeping the best and second-best of the previous row
link: https://leetcode.com/problems/minimum-falling-path-sum-ii/
lists: [Interview Extras]
followup_of: ["0931 Minimum Falling Path Sum"]
related: ["0931 Minimum Falling Path Sum", "0120 Triangle", "0064 Minimum Path Sum"]
---

# 1289. Minimum Falling Path Sum II

## ⚡ 30-Second Summary
**Pattern:** Row-by-row DP with a top-2 summary
**Key insight:** Each row picks one cell, and consecutive rows must use different columns. `dp[r][c] = grid[r][c] + min over c' ≠ c of dp[r-1][c']`. Scanning all c' makes it O(n³). But "the minimum over every column except c" is just the smallest previous value, unless c is where that smallest value sits, in which case it's the second smallest. Keep (min1, its column, min2) per row.
**Go-to:** Top-2 row DP, O(n²) time, O(1) extra space

## Problem
Given an n × n integer grid, choose exactly one element from each row such that no two elements from adjacent rows are in the same column. Return the minimum possible sum. [LeetCode](https://leetcode.com/problems/minimum-falling-path-sum-ii/)

**Examples:**
```
Input:  grid = [[1,2,3],[4,5,6],[7,8,9]]
Output: 13
Why:    1 → 5 → 7 changes column every step and sums to 13.

Input:  grid = [[7]]
Output: 7
Why:    A single cell.
```

**Constraints:**
- 1 ≤ n ≤ 200; −99 ≤ grid[i][j] ≤ 99.

## Hints
<details><summary>Hint 1</summary>
Write the plain DP first. What does each cell need from the previous row?
</details>
<details><summary>Hint 2</summary>
The minimum of the previous row excluding one column. How many different answers can that "excluding" minimum take across all columns?
</details>
<details><summary>Hint 3</summary>
Only two: the row minimum (for every column except its own) and the second minimum (for the minimum's column). Track min1, idx1, min2 per row.
</details>

## Clarifying Questions
- Must the column change between every pair of adjacent rows? (Yes; non-adjacent rows may repeat.)
- Negative values? (Yes, −99 to 99.)
- n = 1? (Then the single cell; there's no adjacent row to conflict with.)

## Example Walkthrough
Row 0: [1,2,3] → min1 = 1 at column 0, min2 = 2. Row 1: column 0 must use min2 → 4 + 2 = 6; columns 1, 2 use min1 → 6, 7. Row 1 sums [6,6,7]: min1 = 6 (col 0), min2 = 6. Row 2: 7 + 6 = 13, 8 + 6 = 14, 9 + 6 = 15 → **13**.

## Approaches

### 1. Plain Row DP: O(n³) time, O(n) space
For each cell, scan all other columns of the previous row.

### 2. Top-2 Row DP ⭐ Go-to: O(n²) time, O(1) extra space
Carry only (min1, idx1, min2) from the previous row.
**Why it's the go-to:** removes the inner scan with one small observation; easy to code.

## Dry Run (Approach 2)
grid = [[2,2,1,2,2],[2,2,1,2,2],[2,2,1,2,2]].

| row | sums per column | min1 (col) | min2 |
|-----|-----------------|------------|------|
| 0 | [2,2,1,2,2] | 1 (2) | 2 |
| 1 | col 2 uses min2: 1 + 2 = 3; others 2 + 1 = 3 → [3,3,3,3,3] | 3 (0) | 3 |
| 2 | col 0: 2 + 3 = 5; col 2: 1 + 3 = 4; others 5 → [5,5,4,5,5] | **4** (2) | 5 |

## Edge Case Check
- n = 1 → grid[0][0] (no "other column" exists, so don't use min2 = ∞). ✅
- Ties for the minimum (min1 == min2) → any column gets that value. ✅
- Negative values → no special case. ✅

## ⚠️ Pitfalls
- **n = 1:** min2 stays infinite; a one-row grid must return the cell itself, not ∞.
- **Updating min1/min2:** when a new value beats min1, the old min1 becomes min2.
- **Ties:** with min1 == min2 at different columns, the excluded-column rule still works; don't skip equal values.

## 🎯 What the Interviewer Wants
- The O(n³) DP first, then spotting that only two values of the previous row matter.
- Clean top-2 bookkeeping.

## Follow-ups
- **Adjacent columns only (c−1, c, c+1):** [LC 0931 Minimum Falling Path Sum](../04-0931-minimum-falling-path-sum/)
- **Triangle shape:** [LC 0120 Triangle](../05-0120-triangle/)
- **The same top-2 trick, k colors:** LC 0265 Paint House II (not added yet)
