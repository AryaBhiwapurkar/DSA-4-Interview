---
number: 59
title: Spiral Matrix II
difficulty: Medium
topic: Math & Geometry
pattern: Shrinking boundaries (fill instead of read)
link: https://leetcode.com/problems/spiral-matrix-ii/
lists: [Interview Extras]
followup_of: ["0054 Spiral Matrix"]
related: ["0054 Spiral Matrix", "0048 Rotate Image", "0885 Spiral Matrix III"]
---

# 0059. Spiral Matrix II

## ⚡ 30-Second Summary
**Pattern:** Spiral walk with four shrinking bounds
**Key insight:** Same walk as Spiral Matrix, but you write `1, 2, 3, ...` instead of reading. Fill the top row, right column, bottom row and left column, then shrink each bound. Because the matrix is square, the last layer is a single cell or empty, so the extra guards needed in 0054 never fire.
**Go-to:** Four bounds, O(n²) time, O(1) extra space

## Problem
Given n, return an n × n matrix filled with 1 to n² in clockwise spiral order, starting at the top-left. [LeetCode](https://leetcode.com/problems/spiral-matrix-ii/)

**Examples:**
```
Input:  n = 3
Output: [[1,2,3],[8,9,4],[7,6,5]]
Why:    1-3 across the top, 4-5 down the right, 6-7 back along the bottom, 8 up, 9 in the centre.

Input:  n = 1
Output: [[1]]
Why:    One cell.
```

**Constraints:**
- 1 ≤ n ≤ 20.

## Hints
<details><summary>Hint 1</summary>
You know exactly which values go in and in what order. Only the position changes.
</details>
<details><summary>Hint 2</summary>
Track the unfilled rectangle with top, bottom, left and right bounds.
</details>
<details><summary>Hint 3</summary>
Fill top row left→right (top++), right column top→bottom (right--), bottom row right→left (bottom--), left column bottom→top (left++). Repeat while the counter ≤ n².
</details>

## Clarifying Questions
- Always square? (Yes, n × n.)
- Clockwise starting at (0,0) going right? (Yes.)

## Example Walkthrough
n = 3: top row gets 1,2,3; right column gets 4,5; bottom row gets 6,7; left column gets 8; bounds now cover only (1,1), which gets 9.

## Approaches

### 1. Direction Vector, Turn When Blocked: O(n²) time, O(1) extra space
Walk with a direction (right, down, left, up). If the next cell is outside or already filled, turn clockwise.

### 2. Four Shrinking Bounds ⭐ Go-to: O(n²) time, O(1) extra space
Fill one side at a time, shrinking the matching bound after each.
**Why it's the go-to:** the same template as 0054, no "is it filled?" checks.

## Dry Run (Approach 2)
n = 4.

| layer | top row | right col | bottom row | left col | bounds after |
|-------|---------|-----------|------------|----------|--------------|
| 0 | 1 2 3 4 | 5 6 7 | 8 9 10 | 11 12 | t=1 b=2 l=1 r=2 |
| 1 | 13 14 | 15 | 16 | (none) | done (17 > 16) |

Result: [[1,2,3,4],[12,13,14,5],[11,16,15,6],[10,9,8,7]].

## Edge Case Check
- n = 1 → [[1]]. ✅
- Even n → last layer is a 2 × 2 ring. ✅
- Odd n → last layer is one centre cell. ✅

## ⚠️ Pitfalls
- **Shrinking a bound before using it** (or after the wrong side) shifts every value by one cell.
- **Direction approach: forgetting the "already filled" check** walks over the first row again.
- **Python `[[0] * n] * n`:** every row is the same list, so one write shows up in all rows. Use a comprehension.

## 🎯 What the Interviewer Wants
- A clean boundary walk without off-by-one errors.
- Recognising it as 0054 in reverse.

## Follow-ups
- **Read a matrix in spiral order:** [LC 0054 Spiral Matrix](../08-0054-spiral-matrix/)
- **Rotate in place:** [LC 0048 Rotate Image](../07-0048-rotate-image/)
- **Spiral outward from a start cell:** [LC 0885 Spiral Matrix III](../10-0885-spiral-matrix-iii/)
