---
number: 1277
title: Count Square Submatrices with All Ones
difficulty: Medium
topic: 2-D DP
pattern: dp = 1 + min(top, left, diag) = number of squares ending here
link: https://leetcode.com/problems/count-square-submatrices-with-all-ones/
lists: [Interview Extras]
followup_of: ["0221 Maximal Square"]
related: ["0221 Maximal Square", "0085 Maximal Rectangle", "1504 Count Submatrices With All Ones"]
---

# 1277. Count Square Submatrices with All Ones

## ⚡ 30-Second Summary
**Pattern:** Maximal-square DP, summed instead of maxed
**Key insight:** `dp[r][c]` = side of the largest all-1 square whose bottom-right corner is (r, c), computed as `1 + min(top, left, diag)` (0221). A largest side of k means exactly k squares end at that corner (sides 1..k). So the answer is just **the sum of the dp table**.
**Go-to:** Maximal-square DP + sum, O(mn) time, O(1) extra (in place) or O(n)

## Problem
Given a 0/1 matrix, count all square submatrices that contain only 1s. [LeetCode](https://leetcode.com/problems/count-square-submatrices-with-all-ones/)

**Examples:**
```
Input:  matrix = [[0,1,1,1],[1,1,1,1],[0,1,1,1]]
Output: 15
Why:    10 squares of side 1, 4 of side 2, 1 of side 3.

Input:  matrix = [[1,0,1],[1,1,0],[1,1,0]]
Output: 7
Why:    6 single 1s plus one 2×2 block in the bottom-left.
```

**Constraints:**
- 1 ≤ m, n ≤ 300.

## Hints
<details><summary>Hint 1</summary>
Count squares by their bottom-right corner. How many end at a given cell?
</details>
<details><summary>Hint 2</summary>
If the largest square ending there has side k, then the ones with sides 1..k all do too: k squares.
</details>
<details><summary>Hint 3</summary>
dp = 1 + min(top, left, top-left) for 1-cells (0 for 0-cells). Sum all dp values.
</details>

## Clarifying Questions
- Squares only, not rectangles? (Squares.)
- Overlapping squares counted separately? (Yes.)
- Can the input be modified? (If yes, store dp in place.)

## Example Walkthrough
Example 1: the dp table is [[0,1,1,1],[1,1,2,2],[0,1,2,3]]; the sum is 3 + 6 + 6 = 15.

## Approaches

### 1. Try Every Corner and Size: O(mn · min(m,n)²) time, O(1) space
For each top-left and side k, check the new row and column as k grows; stop at the first 0.

### 2. Maximal-square DP + Sum ⭐ Go-to: O(mn) time, O(n) space
**Why it's the go-to:** a one-line change from 0221, and the "k squares end here" argument is quick to explain.

## Dry Run (Approach 2)
matrix = [[1,1],[1,1]].

| cell | top, left, diag | dp | running sum |
|------|-----------------|----|-------------|
| (0,0) | edge | 1 | 1 |
| (0,1) | edge | 1 | 2 |
| (1,0) | edge | 1 | 3 |
| (1,1) | 1, 1, 1 | 2 | **5** |

Four 1×1 squares + one 2×2 = 5.

## Edge Case Check
- All zeros → 0. ✅
- Single row/column → count of 1s. ✅
- All ones n×n → 1² + 2² + … + n². ✅

## ⚠️ Pitfalls
- **Taking the max (0221) instead of the sum.**
- **Applying the recurrence to 0-cells:** they must be 0.
- **Rolling row without the diagonal:** keep the old dp[c−1] of the previous row in a variable.

## 🎯 What the Interviewer Wants
- Reusing the maximal-square DP and the counting argument.
- O(mn) with small extra space.

## Follow-ups
- **Largest square only:** [LC 0221 Maximal Square](../06-0221-maximal-square/)
- **Largest rectangle (histogram per row):** [LC 0085 Maximal Rectangle](../../04-stack/24-0085-maximal-rectangle/)
- **Count all-1 rectangles:** [LC 1504 Count Submatrices With All Ones](../08-1504-count-submatrices-with-all-ones/)
