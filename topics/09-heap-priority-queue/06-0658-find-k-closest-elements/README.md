---
number: 658
title: Find K Closest Elements
difficulty: Medium
topic: Heap / Priority Queue
pattern: Binary search for the left edge of a length-k window
link: https://leetcode.com/problems/find-k-closest-elements/
lists: [Interview Extras]
followup_of: []
related: ["0973 K Closest Points to Origin", "0035 Search Insert Position", "0215 Kth Largest Element in an Array"]
---

# 0658. Find K Closest Elements

## ⚡ 30-Second Summary
**Pattern:** The answer is a contiguous window; binary search where it starts
**Key insight:** The array is sorted, so the k closest values form a window `arr[i .. i+k−1]`. Compare the window starting at `mid` with the one starting at `mid + 1`: they differ only in `arr[mid]` (dropped) and `arr[mid + k]` (added). If `x − arr[mid] > arr[mid + k] − x`, the left end is worse, so move right. Otherwise stay left; on a tie, the smaller value wins.
**Go-to:** Binary search on the window start, O(log(n − k) + k) time, O(1) extra space

## Problem
Given a sorted array, an integer k and a target x, return the k values closest to x, in ascending order. On equal distance, the smaller value counts as closer. [LeetCode](https://leetcode.com/problems/find-k-closest-elements/)

**Examples:**
```
Input:  arr = [1,2,3,4,5], k = 4, x = 3
Output: [1,2,3,4]
Why:    1 and 5 are both 2 away from 3; the tie goes to the smaller value, 1.

Input:  arr = [1,1,2,3,4,5], k = 4, x = -1
Output: [1,1,2,3]
Why:    x is left of everything, so take the first four.
```

**Constraints:**
- 1 ≤ k ≤ n ≤ 10⁴; arr sorted ascending; |values|, |x| ≤ 10⁴.

## Hints
<details><summary>Hint 1</summary>
The array is sorted. What shape does the answer have inside it?
</details>
<details><summary>Hint 2</summary>
A contiguous window of length k. There are n − k + 1 possible starts. Can you compare two neighbouring starts cheaply?
</details>
<details><summary>Hint 3</summary>
Window at mid vs mid + 1 differ by arr[mid] vs arr[mid + k]. If x − arr[mid] > arr[mid + k] − x, set lo = mid + 1, else hi = mid. Search lo in [0, n − k].
</details>

## Clarifying Questions
- Sorted input? (Yes, ascending.)
- Tie rule? (Equal distance → the smaller value wins.)
- Can x be outside the array's range? (Yes.)

## Example Walkthrough
arr = [1,2,3,4,5], k = 4, x = 3: lo = 0, hi = 1. mid = 0: drop 1 (distance 2) vs add 5 (distance 2), a tie → keep left, hi = 0. Window [1,2,3,4].

## Approaches

### 1. Sort by Distance: O(n log n) time, O(n) space
Sort by (|v − x|, v), take k, sort them back.

### 2. Max-heap of Size k: O(n log k) time, O(k) space
Push (distance, value); pop the farthest (larger value on ties) when the size exceeds k. Works even if the array were unsorted.

### 3. Binary Search on the Window Start ⭐ Go-to: O(log(n − k) + k) time, O(1) extra space
Uses the sorted order directly.
**Why it's the go-to:** asymptotically best and only ~6 lines; the heap version is the fallback for unsorted input.

## Dry Run (Approach 3)
arr = [1,1,1,10,10,10], k = 1, x = 9.

| lo | hi | mid | x − arr[mid] | arr[mid+k] − x | move |
|----|----|-----|--------------|----------------|------|
| 0 | 5 | 2 | 8 | 1 | lo = 3 |
| 3 | 5 | 4 | −1 | 1 | hi = 4 |
| 3 | 4 | 3 | −1 | 1 | hi = 3 → **[10]** |

## Edge Case Check
- x left of everything → start 0. ✅
- x right of everything → start n − k. ✅
- k = n → the whole array. ✅
- Duplicates (example 2) → still a contiguous window. ✅

## ⚠️ Pitfalls
- **Using abs() in the comparison:** `|x − arr[mid]| > |arr[mid+k] − x|` fails when both values are on the same side of x (e.g. duplicates). Use the signed form.
- **Searching hi = n − 1:** mid + k goes out of range; the start is at most n − k.
- **Tie direction:** `>` (not `>=`) keeps ties on the left, giving the smaller values.

## 🎯 What the Interviewer Wants
- Spotting the window and binary searching its start.
- The heap approach as the general (unsorted) fallback.

## Follow-ups
- **k closest in 2-D, unsorted:** [LC 0973 K Closest Points to Origin](../04-0973-k-closest-points-to-origin/)
- **Where x would be inserted:** [LC 0035 Search Insert Position](../../05-binary-search/02-0035-search-insert-position/)
- **Heap of size k pattern:** [LC 0215 Kth Largest Element in an Array](../03-0215-kth-largest-element-in-an-array/)
