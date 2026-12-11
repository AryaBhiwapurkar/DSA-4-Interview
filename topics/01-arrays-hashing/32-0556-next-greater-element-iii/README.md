---
number: 556
title: Next Greater Element III
difficulty: Medium
topic: Arrays & Hashing
pattern: Next permutation on the digits + 32-bit check
link: https://leetcode.com/problems/next-greater-element-iii/
lists: [Interview Extras]
followup_of: ["0031 Next Permutation"]
related: ["0031 Next Permutation", "0496 Next Greater Element I", "0503 Next Greater Element II"]
---

# 0556. Next Greater Element III

## ⚡ 30-Second Summary
**Pattern:** Next permutation, applied to the digits of n
**Key insight:** The answer is the next lexicographic permutation of n's digits. From the right, find the first digit smaller than its right neighbour (the pivot). Swap it with the smallest digit to its right that's still bigger, then reverse the suffix so it's as small as possible. If there's no pivot, or the result exceeds 2³¹ − 1, return −1.
**Go-to:** Next permutation on digits, O(d) time, O(d) space (d ≤ 10 digits)

## Problem
Given a positive 32-bit integer n, return the smallest integer that uses exactly the same digits and is greater than n. Return −1 if none exists or if it doesn't fit in a signed 32-bit integer. [LeetCode](https://leetcode.com/problems/next-greater-element-iii/)

**Examples:**
```
Input:  n = 12
Output: 21
Why:    Swapping the two digits is the only bigger arrangement.

Input:  n = 21
Output: -1
Why:    Digits already in descending order: nothing bigger exists.
```

**Constraints:**
- 1 ≤ n ≤ 2³¹ − 1, so at most 10 digits.
- The answer must also fit in 2³¹ − 1.

## Hints
<details><summary>Hint 1</summary>
Have you seen "next permutation" before? This is the same question in disguise.
</details>
<details><summary>Hint 2</summary>
Scan from the right: as long as digits keep increasing (read right to left), that suffix is already at its maximum. Where does it stop?
</details>
<details><summary>Hint 3</summary>
Pivot = first i from the right with d[i] < d[i+1]. Swap d[i] with the rightmost digit greater than it, reverse everything after i, then convert and check it against INT_MAX.
</details>

## Clarifying Questions
- Is n always positive? (Yes.)
- What if the next permutation overflows 32 bits? (Return −1.)
- Repeated digits? (Fine; use strict comparisons so equal digits are skipped.)

## Example Walkthrough
n = 230241 → digits 2 3 0 2 4 1. From the right: 1 < 4 (keep going), 4 > 2 → pivot is the 2 at index 3. The rightmost digit bigger than 2 is 4 → swap: 2 3 0 4 2 1. Reverse the suffix after index 3 ([2,1] → [1,2]) → 230412.

## Approaches

### 1. Try Every Change Point: O(d³ log d) time, O(d) space
The answer first differs from n at some index i, where it has a bigger digit d[j] (j > i), followed by the remaining digits in ascending order. Build that candidate for every pair (i, j) and keep the smallest one that fits in 32 bits. Brute force over choices, but d ≤ 10 keeps it tiny.

### 2. Next Permutation on Digits ⭐ Go-to: O(d) time, O(d) space
Pivot, swap with the rightmost bigger digit, reverse the suffix, check overflow.
**Why it's the go-to:** the standard 0031 algorithm; the only new part is the overflow check.

## Dry Run (Approach 2)
n = 2147483486 (the overflow trap).

| step | digits | note |
|------|--------|------|
| start | 2 1 4 7 4 8 3 4 8 6 | |
| pivot | index 7 (4 < 8) | suffix 8 6 is descending |
| swap with rightmost bigger (6) | 2 1 4 7 4 8 3 6 8 4 | |
| reverse suffix | 2 1 4 7 4 8 3 6 4 8 | 2147483648 |
| check | 2147483648 > 2147483647 | **−1** |

## Edge Case Check
- Single digit → −1. ✅
- All digits equal (e.g. 1111) → −1. ✅
- Result just above INT_MAX → −1. ✅

## ⚠️ Pitfalls
- **C++ overflow:** build the result in `long long` (or compare strings) before checking against `INT_MAX`.
- **`<` vs `<=` in the scans:** with repeated digits, use strict comparisons, or the pivot lands on equal digits.
- **Sorting the suffix instead of reversing:** correct but O(d log d); after the swap the suffix is still descending, so a reverse suffices.

## 🎯 What the Interviewer Wants
- Recognising next permutation in a number problem.
- Remembering the 32-bit bound.

## Follow-ups
- **The same on an array:** [LC 0031 Next Permutation](../31-0031-next-permutation/)
- **"Next greater" for each element instead (monotonic stack):** [LC 0496 Next Greater Element I](../../04-stack/03-0496-next-greater-element-i/), [LC 0503 Next Greater Element II](../../04-stack/12-0503-next-greater-element-ii/)
- **The k-th permutation directly:** [LC 0060 Permutation Sequence](../../17-math-geometry/22-0060-permutation-sequence/)
