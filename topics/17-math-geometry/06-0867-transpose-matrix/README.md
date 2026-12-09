---
number: 867
title: Transpose Matrix
difficulty: Easy
topic: Math & Geometry
pattern: New n × m matrix, result[c][r] = m[r][c]
link: https://leetcode.com/problems/transpose-matrix/
lists: [Interview Extras]
followup_of: []
related: ["0048 Rotate Image", "0054 Spiral Matrix", "0059 Spiral Matrix II"]
---

# 0867. Transpose Matrix

## ⚡ 30-Second Summary
**Pattern:** Index swap
**Key insight:** The transpose flips over the main diagonal: row r, column c moves to row c, column r. An m × n input gives an n × m output, so for non-square input you **must** allocate a new matrix. In-place swapping above the diagonal only works when m == n (that's the first step of Rotate Image).
**Go-to:** New matrix, O(mn) time, O(mn) space (the output)

## Problem
Return the transpose of a 2-D matrix: rows become columns. [LeetCode](https://leetcode.com/problems/transpose-matrix/)

**Examples:**
```
Input:  matrix = [[1,2,3],[4,5,6],[7,8,9]]
Output: [[1,4,7],[2,5,8],[3,6,9]]
Why:    The first column 1,4,7 becomes the first row.

Input:  matrix = [[1,2,3],[4,5,6]]
Output: [[1,4],[2,5],[3,6]]
Why:    A 2 × 3 matrix becomes 3 × 2.
```

**Constraints:**
- 1 ≤ m, n ≤ 1000; m · n ≤ 10⁵.

## Hints
<details><summary>Hint 1</summary>
Where does element (r, c) end up?
</details>
<details><summary>Hint 2</summary>
At (c, r). What shape is the result if the input isn't square?
</details>
<details><summary>Hint 3</summary>
Allocate n rows of m columns, then set result[c][r] = matrix[r][c] for every cell.
</details>

## Clarifying Questions
- Can it be non-square? (Yes, so the shape changes.)
- May I modify the input? (Only helps if square.)

## Example Walkthrough
[[1,2,3],[4,5,6]]: result is 3 × 2. (0,1)=2 goes to (1,0); (1,2)=6 goes to (2,1). Result [[1,4],[2,5],[3,6]].

## Approaches

### 1. Swap In Place When Square: O(mn) time, O(1) extra if square
If m == n, swap matrix[r][c] with matrix[c][r] for c > r and return the input. Otherwise fall back to building a new matrix.

### 2. Build a New n × m Matrix ⭐ Go-to: O(mn) time, O(mn) space
**Why it's the go-to:** one rule works for every shape; the output space is required anyway.

## Dry Run (Approach 2)
matrix = [[1,2,3],[4,5,6]] → result 3 × 2.

| (r, c) | value | written to |
|--------|-------|------------|
| (0,0) | 1 | (0,0) |
| (0,1) | 2 | (1,0) |
| (0,2) | 3 | (2,0) |
| (1,0) | 4 | (0,1) |
| (1,1) | 5 | (1,1) |
| (1,2) | 6 | (2,1) |

Result **[[1,4],[2,5],[3,6]]**.

## Edge Case Check
- 1 × n → n × 1 column. ✅
- 1 × 1 → unchanged. ✅
- Square → same shape, mirrored. ✅

## ⚠️ Pitfalls
- **Allocating m × n instead of n × m:** index out of range for non-square input.
- **In-place swap over the whole matrix (c from 0):** swaps each pair twice, giving the original back.
- **Python `[[0] * m] * n`:** aliased rows.

## 🎯 What the Interviewer Wants
- Handling the shape change correctly.
- Knowing the in-place swap and its square-only limitation.

## Follow-ups
- **Rotate 90° in place (transpose + reverse rows):** [LC 0048 Rotate Image](../07-0048-rotate-image/)
- **Other index walks:** [LC 0054 Spiral Matrix](../08-0054-spiral-matrix/)
