---
number: 308
title: Range Sum Query 2D - Mutable
difficulty: Hard
topic: Advanced Data Structures
pattern: 2-D Fenwick tree (binary indexed tree)
link: https://leetcode.com/problems/range-sum-query-2d-mutable/
lists: [Interview Extras]
followup_of: ["0307 Range Sum Query - Mutable", "0304 Range Sum Query 2D - Immutable"]
related: ["0307 Range Sum Query - Mutable", "0304 Range Sum Query 2D - Immutable", "0315 Count of Smaller Numbers After Self"]
---

# 0308. Range Sum Query 2D - Mutable

## ⚡ 30-Second Summary
**Pattern:** Fenwick tree in two dimensions
**Key insight:** A 1-D Fenwick tree (0307) answers prefix sums with `i += i & -i` / `i -= i & -i` loops. Nest the same loop for columns inside the loop for rows and you get 2-D prefix sums with point updates, both in O(log m · log n). A rectangle is then four prefix sums combined by inclusion-exclusion, exactly like 0304.
**Go-to:** 2-D Fenwick tree, O(log m · log n) per update and query, O(mn) space

## Problem
(LeetCode Premium.) Given a matrix, support `update(row, col, val)` (set a cell) and `sumRegion(r1, c1, r2, c2)` (sum of the inclusive rectangle), interleaved. [LeetCode](https://leetcode.com/problems/range-sum-query-2d-mutable/)

**Examples:**
```
Input:  NumMatrix([[3,0,1,4,2],[5,6,3,2,1],[1,2,0,1,5],[4,1,0,1,7],[1,0,3,0,5]])
        sumRegion(2,1,4,3), update(3,2,2), sumRegion(2,1,4,3)
Output: [null, 8, null, 10]
Why:    Rows 2..4, columns 1..3 hold 2+0+1 + 1+0+1 + 0+3+0 = 8. Setting (3,2) from 0 to 2 adds 2.
```

**Constraints:**
- m, n ≤ 200; up to 5000 calls of each kind, so O(mn) per query (10⁴ × 4·10⁴ ops) is borderline and logs are expected.

## Hints
<details><summary>Hint 1</summary>
With no updates, 2-D prefix sums (0304) answer a rectangle in O(1). What breaks when a cell changes?
</details>
<details><summary>Hint 2</summary>
In 1-D (0307), a Fenwick tree gives prefix sums and point updates in O(log n). Can its index trick work on two coordinates at once?
</details>
<details><summary>Hint 3</summary>
Nest the loops: for (i = r+1; i ≤ m; i += i&-i) for (j = c+1; j ≤ n; j += j&-j) tree[i][j] += delta. Query is the same with -=. Store the matrix to turn "set" into a delta.
</details>

## Clarifying Questions
- `update` sets the value (not adds)? (Sets, so compute delta = val − old.)
- Inclusive rectangle corners? (Yes.)
- Ratio of updates to queries? (Unknown, so balance both.)

## Example Walkthrough
sumRegion(2,1,4,3) = P(4,3) − P(1,3) − P(4,0) + P(1,0), where P(r, c) is the sum of the rectangle (0,0)..(r,c). update(3,2,2) has delta +2, pushed into O(log m · log n) tree cells; the same query now returns 10.

## Approaches

### 1. Plain Matrix: O(1) update, O(mn) query, O(1) extra
Set the cell; sum the rectangle cell by cell.

### 2. Row Prefix Sums: O(n) update, O(m) query, O(mn) space
Each row keeps its own prefix array; an update rebuilds the rest of one row, a query adds one difference per row.

### 3. 2-D Fenwick Tree ⭐ Go-to: O(log m · log n) both, O(mn) space
Point add + 2-D prefix sum, then inclusion-exclusion.
**Why it's the go-to:** balanced for any mix of operations, and the code is the 1-D Fenwick with a second loop. (A 2-D segment tree also works but is much longer.)

## Dry Run (Approach 3)
Matrix [[1,2],[3,4]] (1-indexed tree 2×2). The tree stores tree[1][1] = 1, tree[1][2] = 1+2 = 3, tree[2][1] = 1+3 = 4, tree[2][2] = 10.

| call | work | result |
|------|------|--------|
| sumRegion(0,0,1,1) | P(1,1) = tree[2][2] = 10 | 10 |
| update(1,0,0) | delta −3 at (2,1): tree[2][1] −= 3, tree[2][2] −= 3 | – |
| sumRegion(1,0,1,1) | P(1,1) − P(0,1) = 7 − tree[1][2] (3) | 4 |

## Edge Case Check
- 1 × 1 matrix → single-cell sums and updates. ✅
- Updating to the same value → delta 0, no change. ✅
- Rectangle touching row 0 / col 0 → the P(−1, ·) terms are 0. ✅

## ⚠️ Pitfalls
- **Adding `val` instead of `val − old`:** update sets the cell; keep a copy of the matrix.
- **0-based vs 1-based:** the Fenwick tree is 1-indexed; shift by +1 once at the boundary.
- **Inclusion-exclusion signs:** P(r2,c2) − P(r1−1,c2) − P(r2,c1−1) + P(r1−1,c1−1).
- **Building by m·n updates** costs O(mn log m log n); fine here, but an O(mn) build exists.

## 🎯 What the Interviewer Wants
- Extending 1-D Fenwick to 2-D and explaining the complexity.
- Weighing the simpler row-prefix approach against the logarithmic one based on the operation mix.

## Follow-ups
- **1-D version:** [LC 0307 Range Sum Query - Mutable](../01-0307-range-sum-query-mutable/)
- **No updates, O(1) queries:** [LC 0304 Range Sum Query 2D - Immutable](../../01-arrays-hashing/34-0304-range-sum-query-2d-immutable/)
- **Fenwick tree used for counting:** [LC 0315 Count of Smaller Numbers After Self](../03-0315-count-of-smaller-numbers-after-self/)
