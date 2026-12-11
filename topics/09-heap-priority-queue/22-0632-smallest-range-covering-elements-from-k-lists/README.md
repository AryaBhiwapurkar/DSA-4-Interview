---
number: 632
title: Smallest Range Covering Elements from K Lists
difficulty: Hard
topic: Heap / Priority Queue
pattern: Min-heap of one pointer per list + running max
link: https://leetcode.com/problems/smallest-range-covering-elements-from-k-lists/
lists: [Interview Extras]
followup_of: []
related: ["0023 Merge k Sorted Lists", "0076 Minimum Window Substring", "0378 Kth Smallest Element in a Sorted Matrix"]
---

# 0632. Smallest Range Covering Elements from K Lists

## ⚡ 30-Second Summary
**Pattern:** k-way merge where the heap holds one "current" element per list
**Key insight:** A range that covers all lists just needs one chosen element from each list: the range is [min chosen, max chosen]. Start with every list's first element. The only way to possibly shrink the range is to advance the list that holds the **minimum**. Use a min-heap for the minimum and a variable for the maximum. Stop when some list runs out.
**Go-to:** Min-heap + running max, O(N log k) time (N = total elements), O(k) space

## Problem
Given k sorted lists, find the smallest range [a, b] that includes at least one number from each list. A smaller range has a smaller `b − a`, or the same width and a smaller `a`. [LeetCode](https://leetcode.com/problems/smallest-range-covering-elements-from-k-lists/)

**Examples:**
```
Input:  nums = [[4,10,15,24,26],[0,9,12,20],[5,18,22,30]]
Output: [20,24]
Why:    24 from list 1, 20 from list 2 and 22 from list 3 all fit in a width-4 range; nothing narrower covers all three.

Input:  nums = [[1,2,3],[1,2,3],[1,2,3]]
Output: [1,1]
Why:    1 is in every list.
```

**Constraints:**
- 1 ≤ k ≤ 3500; each list has ≤ 50 elements (N ≤ 1.75·10⁵); values ±10⁵; lists sorted.

## Hints
<details><summary>Hint 1</summary>
Pick one element from each list. What is the range that covers exactly those?
</details>
<details><summary>Hint 2</summary>
[min, max] of the picks. Starting from the first element of each list, which pick should you change to have any chance of a smaller range?
</details>
<details><summary>Hint 3</summary>
Advance the list holding the current minimum (raising the max can't help). Min-heap of (value, list, index), plus a variable for the current max. Record max − min each time; stop when the min's list is exhausted.
</details>

## Clarifying Questions
- Tie-break between ranges? (Same width → smaller start.)
- Duplicates inside a list? (Allowed; lists are non-decreasing.)
- Can a list be empty? (No, each has at least one element.)

## Example Walkthrough
Heads 4, 0, 5 → range [0,5]. Advancing the minimum each time gives ranges [4,9], [5,10], [9,18], [10,18], [12,18], [15,20], [18,24], [20,24]. List 2's 20 was its last element, so stop. Best: [20,24] (width 4).

## Approaches

### 1. Merge + Sliding Window: O(N log N) time, O(N) space
Flatten to (value, list) pairs and sort. Then it's "minimum window covering all k colours" (LC 76): grow right until all lists are covered, shrink left while still covered, record the width.

### 2. Min-heap + Running Max ⭐ Go-to: O(N log k) time, O(k) space
Heap of k current elements; pop the min, compare widths, push its successor, update the max.
**Why it's the go-to:** log k instead of log N, O(k) memory, and the code is short.

## Dry Run (Approach 2)
Lists A = [4,10,15,24,26], B = [0,9,12,20], C = [5,18,22,30].

| pop (min) | max | width | best | push |
|-----------|-----|-------|------|------|
| 0 (B) | 5 | 5 | [0,5] | 9 |
| 4 (A) | 9 | 5 | – | 10 |
| 5 (C) | 10 | 5 | – | 18 → max 18 |
| 9, 10, 12 | 18 | 9, 8, 6 | – | 12, 15, 20 → max 20 |
| 15 (A) | 20 | 5 | – | 24 → max 24 |
| 18 (C) | 24 | 6 | – | 22 |
| 20 (B) | 24 | **4** | **[20,24]** | B exhausted → stop |

## Edge Case Check
- k = 1 → [x, x] for its first element. ✅
- A value common to all lists → width 0. ✅
- Equal widths → the first one found has the smaller start (the min only increases), so update on `<` only. ✅

## ⚠️ Pitfalls
- **Continuing after one list is exhausted:** without that list, the range no longer covers all k lists.
- **Updating on `<=`:** later ranges with equal width have a larger start; keep `<`.
- **Recomputing the max with a scan** each step: O(k) per step. Track it incrementally (it never decreases).

## 🎯 What the Interviewer Wants
- The argument that only the minimum is worth advancing.
- A k-way merge heap with an extra running max.
- The sliding-window alternative (LC 76) as a cross-check.

## Follow-ups
- **Plain k-way merge:** [LC 0023 Merge k Sorted Lists](../../06-linked-list/28-0023-merge-k-sorted-lists/)
- **Window covering all required items:** [LC 0076 Minimum Window Substring](../../03-sliding-window/15-0076-minimum-window-substring/)
- **k-way merge over matrix rows:** [LC 0378 Kth Smallest Element in a Sorted Matrix](../08-0378-kth-smallest-element-in-a-sorted-matrix/)
