---
number: 633
title: Sum of Square Numbers
difficulty: Medium
topic: Two Pointers
pattern: Converging pointers over 0..√c
link: https://leetcode.com/problems/sum-of-square-numbers/
lists: [Interview Extras]
followup_of: ["0167 Two Sum II - Input Array Is Sorted"]
related: ["0167 Two Sum II - Input Array Is Sorted", "0367 Valid Perfect Square", "0279 Perfect Squares"]
---

# 0633. Sum of Square Numbers

## ⚡ 30-Second Summary
**Pattern:** Two Sum II on the implicit sorted list of squares 0², 1², …, ⌊√c⌋²
**Key insight:** Put `a = 0` and `b = ⌊√c⌋`. If `a² + b² < c`, only growing a helps; if it's `> c`, only shrinking b helps. Each step discards one candidate, so the pointers meet after O(√c) steps.
**Go-to:** Two pointers, O(√c) time, O(1) space

## Problem
Given a non-negative integer c, decide whether two integers a and b exist with a² + b² = c. [LeetCode](https://leetcode.com/problems/sum-of-square-numbers/)

**Examples:**
```
Input:  c = 5
Output: true
Why:    1² + 2² = 5.

Input:  c = 3
Output: false
Why:    The only squares ≤ 3 are 0 and 1, and no two of them add to 3.
```

**Constraints:**
- 0 ≤ c ≤ 2³¹ − 1 (a² + b² overflows a 32-bit int).
- a and b may be equal and may be 0.

## Hints
<details><summary>Hint 1</summary>
Which values of a and b are even worth trying?
</details>
<details><summary>Hint 2</summary>
Both lie in 0..⌊√c⌋, and their squares form a sorted list. Does that remind you of a classic pair-sum problem?
</details>
<details><summary>Hint 3</summary>
Start a at 0 and b at ⌊√c⌋. Too small → a++. Too big → b--. Equal → true. Stop when a passes b.
</details>

## Clarifying Questions
- Can a or b be 0? (Yes: c = 4 is 0² + 2².)
- Can a equal b? (Yes: c = 2 is 1² + 1².)
- How large is c? (Up to INT_MAX, so use 64-bit arithmetic for the sum.)

## Example Walkthrough
c = 5: a = 0, b = 2 → 0 + 4 = 4 < 5 → a = 1 → 1 + 4 = 5 → true.

## Approaches

### 1. Fix a, Check the Rest Is a Square: O(√c) time, O(1) space
For each a from 0 to ⌊√c⌋, compute r = c − a² and test whether ⌊√r⌋² == r with an integer square root.

### 2. Two Pointers ⭐ Go-to: O(√c) time, O(1) space
Converge a and b as in Two Sum II.
**Why it's the go-to:** no floating-point square roots in the loop, and it shows the sorted-pair pattern the interviewer is looking for. (Number theory gives a third way: c works iff every prime ≡ 3 mod 4 appears to an even power.)

## Dry Run (Approach 2)
c = 13 (answer: 2² + 3²).

| a | b | a² + b² | action |
|---|---|---------|--------|
| 0 | 3 | 9 | < 13 → a++ |
| 1 | 3 | 10 | < 13 → a++ |
| 2 | 3 | 13 | found → **true** |

## Edge Case Check
- c = 0 → 0² + 0² → true. ✅
- c = 2 → a = b = 1, so the loop must allow `a <= b`. ✅
- c = INT_MAX → sums near 2³¹ need `long long`; the answer is false. ✅

## ⚠️ Pitfalls
- **C++ overflow:** `a*a + b*b` with ints overflows near INT_MAX; use `long long`.
- **Loop condition `a < b`** misses c = 2 (a = b = 1); use `a <= b`.
- **Floating `sqrt`** can be off by one for big values; use `isqrt` in Python, and in C++ adjust `(long long)sqrt(c)` until its square fits.

## 🎯 What the Interviewer Wants
- Spotting the implicit sorted array and reusing Two Sum II.
- Careful bounds (`a <= b`) and overflow handling.

## Follow-ups
- **The original pair-sum on a sorted array:** [LC 0167 Two Sum II](../09-0167-two-sum-ii-input-array-is-sorted/)
- **Is c itself a square (binary search):** [LC 0367 Valid Perfect Square](../../05-binary-search/05-0367-valid-perfect-square/)
- **Fewest squares summing to n (DP):** [LC 0279 Perfect Squares](../../13-1d-dp/09-0279-perfect-squares/)
