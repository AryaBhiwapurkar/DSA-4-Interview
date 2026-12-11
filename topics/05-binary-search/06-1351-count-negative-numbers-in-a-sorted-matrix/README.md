---
number: 1351
title: Count Negative Numbers in a Sorted Matrix
difficulty: Easy
topic: Binary Search
pattern: Staircase walk (or binary search per row)
link: https://leetcode.com/problems/count-negative-numbers-in-a-sorted-matrix/
lists: [Interview Extras]
followup_of: ["0240 Search a 2D Matrix II"]
related: ["0240 Search a 2D Matrix II", "0074 Search a 2D Matrix", "0378 Kth Smallest Element in a Sorted Matrix"]
---

# 1351. Count Negative Numbers in a Sorted Matrix

## ⚡ 30-Second Summary
**Pattern:** Staircase walk on a doubly sorted matrix
**Key insight:** Rows and columns are both non-increasing, so the boundary between non-negatives and negatives only moves **left** as you go down. Start at the top-right, step left while the cell is negative, and add `n - col` per row.
**Go-to:** Staircase, O(m + n) time, O(1) space

## Problem
Every row and every column of a grid is sorted in non-increasing order. Count the negative numbers. [LeetCode](https://leetcode.com/problems/count-negative-numbers-in-a-sorted-matrix/)

**Examples:**
```
Input:  grid = [[4,3,2,-1],[3,2,1,-1],[1,1,-1,-2],[-1,-1,-2,-3]]
Output: 8
Why:    Negatives per row are 1, 1, 2 and 4.

Input:  grid = [[3,2],[1,0]]
Output: 0
Why:    Zero is not negative, so nothing counts.
```

**Constraints:**
- 1 ≤ m, n ≤ 100; values in [-100, 100].
- Rows and columns are non-increasing (the follow-up asks for O(n + m)).

## Hints
<details><summary>Hint 1</summary>
Inside one row, where do the negatives sit? How can you find where they start fast?
</details>
<details><summary>Hint 2</summary>
Going down a column values only shrink, so the first negative in the next row is never to the right of this row's. Can you reuse the position?
</details>
<details><summary>Hint 3</summary>
Keep a column pointer c = n (the first negative column, none yet). For each row, move c left while the cell just left of it is negative, then add n − c.
</details>

## Clarifying Questions
- Is 0 negative? (No.)
- Non-increasing (duplicates allowed) or strictly decreasing? (Non-increasing.)
- Can the grid be a single row or column? (Yes, m, n ≥ 1.)

## Example Walkthrough
Example 1, pointer `c` = first negative column, starting at n = 4 (none yet):
- Row 0: move left past -1 → c = 3, add 4 − 3 = 1.
- Row 1: cell (1,2) = 1 ≥ 0, stay at 3, add 1.
- Row 2: (2,2) = -1 → c = 2, add 2.
- Row 3: walk to c = 0, add 4. Total 8.

## Approaches

### 1. Brute Force: O(m·n) time, O(1) space
Check every cell.

### 2. Binary Search per Row: O(m log n) time, O(1) space
In each row, binary search the first index whose value is < 0; add n minus that index.

### 3. Staircase Walk ⭐ Go-to: O(m + n) time, O(1) space
One pointer moves only left across all rows, so it takes at most n steps in total.
**Why it's the go-to:** it meets the follow-up bound and is as short as the brute force.

## Dry Run (Approach 3)
grid = [[3,-1],[-1,-2]] (the boundary jumps in row 1).

| row | c before | moves | c after | add | count |
|-----|----------|-------|---------|-----|-------|
| 0 | 2 | (0,1) = -1 → left | 1 | 1 | 1 |
| 1 | 1 | (1,0) = -1 → left | 0 | 2 | 3 |

## Edge Case Check
- No negatives → 0 (pointer never moves). ✅
- All negative → m·n (pointer hits 0 in row 0). ✅
- Single cell → 0 or 1. ✅

## ⚠️ Pitfalls
- **Treating 0 as negative:** the test is `< 0`, not `<= 0`.
- **Resetting the column pointer per row:** that's O(m·n) again; the pointer only ever moves left.
- **Starting at the bottom-left and going the wrong way:** pick one corner and make sure each step discards a row or a column.

## 🎯 What the Interviewer Wants
- Using both sort orders (rows and columns), not just one.
- Explaining why the pointer is monotone and the total work is O(m + n).

## Follow-ups
- **Search a value in the same kind of matrix:** [LC 0240 Search a 2D Matrix II](../16-0240-search-a-2d-matrix-ii/)
- **k-th smallest in a sorted matrix (count with a staircase):** [LC 0378 Kth Smallest Element in a Sorted Matrix](../../09-heap-priority-queue/08-0378-kth-smallest-element-in-a-sorted-matrix/)
- **Count with a staircase inside a binary search on the answer:** [LC 0668 Kth Smallest Number in Multiplication Table](../25-0668-kth-smallest-number-in-multiplication-table/)
