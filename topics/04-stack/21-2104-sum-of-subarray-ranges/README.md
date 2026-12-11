---
number: 2104
title: Sum of Subarray Ranges
difficulty: Medium
topic: Stack
pattern: Contribution counting with monotonic stacks (sum of max − sum of min)
link: https://leetcode.com/problems/sum-of-subarray-ranges/
lists: [Interview Extras]
followup_of: ["0907 Sum of Subarray Minimums"]
related: ["0907 Sum of Subarray Minimums", "0084 Largest Rectangle in Histogram", "0828 Count Unique Characters of All Substrings of a Given String"]
---

# 2104. Sum of Subarray Ranges

## ⚡ 30-Second Summary
**Pattern:** Contribution counting (0907 run twice)
**Key insight:** Σ(max − min) over all subarrays = Σ max − Σ min, and the two sums split. Each is 0907: element i is the minimum of `left × right` subarrays, where left/right are the distances to the previous/next smaller element (strict on one side so ties count once). The sum of maxima is the sum of minima on the negated array.
**Go-to:** Two monotonic-stack passes, O(n) time, O(n) space

## Problem
The range of a subarray is its largest element minus its smallest. Return the sum of the ranges of all non-empty contiguous subarrays. [LeetCode](https://leetcode.com/problems/sum-of-subarray-ranges/)

**Examples:**
```
Input:  nums = [1,2,3]
Output: 4
Why:    Ranges: three singles give 0, [1,2] and [2,3] give 1 each, [1,2,3] gives 2.

Input:  nums = [1,3,3]
Output: 4
Why:    [1,3] → 2, [3,3] → 0, [1,3,3] → 2; singles are 0.

Input:  nums = [4,-2,-3,4,1]
Output: 59
Why:    Adding (max − min) over all 15 subarrays gives 59.
```

**Constraints:**
- 1 ≤ n ≤ 1000, so O(n²) passes; the follow-up asks for O(n).
- −10⁹ ≤ nums[i] ≤ 10⁹: sums need 64-bit.

## Hints
<details><summary>Hint 1</summary>
O(n²) is easy: fix the start, extend the end, keep running min and max. Can you split the sum to reuse a known problem?
</details>
<details><summary>Hint 2</summary>
Σ(max − min) = Σ max − Σ min. Σ min over all subarrays is LC 907. How many subarrays is nums[i] the minimum of?
</details>
<details><summary>Hint 3</summary>
With a monotonic stack, find for each i the distance to the previous smaller (left) and next smaller-or-equal (right); it contributes nums[i]·left·right. For Σ max, run the same code on the negated array and negate the result.
</details>

## Clarifying Questions
- Subarrays contiguous and non-empty? (Yes.)
- Negative values? (Yes; that's why 64-bit and why negation works cleanly.)
- Duplicates? (Yes; use strict on one side, non-strict on the other.)

## Example Walkthrough
[1,2,3]: Σ min = 1+2+3 + 1+2 + 1 = 10. Σ max = 1+2+3 + 2+3 + 3 = 14. Answer 14 − 10 = **4**.

## Approaches

### 1. Running Min/Max per Start: O(n²) time, O(1) space
For each start i, extend j and update the current min and max, adding max − min each time.

### 2. Monotonic-Stack Contribution ⭐ Go-to: O(n) time, O(n) space
`sumMin(a)` as in 0907 (pop with a sentinel at the end); answer = −sumMin(−a) − sumMin(a).
**Why it's the go-to:** it answers the O(n) follow-up by reusing one well-known routine twice.

## Dry Run (Approach 2, the Σ min pass)
nums = [1,3,3]; pop while top ≥ current (sentinel −∞ at i = 3).

| i | value | pops (j: left × right × a[j]) | stack after |
|---|-------|-------------------------------|-------------|
| 0 | 1 | – | [0] |
| 1 | 3 | – | [0,1] |
| 2 | 3 | j=1: (1−0)·(2−1)·3 = 3 | [0,2] |
| 3 | −∞ | j=2: (2−0)·(3−2)·3 = 6; j=0: (0+1)·(3−0)·1 = 3 | [] |

Σ min = 12. The Σ max pass on [−1,−3,−3] gives −16, so Σ max = 16. Answer 16 − 12 = **4**.

## Edge Case Check
- Single element → 0. ✅
- All equal → every range is 0; the strict/non-strict split avoids double counting. ✅
- Large magnitudes → 64-bit sums (up to ~5·10¹⁴). ✅

## ⚠️ Pitfalls
- **Strict on both sides:** duplicates get counted twice (or zero times).
- **C++ int overflow:** use `long long` for the products and totals.
- **Negating INT_MIN** would overflow in C++ if values could reach −2³¹; here |values| ≤ 10⁹, so it's safe.

## 🎯 What the Interviewer Wants
- The split Σ max − Σ min and the link to 0907.
- Correct tie handling in the contribution formula.
- O(n²) first if unsure, then the O(n) improvement.

## Follow-ups
- **Just the minimums (the base problem):** [LC 0907 Sum of Subarray Minimums](../20-0907-sum-of-subarray-minimums/)
- **Same previous/next-smaller boundaries:** [LC 0084 Largest Rectangle in Histogram](../23-0084-largest-rectangle-in-histogram/)
- **Contribution counting on characters:** LC 0828 Count Unique Characters of All Substrings of a Given String (not added yet)
