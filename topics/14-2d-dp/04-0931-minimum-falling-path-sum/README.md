---
number: 931
title: Minimum Falling Path Sum
difficulty: Medium
topic: 2-D DP
pattern: Grid DP row by row from three parents
link: https://leetcode.com/problems/minimum-falling-path-sum/
lists: [Interview Extras]
followup_of: ["0120 Triangle"]
related: ["0120 Triangle", "0064 Minimum Path Sum", "1289 Minimum Falling Path Sum II"]
---

# 0931. Minimum Falling Path Sum

## ⚡ 30-Second Summary
**Pattern:** Row-by-row grid DP
**Key insight:** The best path ending at `(r, c)` comes from one of three cells above: `(r−1, c−1)`, `(r−1, c)`, `(r−1, c+1)`. So `dp[c] = a[r][c] + min(prev[c−1], prev[c], prev[c+1])`, clamped at the edges. Keep only the previous row. Answer = min of the last row.
**Go-to:** Rolling-row DP, O(n²) time, O(n) space

## Problem
In an n × n matrix, a falling path starts anywhere in the first row and moves to the next row straight down or one column diagonally each step. Return the minimum sum of such a path. [LeetCode](https://leetcode.com/problems/minimum-falling-path-sum/)

**Examples:**
```
Input:  matrix = [[2,1,3],[6,5,4],[7,8,9]]
Output: 13
Why:    1 → 5 → 7 or 1 → 4 → 8 both sum to 13.

Input:  matrix = [[-19,57],[-40,-5]]
Output: -59
Why:    -19 → -40.
```

**Constraints:**
- 1 ≤ n ≤ 100; values in [−100, 100].

## Hints
<details><summary>Hint 1</summary>
A path ends at (r, c). Where could it have been one row earlier?
</details>
<details><summary>Hint 2</summary>
Only three cells above, so the best ending at (r, c) depends on three values of the previous row.
</details>
<details><summary>Hint 3</summary>
Keep a row array; new[c] = a[r][c] + min of prev[c−1..c+1] within bounds. Return min(last row).
</details>

## Clarifying Questions
- Negative values? (Yes, down to −100; no issue for min-sum DP.)
- Square matrix? (Yes.)
- Can you modify the input? (Ask; in-place DP saves the extra row.)

## Example Walkthrough
Example 1: row 1 becomes [6+1, 5+1, 4+1] = [7,6,5]; row 2 becomes [7+6, 8+5, 9+5] = [13,13,14]. Min 13.

## Approaches

### 1. Recursion from Each Start: O(3ⁿ · n) time, O(n) space
Try all three moves from every top cell.

### 2. Rolling-row DP ⭐ Go-to: O(n²) time, O(n) space
**Why it's the go-to:** linear in the grid size and tiny code.

## Dry Run (Approach 2)
matrix = [[2,1,3],[6,5,4],[7,8,9]].

| row | prev | new row |
|-----|------|---------|
| 0 | – | [2, 1, 3] |
| 1 | [2,1,3] | [6+min(2,1)=7, 5+min(2,1,3)=6, 4+min(1,3)=5] |
| 2 | [7,6,5] | [7+6=13, 8+5=13, 9+5=14] |

Answer **13**.

## Edge Case Check
- n = 1 → that value. ✅
- All negatives → still the min sum. ✅
- Edge columns → only two parents. ✅

## ⚠️ Pitfalls
- **Out-of-range parents at column 0 and n−1:** clamp, don't read garbage.
- **Overwriting the row in place left to right:** new[c] then reads an updated prev[c−1]; use a fresh array.
- **Returning the last cell instead of min of the last row.**

## 🎯 What the Interviewer Wants
- Clean recurrence and boundaries.
- O(n) extra space.

## Follow-ups
- **Triangle shape, two parents:** [LC 0120 Triangle](../05-0120-triangle/)
- **Right/down moves:** [LC 0064 Minimum Path Sum](../03-0064-minimum-path-sum/)
- **Different column each row (track best two):** [LC 1289 Minimum Falling Path Sum II](../20-1289-minimum-falling-path-sum-ii/)
