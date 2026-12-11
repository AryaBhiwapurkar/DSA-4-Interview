---
number: 1095
title: Find in Mountain Array
difficulty: Hard
topic: Binary Search
pattern: Three binary searches: peak, then each side
link: https://leetcode.com/problems/find-in-mountain-array/
lists: [Interview Extras]
followup_of: ["0852 Peak Index in a Mountain Array"]
related: ["0852 Peak Index in a Mountain Array", "0162 Find Peak Element", "0033 Search in Rotated Sorted Array"]
---

# 1095. Find in Mountain Array

## ⚡ 30-Second Summary
**Pattern:** Split the mountain at its peak, then binary search each monotone half
**Key insight:** A mountain is two sorted arrays glued at the peak. Find the peak by slope (0852), search the **ascending** left side first (it holds the smaller indices), and only if that fails search the **descending** right side with the comparison flipped.
**Go-to:** Three binary searches, O(log n) time and calls, O(1) space

## Problem
You can only read a mountain array (strictly up to one peak, then strictly down) through `get(k)` and `length()`, with at most 100 `get` calls. Return the smallest index whose value equals `target`, or -1. [LeetCode](https://leetcode.com/problems/find-in-mountain-array/)

**Examples:**
```
Input:  mountainArr = [1,2,3,4,5,3,1], target = 3
Output: 2
Why:    3 appears at indices 2 and 5; the smaller one wins.

Input:  mountainArr = [0,1,2,4,2,1], target = 3
Output: -1
Why:    3 is on neither slope.
```

**Constraints:**
- 3 ≤ length ≤ 10⁴, so a linear scan breaks the 100-call limit; ~3·log₂(10⁴) ≈ 42 calls fits.
- The array is a valid mountain (strict on both sides).

## Hints
<details><summary>Hint 1</summary>
The call limit rules out reading the array. Which part of the mountain is sorted?
</details>
<details><summary>Hint 2</summary>
Both sides of the peak are sorted, one ascending and one descending. How do you find the peak with O(log n) reads?
</details>
<details><summary>Hint 3</summary>
Peak: compare get(mid) with get(mid+1). Then binary search [0, peak] ascending; if not found, binary search [peak+1, n−1] with the comparison reversed.
</details>

## Clarifying Questions
- If the target appears twice, which index? (The smaller one, so the left side first.)
- Is the mountain strict? (Yes, no plateaus, so the slope test is unambiguous.)
- Is the call limit on `get` only? (Yes, `length()` is free.)

## Example Walkthrough
Example 1: the slope search finds peak index 4 (value 5). Ascending search on [0..4] for 3 hits index 2 → answer 2, and the right side is never searched.

## Approaches

### 1. Linear Scan: O(n) time and calls, O(1) space
Read left to right and return the first match. Correct, but up to 10⁴ calls.

### 2. Three Binary Searches ⭐ Go-to: O(log n) time and calls, O(1) space
Peak by slope, then ascending search on the left, then descending search on the right.
**Why it's the go-to:** it's the only approach inside the call budget, and each part is a standard template.

## Dry Run (Approach 2)
mountainArr = [3,5,3,2,0], target = 3 (the target is on both sides; the left one must win).

| phase | lo | hi | mid | reads | action |
|-------|----|----|-----|-------|--------|
| peak | 0 | 4 | 2 | a[2]=3, a[3]=2 | falling → hi = 2 |
| peak | 0 | 2 | 1 | a[1]=5, a[2]=3 | falling → hi = 1 |
| peak | 0 | 1 | 0 | a[0]=3, a[1]=5 | rising → lo = 1 → peak 1 |
| left | 0 | 1 | 0 | a[0]=3 | equal → **return 0** |

## Edge Case Check
- Target is the peak → found by the left search. ✅
- Target only on the right slope → left search fails, right search finds it. ✅
- Target on both slopes → left index returned. ✅

## ⚠️ Pitfalls
- **Searching the right side first** returns the larger index.
- **Using the ascending comparison on the descending side:** flip `<` and `>` there.
- **Re-reading values:** cache `get(mid)` in a variable; repeated calls eat the 100-call budget.
- **`mid + 1` out of range in the peak search:** keep `lo < hi` with a floor midpoint so `mid + 1 ≤ hi`.

## 🎯 What the Interviewer Wants
- Decomposing the problem into three known binary searches.
- Respecting an API cost (counting calls), not just time complexity.

## Follow-ups
- **Just the peak:** [LC 0852 Peak Index in a Mountain Array](../11-0852-peak-index-in-a-mountain-array/)
- **Any peak in an unsorted array:** [LC 0162 Find Peak Element](../12-0162-find-peak-element/)
- **Another "two sorted pieces" search:** [LC 0033 Search in Rotated Sorted Array](../14-0033-search-in-rotated-sorted-array/)
