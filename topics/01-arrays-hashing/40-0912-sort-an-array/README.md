---
number: 912
title: Sort an Array
difficulty: Medium
topic: Arrays & Hashing
pattern: Merge sort (or heap sort) from scratch
link: https://leetcode.com/problems/sort-an-array/
lists: [Interview Extras]
followup_of: []
related: ["0148 Sort List", "0215 Kth Largest Element in an Array", "0075 Sort Colors", "0315 Count of Smaller Numbers After Self"]
---

# 0912. Sort an Array

## ⚡ 30-Second Summary
**Pattern:** Write an O(n log n) sort yourself
**Key insight:** The point is to code a guaranteed O(n log n) sort without the library. **Merge sort**: split in half, sort each half, merge with two pointers; always O(n log n) and stable, but needs an O(n) buffer. **Heap sort**: build a max-heap in place, then repeatedly swap the max to the end and sift down; O(1) extra space, but not stable. Plain quicksort risks O(n²) on adversarial inputs (LeetCode has them) unless you randomise the pivot and handle duplicates.
**Go-to:** Merge sort, O(n log n) time, O(n) space

## Problem
Sort an integer array in ascending order without built-in sort functions, in O(n log n) time and with as little extra space as possible. [LeetCode](https://leetcode.com/problems/sort-an-array/)

**Examples:**
```
Input:  nums = [5,2,3,1]
Output: [1,2,3,5]
Why:    Plain ascending order.

Input:  nums = [5,1,1,2,0,0]
Output: [0,0,1,1,2,5]
Why:    Duplicates stay next to each other.
```

**Constraints:**
- 1 ≤ n ≤ 5·10⁴; −5·10⁴ ≤ nums[i] ≤ 5·10⁴.
- No library sort; O(n log n) required.

## Hints
<details><summary>Hint 1</summary>
Which sorts are O(n log n) in the worst case, not just on average?
</details>
<details><summary>Hint 2</summary>
Merge sort (divide, then merge sorted halves) and heap sort (repeatedly extract the max). Quicksort only on average.
</details>
<details><summary>Hint 3</summary>
Merge sort: recurse on [lo, mid) and [mid, hi), then merge into a buffer with two pointers taking the smaller head (≤ keeps it stable), and copy back.
</details>

## Clarifying Questions
- Can I use the library sort? (No; that's the point of the problem.)
- Does stability matter? (Not for plain ints, but merge sort gives it for free.)
- Is extra memory allowed? (Yes, but less is better: heap sort is O(1).)

## Example Walkthrough
[5,2,3,1] → split [5,2] | [3,1] → split again into singles → merge [2,5] and [1,3] → merge: 1 (from right), 2, 3, 5 → [1,2,3,5].

## Approaches

### 1. Built-in Sort (baseline): O(n log n) time, O(log n)–O(n) space
`sort()` / `sorted()`. Not accepted by the problem statement; it's here only as the reference answer for the other two.

### 2. Merge Sort ⭐ Go-to: O(n log n) time, O(n) space
Top-down recursion with one shared buffer.
**Why it's the go-to:** guaranteed O(n log n), stable, and the merge step is something interviewers want to see anyway (it reappears in 0148, 0315, 0493).

### 3. Heap Sort: O(n log n) time, O(1) space
Heapify bottom-up in O(n), then n times: swap root with the last unsorted slot and sift down.
Use it when the interviewer insists on O(1) extra space.

## Dry Run (Approach 2)
Merging [1,5] and [0,2] (from example 2's last level).

| i (left) | j (right) | take | buffer |
|----------|-----------|------|--------|
| 1 | 0 | 0 (right) | [0] |
| 1 | 2 | 1 (left) | [0,1] |
| 5 | 2 | 2 (right) | [0,1,2] |
| 5 | – | 5 (left rest) | [0,1,2,5] |

## Edge Case Check
- n = 1 → unchanged. ✅
- All equal → unchanged. ✅
- Already sorted / reverse sorted → still O(n log n) for both. ✅

## ⚠️ Pitfalls
- **Quicksort with a fixed pivot:** O(n²) on sorted inputs or many duplicates → TLE. Randomise the pivot and use 3-way partitioning if you choose it.
- **Allocating new lists at every merge level (Python):** works, but one reusable buffer is faster.
- **Heap-sort sift-down bounds:** sift only within the unsorted prefix `[0, end)`.
- **Midpoint overflow in C++:** `lo + (hi − lo) / 2` (harmless here, but a good habit).

## 🎯 What the Interviewer Wants
- A correct merge (or heapify + sift-down) written from memory.
- Knowing the trade-offs: stability, extra space, worst case.

## Follow-ups
- **Sort a linked list (merge sort, O(1) extra):** [LC 0148 Sort List](../../06-linked-list/24-0148-sort-list/)
- **Partial sorting / quickselect:** [LC 0215 Kth Largest Element in an Array](../../09-heap-priority-queue/03-0215-kth-largest-element-in-an-array/)
- **Only three values (counting / Dutch flag):** [LC 0075 Sort Colors](../../02-two-pointers/12-0075-sort-colors/)
- **Count something during the merge:** [LC 0315 Count of Smaller Numbers After Self](../../20-advanced-data-structures/03-0315-count-of-smaller-numbers-after-self/)
