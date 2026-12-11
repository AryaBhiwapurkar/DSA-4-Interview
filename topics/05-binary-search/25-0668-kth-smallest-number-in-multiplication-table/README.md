---
number: 668
title: Kth Smallest Number in Multiplication Table
difficulty: Hard
topic: Binary Search
pattern: Binary search on the value, count cells ≤ x per row
link: https://leetcode.com/problems/kth-smallest-number-in-multiplication-table/
lists: [Interview Extras]
followup_of: ["0378 Kth Smallest Element in a Sorted Matrix"]
related: ["0378 Kth Smallest Element in a Sorted Matrix", "0719 Find K-th Smallest Pair Distance", "1351 Count Negative Numbers in a Sorted Matrix"]
---

# 0668. Kth Smallest Number in Multiplication Table

## ⚡ 30-Second Summary
**Pattern:** Binary search on the answer value with a counting function
**Key insight:** You can't build the table (up to 9·10⁸ cells), but you can **count** how many cells are ≤ x in O(m): row i holds i, 2i, …, n·i, so it contributes `min(x / i, n)`. The answer is the smallest x with count(x) ≥ k, and that x is always a real table value.
**Go-to:** Binary search on value, O(m · log(m·n)) time, O(1) space

## Problem
In an m × n multiplication table (cell (i, j) = i·j, 1-indexed), return the k-th smallest number. [LeetCode](https://leetcode.com/problems/kth-smallest-number-in-multiplication-table/)

**Examples:**
```
Input:  m = 3, n = 3, k = 5
Output: 3
Why:    Sorted cells are 1,2,2,3,3,4,6,6,9; the 5th is 3.

Input:  m = 2, n = 3, k = 6
Output: 6
Why:    Sorted cells are 1,2,2,3,4,6; the 6th is the largest, 6.
```

**Constraints:**
- 1 ≤ m, n ≤ 3·10⁴; 1 ≤ k ≤ m·n, so the table itself is far too big.

## Hints
<details><summary>Hint 1</summary>
Listing the cells is out. Can you answer "how many cells are ≤ x?" quickly instead?
</details>
<details><summary>Hint 2</summary>
Row i is i, 2i, 3i, …, n·i. How many of them are ≤ x?
</details>
<details><summary>Hint 3</summary>
count(x) = Σ min(x / i, n). Binary search x in [1, m·n] for the first value with count(x) ≥ k.
</details>

## Clarifying Questions
- 1-indexed table and k? (Yes.)
- Duplicates count separately? (Yes, 2 appears twice in a 3×3 table.)
- Range of m·n? (Up to 9·10⁸, which fits in 32-bit, but use 64-bit for safety in counts.)

## Example Walkthrough
Example 1: count(2) = min(2,3) + min(1,3) + min(0,3) = 3 < 5. count(3) = 3 + 1 + 1 = 5 ≥ 5. So the answer is 3.

## Approaches

### 1. Build and Sort: O(mn log mn) time, O(mn) space
List every product, sort, take index k − 1. Only for tiny tables.

### 2. Min-heap over Rows: O(k log m) time, O(m) space
Push the first cell of each row; pop k times, pushing the next cell of the popped row (like 0378). Too slow when k is ~10⁸.

### 3. Binary Search on Value ⭐ Go-to: O(m · log(mn)) time, O(1) space
Search x in [1, m·n]; count(x) ≥ k → hi = x, else lo = x + 1.
**Why it's the go-to:** independent of k, and the count is one line.

## Dry Run (Approach 3)
m = 2, n = 3, k = 6.

| lo | hi | mid | count(mid) = min(mid/1,3) + min(mid/2,3) | action |
|----|----|-----|------------------------------------------|--------|
| 1 | 6 | 3 | 3 + 1 = 4 < 6 | lo = 4 |
| 4 | 6 | 5 | 3 + 2 = 5 < 6 | lo = 6 |
| 6 | 6 | – | – | answer **6** |

## Edge Case Check
- k = 1 → 1. ✅
- k = m·n → m·n. ✅
- m = 1 → simply k. ✅

## ⚠️ Pitfalls
- **Returning mid when count(mid) == k:** mid might not be in the table; keep shrinking to the smallest x with count ≥ k.
- **Forgetting the `min(…, n)` cap:** x / i can exceed the row length.
- **Iterating over the longer side:** loop over min(m, n) rows (swap if needed) to save time.

## 🎯 What the Interviewer Wants
- Recognising "k-th smallest in an implicit sorted structure" → binary search on value + count.
- Arguing why the result is a real table value (smallest x where the count crosses k).

## Follow-ups
- **Explicit sorted matrix:** [LC 0378 Kth Smallest Element in a Sorted Matrix](../../09-heap-priority-queue/08-0378-kth-smallest-element-in-a-sorted-matrix/)
- **Same trick on pair distances:** [LC 0719 Find K-th Smallest Pair Distance](../26-0719-find-k-th-smallest-pair-distance/)
- **Counting in a sorted matrix:** [LC 1351 Count Negative Numbers in a Sorted Matrix](../06-1351-count-negative-numbers-in-a-sorted-matrix/)
