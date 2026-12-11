---
number: 360
title: Sort Transformed Array
difficulty: Medium
topic: Two Pointers
pattern: Parabola extremes sit at the ends: merge inward from both ends
link: https://leetcode.com/problems/sort-transformed-array/
lists: [Interview Extras]
followup_of: ["0977 Squares of a Sorted Array"]
related: ["0977 Squares of a Sorted Array", "0088 Merge Sorted Array"]
---

# 0360. Sort Transformed Array

## ⚡ 30-Second Summary
**Pattern:** Squares of a Sorted Array, generalised to any quadratic
**Key insight:** On a sorted x-axis, f(x) = ax² + bx + c is a parabola. If a ≥ 0 it opens upward, so the **largest** values are at the two ends: compare f at both pointers and write the larger into the result from the back. If a < 0 it opens downward, so the **smallest** values are at the ends: write the smaller from the front. a = 0 (a line) is monotonic, so either rule works; the a ≥ 0 branch handles it.
**Go-to:** Two pointers from both ends, O(n) time, O(n) space for the output

## Problem
(LeetCode Premium.) Given a sorted integer array and coefficients a, b, c, apply f(x) = ax² + bx + c to every element and return the results in ascending order. [LeetCode](https://leetcode.com/problems/sort-transformed-array/)

**Examples:**
```
Input:  nums = [-4,-2,2,4], a = 1, b = 3, c = 5
Output: [3,9,15,33]
Why:    f gives 9, 3, 15, 33; sorted that's [3,9,15,33].

Input:  nums = [-4,-2,2,4], a = -1, b = 3, c = 5
Output: [-23,-5,1,7]
Why:    f gives -23, -5, 7, 1; sorted that's [-23,-5,1,7].
```

**Constraints:**
- 1 ≤ n ≤ 200; −100 ≤ nums[i], a, b, c ≤ 100; nums is sorted. Follow-up asks for O(n).

## Hints
<details><summary>Hint 1</summary>
Transform and sort works in O(n log n). What shape does f have, and where are its extreme values on a sorted range?
</details>
<details><summary>Hint 2</summary>
A parabola is monotonic on each side of its vertex, so the extremes over the range are at the ends. Which extreme depends on the sign of a.
</details>
<details><summary>Hint 3</summary>
Two pointers at the ends. a ≥ 0: write max(f(l), f(r)) at the back and move that pointer. a < 0: write min(f(l), f(r)) at the front.
</details>

## Clarifying Questions
- Is nums sorted ascending? (Yes.)
- Can a be 0? (Yes: f is a line, still monotonic.)
- Duplicates in nums? (Allowed; equal f values are fine.)

## Example Walkthrough
Example 1 (a = 1 ≥ 0, fill from the back): ends f(−4) = 9, f(4) = 33 → write 33, r--. f(−4) = 9 vs f(2) = 15 → 15. 9 vs f(−2) = 3 → 9. Then 3. Result [3,9,15,33].

## Approaches

### 1. Transform and Sort: O(n log n) time, O(n) space
Apply f to every element, then sort.

### 2. Two Pointers from Both Ends ⭐ Go-to: O(n) time, O(n) space for the output
Merge inward, filling the back (a ≥ 0) or the front (a < 0).
**Why it's the go-to:** linear, and it's the exact 977 technique with one extra case.

## Dry Run (Approach 2)
nums = [-4,-2,2,4], a = −1, b = 3, c = 5 (a < 0, fill from the front).

| l | r | f(l) | f(r) | write | index |
|---|---|------|------|-------|-------|
| 0 | 3 | −23 | 1 | −23 | 0 |
| 1 | 3 | −5 | 1 | −5 | 1 |
| 2 | 3 | 7 | 1 | 1 | 2 |
| 2 | 2 | 7 | 7 | 7 | 3 |

Result **[-23,-5,1,7]**.

## Edge Case Check
- a = 0, b < 0 (decreasing line) → the ends still hold the max, so the a ≥ 0 branch works. ✅
- Single element → one write. ✅
- Vertex inside the range → the pointers meet near it last. ✅

## ⚠️ Pitfalls
- **Filling from the front when a ≥ 0:** the ends hold the largest values, not the smallest.
- **Treating a = 0 as a separate case** is unnecessary but harmless; just make sure it goes to one branch.
- **Loop `l < r`** leaves the last element unwritten; use `l <= r`.

## 🎯 What the Interviewer Wants
- Reasoning about the parabola's shape instead of sorting.
- Reusing the 977 fill-from-the-back trick and handling both signs of a.

## Follow-ups
- **The special case f(x) = x²:** [LC 0977 Squares of a Sorted Array](../07-0977-squares-of-a-sorted-array/)
- **Merge two sorted runs from the back:** [LC 0088 Merge Sorted Array](../08-0088-merge-sorted-array/)
