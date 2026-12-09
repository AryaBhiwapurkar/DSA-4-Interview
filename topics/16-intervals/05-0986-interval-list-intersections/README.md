---
number: 986
title: Interval List Intersections
difficulty: Medium
topic: Intervals
pattern: Two pointers over two sorted lists; advance the one that ends first
link: https://leetcode.com/problems/interval-list-intersections/
lists: [Interview Extras]
followup_of: []
related: ["0056 Merge Intervals", "0057 Insert Interval", "0088 Merge Sorted Array"]
---

# 0986. Interval List Intersections

## ⚡ 30-Second Summary
**Pattern:** Two pointers on two sorted interval lists
**Key insight:** The overlap of [a1, a2] and [b1, b2] is `[max(a1, b1), min(a2, b2)]` if that's non-empty. After comparing, the interval that **ends first** can't overlap anything later in the other list, so advance its pointer.
**Go-to:** Two pointers, O(m + n) time, O(1) extra space

## Problem
Given two lists of closed intervals, each sorted and pairwise disjoint, return the intersection of the two lists (as a sorted list of closed intervals). [LeetCode](https://leetcode.com/problems/interval-list-intersections/)

**Examples:**
```
Input:  firstList = [[0,2],[5,10],[13,23],[24,25]], secondList = [[1,5],[8,12],[15,24],[25,26]]
Output: [[1,2],[5,5],[8,10],[15,23],[24,24],[25,25]]
Why:    Each overlap is the max of the starts to the min of the ends; touching endpoints give single points.

Input:  firstList = [[1,3],[5,9]], secondList = []
Output: []
Why:    Nothing to intersect with.
```

**Constraints:**
- 0 ≤ m, n ≤ 1000; each list sorted and disjoint; intervals closed.

## Hints
<details><summary>Hint 1</summary>
How do you compute the overlap of just two intervals?
</details>
<details><summary>Hint 2</summary>
[max(starts), min(ends)], valid when max start ≤ min end. Now: both lists are sorted, so which merge-like technique fits?
</details>
<details><summary>Hint 3</summary>
Pointers i, j. Record the overlap if valid, then advance whichever interval has the smaller end (it's finished).
</details>

## Clarifying Questions
- Closed intervals, so [1,2] and [2,3] intersect at [2,2]? (Yes.)
- Can either list be empty? (Yes → empty answer.)
- Is the output required sorted? (It comes out sorted naturally.)

## Example Walkthrough
Example 1: [0,2] vs [1,5] → [1,2]; 2 < 5 so advance the first list. [5,10] vs [1,5] → [5,5]; 5 < 10 so advance the second. [5,10] vs [8,12] → [8,10]; advance the first. And so on.

## Approaches

### 1. Compare Every Pair: O(m · n) time, O(1) extra space
Check every (a, b) pair and collect non-empty overlaps (already in order if you loop a then b, since both lists are sorted and disjoint).

### 2. Two Pointers ⭐ Go-to: O(m + n) time, O(1) extra space
**Why it's the go-to:** linear and only a few lines.

## Dry Run (Approach 2)
A = [[0,2],[5,10]], B = [[1,5],[8,12]].

| i, j | A[i] | B[j] | lo, hi | add? | advance |
|------|------|------|--------|------|---------|
| 0, 0 | [0,2] | [1,5] | 1, 2 | [1,2] | i (2 < 5) |
| 1, 0 | [5,10] | [1,5] | 5, 5 | [5,5] | j (5 < 10) |
| 1, 1 | [5,10] | [8,12] | 8, 10 | [8,10] | i (10 < 12) |
| 2, 1 | done | | | | |

## Edge Case Check
- One list empty → []. ✅
- Touching endpoints → single-point intervals. ✅
- One interval containing several of the other list → each gets its own overlap. ✅

## ⚠️ Pitfalls
- **Advancing both pointers** on equal ends is fine, but advancing the one with the larger end loses overlaps.
- **Using `<` instead of `<=`** in the overlap test drops single-point intersections.
- **Python mutable default** (`res=[]` as a default argument): always build a fresh list inside.

## 🎯 What the Interviewer Wants
- The overlap formula and the "advance the one that ends first" rule.
- O(m + n) without extra structures.

## Follow-ups
- **Union instead of intersection:** [LC 0056 Merge Intervals](../03-0056-merge-intervals/)
- **Insert one interval into a sorted list:** [LC 0057 Insert Interval](../04-0057-insert-interval/)
- **Same two-pointer merge on arrays:** [LC 0088 Merge Sorted Array](../../02-two-pointers/08-0088-merge-sorted-array/)
