---
number: 378
title: Kth Smallest Element in a Sorted Matrix
difficulty: Medium
topic: Heap / Priority Queue
pattern: Binary search on the value + staircase count (or k-way merge with a heap)
link: https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/
lists: [Interview Extras]
followup_of: []
related: ["0373 Find K Pairs with Smallest Sums", "0240 Search a 2D Matrix II", "0023 Merge k Sorted Lists"]
---

# 0378. Kth Smallest Element in a Sorted Matrix

## ⚡ 30-Second Summary
**Pattern:** Binary search on the answer value
**Key insight:** Since rows and columns are sorted, you can count the entries ≤ v in O(n) with a staircase walk from the bottom-left corner. The answer is the smallest v with count(v) ≥ k, so binary search v over [min, max]. The heap alternative merges the n sorted rows and pops k times.
**Go-to:** Binary search on value, O(n · log(max − min)) time, O(1) space

## Problem
Given an n × n matrix whose rows and columns are sorted ascending, return the k-th smallest element (counting duplicates). Memory should be better than O(n²). [LeetCode](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/)

**Examples:**
```
Input:  matrix = [[1,5,9],[10,11,13],[12,13,15]], k = 8
Output: 13
Why:    Sorted: 1,5,9,10,11,12,13,13,15; the 8th is 13.

Input:  matrix = [[-5]], k = 1
Output: -5
Why:    Single cell.
```

**Constraints:**
- 1 ≤ n ≤ 300; values in [−10⁹, 10⁹]; 1 ≤ k ≤ n².

## Hints
<details><summary>Hint 1</summary>
This is like merging n sorted lists. Which structure pops the next smallest among n candidates?
</details>
<details><summary>Hint 2</summary>
A min-heap works in O(k log n). To do better, ask instead: for a guessed value v, how many entries are ≤ v? Can you count that in O(n)?
</details>
<details><summary>Hint 3</summary>
Start at the bottom-left: if the cell is ≤ v, the whole column above it counts, so move right; otherwise move up. Binary search the smallest v with count ≥ k.
</details>

## Clarifying Questions
- Duplicates count separately? (Yes, k-th in sorted order with repeats.)
- Square matrix? (Yes, n × n.)
- Value range? (±10⁹: use 64-bit when computing `hi − lo` in C++.)

## Example Walkthrough
Example 1: the answer is the smallest v such that at least 8 entries are ≤ v. count(12) = 6, count(13) = 8 → 13.

## Approaches

### 1. Flatten and Sort: O(n² log n) time, O(n²) space
Ignores the structure; violates the memory hint.

### 2. Min-heap k-way Merge: O(k log n) time, O(n) space
Push the first element of each row (value, row, col); pop k − 1 times, pushing the next element of the popped row each time. The top is the answer.

### 3. Binary Search on Value ⭐ Go-to: O(n log(max − min)) time, O(1) space
Staircase count inside a binary search over the value range.
**Why it's the go-to:** independent of k (k can be n² = 9·10⁴), constant space, and a common interview "aha". Present the heap first if you need a warm-up.

## Dry Run (Approach 3)
matrix = [[1,5,9],[10,11,13],[12,13,15]], k = 8.

| lo | hi | mid | count(≤ mid) | move |
|----|----|-----|--------------|------|
| 1 | 15 | 8 | 2 | lo = 9 |
| 9 | 15 | 12 | 6 | lo = 13 |
| 13 | 15 | 14 | 8 | hi = 14 |
| 13 | 14 | 13 | 8 | hi = 13 → **13** |

## Edge Case Check
- 1 × 1 → that value. ✅
- k = n² → the max (bottom-right). ✅
- Negative values → floor division for mid (Python `//`; C++ with a nonnegative `hi − lo`). ✅
- The answer must exist in the matrix → "smallest v with count ≥ k" always lands on a real entry. ✅

## ⚠️ Pitfalls
- **`(lo + hi) / 2` in C++ with ±10⁹:** `lo + hi` fits, but `hi − lo` can reach 2·10⁹ and overflow int. Use `long long` or `lo + (hi − lo) / 2` in 64-bit.
- **Stopping at count == k:** that mid may not be in the matrix; keep shrinking to the smallest v with count ≥ k.
- **Heap: pushing all n² cells:** defeats the memory goal; push one per row.

## 🎯 What the Interviewer Wants
- The heap merge (baseline), then binary search on the answer with the staircase count.
- A correct argument that the result is an actual matrix value.

## Follow-ups
- **Heap over pairs of two arrays:** [LC 0373 Find K Pairs with Smallest Sums](../07-0373-find-k-pairs-with-smallest-sums/)
- **The staircase walk:** [LC 0240 Search a 2D Matrix II](../../05-binary-search/15-0240-search-a-2d-matrix-ii/)
- **k-way merge with a heap:** [LC 0023 Merge k Sorted Lists](../../06-linked-list/25-0023-merge-k-sorted-lists/)
