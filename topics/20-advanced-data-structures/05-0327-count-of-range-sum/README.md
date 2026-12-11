---
number: 327
title: Count of Range Sum
difficulty: Hard
topic: Advanced Data Structures
pattern: Prefix sums + merge-sort counting (or Fenwick over compressed prefixes)
link: https://leetcode.com/problems/count-of-range-sum/
lists: [Interview Extras]
followup_of: ["0493 Reverse Pairs"]
related: ["0493 Reverse Pairs", "0315 Count of Smaller Numbers After Self", "0560 Subarray Sum Equals K"]
---

# 0327. Count of Range Sum

## ⚡ 30-Second Summary
**Pattern:** Count pairs of prefix sums whose difference lies in a window
**Key insight:** With prefix sums P (P[0] = 0), subarray (i, j] has sum P[j] − P[i]. So the task is: count pairs i < j with `lower ≤ P[j] − P[i] ≤ upper`. In merge sort, both halves are sorted when you combine them, so for each P[i] on the left the valid P[j] on the right form one **contiguous** block, found with two pointers that only move forward.
**Go-to:** Merge sort on prefix sums, O(n log n) time, O(n) space

## Problem
Count the subarrays whose sum lies in the inclusive range [lower, upper]. [LeetCode](https://leetcode.com/problems/count-of-range-sum/)

**Examples:**
```
Input:  nums = [-2,5,-1], lower = -2, upper = 2
Output: 3
Why:    The subarrays [-2], [-1] and [-2,5,-1] (sum 2) are in range; the others (5, 3, 4) are not.

Input:  nums = [0], lower = 0, upper = 0
Output: 1
Why:    The single subarray [0] has sum 0.
```

**Constraints:**
- 1 ≤ n ≤ 10⁵, so O(n²) is too slow.
- Values are 32-bit, so prefix sums need 64-bit integers.

## Hints
<details><summary>Hint 1</summary>
Rewrite "subarray sum" with prefix sums. What are you counting now?
</details>
<details><summary>Hint 2</summary>
Pairs i < j with P[j] − P[i] in [lower, upper]. You've seen "count pairs with an order condition" before (0493, 0315). Which technique sorts while keeping "left of" information?
</details>
<details><summary>Hint 3</summary>
Merge sort P. When combining sorted halves, for each left P[i] keep two pointers into the right half: lo = first j with P[j] − P[i] ≥ lower, hi = first j with P[j] − P[i] > upper. Add hi − lo. Both pointers only move forward as P[i] grows.
</details>

## Clarifying Questions
- Inclusive bounds? (Yes.)
- Empty subarrays? (Not counted; i < j strictly.)
- Overflow? (Prefix sums can exceed 32 bits; use 64-bit.)

## Example Walkthrough
nums = [-2,5,-1] → P = [0,-2,3,2]. Pairs (i<j) with P[j] − P[i] in [-2, 2]: (0,1) −2 ✓, (0,2) 3 ✗, (0,3) 2 ✓, (1,2) 5 ✗, (1,3) 4 ✗, (2,3) −1 ✓ → 3.

## Approaches

### 1. Brute Force over Pairs: O(n²) time, O(n) space
Build P and test every pair.

### 2. Merge Sort Counting ⭐ Go-to: O(n log n) time, O(n) space
Count cross pairs with two forward-only pointers before merging the halves.
**Why it's the go-to:** same skeleton as 0493 Reverse Pairs; no coordinate compression needed.

### 3. Fenwick Tree over Compressed Prefixes: O(n log n) time, O(n) space
Process P left to right; for each P[j], count earlier P[i] in [P[j] − upper, P[j] − lower] with a BIT over the sorted distinct prefix values, then insert P[j].

## Dry Run (Approach 2)
Final merge of left = [-2, 0] (P[0], P[1] sorted) and right = [2, 3] (P[2], P[3] sorted), lower = -2, upper = 2. (Within-half pairs were counted earlier: left (0,−2) gives 1, right (3,2) gives 1.)

| left P[i] | lo: first P[j] − P[i] ≥ −2 | hi: first P[j] − P[i] > 2 | add |
|-----------|-------------------------|-------------------------|-----|
| −2 | j = 2 (2 − (−2) = 4 ≥ −2) | j = 2 (4 > 2) | 0 |
| 0 | j = 2 | j = 3 (3 > 2) | 1 |

Total 1 + 1 + 1 = **3**.

## Edge Case Check
- Single element → 1 or 0. ✅
- lower > all sums → 0. ✅
- Extreme 32-bit values → handled by 64-bit prefix sums. ✅

## ⚠️ Pitfalls
- **32-bit prefix sums:** overflow with values near ±2³¹; use `long long`.
- **Forgetting P[0] = 0:** subarrays starting at index 0 would be missed.
- **Resetting the two pointers per left element:** makes the merge O(n²); they must only advance.
- **Counting after merging:** count first, while left and right are still separate.

## 🎯 What the Interviewer Wants
- The prefix-sum reformulation into a pair-counting problem.
- Reusing the merge-sort counting template, with the monotone two-pointer argument.

## Follow-ups
- **Same template, condition a[i] > 2·a[j]:** [LC 0493 Reverse Pairs](../04-0493-reverse-pairs/)
- **Per-element counts with a BIT:** [LC 0315 Count of Smaller Numbers After Self](../03-0315-count-of-smaller-numbers-after-self/)
- **Exact sum instead of a range (hash map):** [LC 0560 Subarray Sum Equals K](../../01-arrays-hashing/35-0560-subarray-sum-equals-k/)
