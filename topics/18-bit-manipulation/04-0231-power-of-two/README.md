---
number: 231
title: Power of Two
difficulty: Easy
topic: Bit Manipulation
pattern: n > 0 and n & (n-1) == 0
link: https://leetcode.com/problems/power-of-two/
lists: [Interview Extras]
followup_of: []
related: ["0191 Number of 1 Bits", "0326 Power of Three", "0342 Power of Four"]
---

# 0231. Power of Two

## ⚡ 30-Second Summary
**Pattern:** Single set bit test
**Key insight:** A power of two has exactly **one** 1-bit. `n & (n − 1)` clears the lowest 1-bit, so it's 0 exactly when n had a single 1-bit. Add `n > 0` to reject 0 and negatives (INT_MIN also has one set bit but is negative).
**Go-to:** `n > 0 && (n & (n − 1)) == 0`, O(1) time, O(1) space

## Problem
Return whether the integer n equals 2ˣ for some integer x ≥ 0. [LeetCode](https://leetcode.com/problems/power-of-two/)

**Examples:**
```
Input:  n = 1
Output: true
Why:    2⁰ = 1.

Input:  n = 16
Output: true
Why:    2⁴ = 16.

Input:  n = 3
Output: false
Why:    Binary 11 has two 1-bits.
```

**Constraints:**
- −2³¹ ≤ n ≤ 2³¹ − 1. Follow-up: no loops or recursion.

## Hints
<details><summary>Hint 1</summary>
What do powers of two look like in binary?
</details>
<details><summary>Hint 2</summary>
A single 1 followed by zeros. Which bit trick removes the lowest 1?
</details>
<details><summary>Hint 3</summary>
n & (n − 1) == 0 means at most one 1-bit; also require n > 0.
</details>

## Clarifying Questions
- Negative inputs? (Possible; they're never powers of two.)
- Is 1 a power of two? (Yes, 2⁰.)

## Example Walkthrough
16 = 10000, 15 = 01111 → AND = 0 → true. 12 = 1100, 11 = 1011 → AND = 1000 ≠ 0 → false.

## Approaches

### 1. Divide by 2 While Even: O(log n) time, O(1) space
Keep halving while n is even; it's a power of two iff you end at 1 (and n started > 0).

### 2. n & (n − 1) ⭐ Go-to: O(1) time, O(1) space
**Why it's the go-to:** one expression, answers the no-loop follow-up. (Alternative: `n > 0 && (n & −n) == n`.)

## Dry Run (Approach 2)

| n | binary | n − 1 | n & (n − 1) | n > 0 | result |
|---|--------|-------|-------------|-------|--------|
| 1 | 1 | 0 | 0 | yes | **true** |
| 6 | 110 | 101 | 100 | yes | **false** |
| 0 | 0 | −1 | 0 | no | **false** |
| −2³¹ | 1000…0 | (not evaluated) | – | no | **false** |

## Edge Case Check
- 0 → false. ✅
- INT_MIN → false (the n > 0 check short-circuits before n − 1 overflows). ✅
- 2³⁰ → true. ✅

## ⚠️ Pitfalls
- **Missing `n > 0`:** 0 passes the AND test, and INT_MIN has a single set bit.
- **C++ operator precedence:** `n & n - 1 == 0` parses as `n & ((n - 1) == 0)`; parenthesise.
- **Floating-point `log2(n)` checks:** rounding errors on large n.

## 🎯 What the Interviewer Wants
- The n & (n − 1) trick and why it works.
- Handling 0 and negatives.

## Follow-ups
- **Count all 1-bits with the same trick:** [LC 0191 Number of 1 Bits](../03-0191-number-of-1-bits/)
- **Power of Three (largest power 3¹⁹ % n == 0):** LC 0326 Power of Three (not added yet)
- **Power of Four (single bit at an even position, mask 0x55555555):** LC 0342 Power of Four (not added yet)
