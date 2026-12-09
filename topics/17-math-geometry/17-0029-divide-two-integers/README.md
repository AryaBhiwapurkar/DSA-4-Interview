---
number: 29
title: Divide Two Integers
difficulty: Medium
topic: Math & Geometry
pattern: Subtract shifted divisors, high bit to low bit
link: https://leetcode.com/problems/divide-two-integers/
lists: [Interview Extras]
followup_of: []
related: ["0050 Pow(x, n)", "0371 Sum of Two Integers", "0007 Reverse Integer"]
---

# 0029. Divide Two Integers

## ⚡ 30-Second Summary
**Pattern:** Long division in binary
**Key insight:** Repeated subtraction is O(quotient), up to 2³¹ steps. Instead, subtract `divisor << i` whenever it fits, for i from 31 down to 0, and add `1 << i` to the quotient. That builds the quotient bit by bit in 32 steps. Handle the one overflow case (`INT_MIN / -1`) first, and work with absolute values in a 64-bit type.
**Go-to:** Bit-shift long division, O(32) time, O(1) space

## Problem
Divide two 32-bit integers without using multiplication, division or mod. Truncate toward zero, and clamp the result to the 32-bit signed range. [LeetCode](https://leetcode.com/problems/divide-two-integers/)

**Examples:**
```
Input:  dividend = 10, divisor = 3
Output: 3
Why:    10 / 3 = 3.33..., truncated to 3.

Input:  dividend = 7, divisor = -3
Output: -2
Why:    -2.33... truncates toward zero to -2 (not -3).
```

**Constraints:**
- Both in [−2³¹, 2³¹ − 1]; divisor ≠ 0.
- Result above 2³¹ − 1 must be returned as 2³¹ − 1 (only `−2³¹ / −1` hits this).

## Hints
<details><summary>Hint 1</summary>
Subtracting the divisor once per step is too slow for 2³¹ / 1. How can you subtract bigger chunks?
</details>
<details><summary>Hint 2</summary>
Doubling the divisor (shift left) lets you remove divisor · 2ᵏ at once, adding 2ᵏ to the answer.
</details>
<details><summary>Hint 3</summary>
Work on |dividend| and |divisor| (64-bit). For i = 31 down to 0: if (a >> i) ≥ b, then a −= b << i and q += 1 << i. Fix the sign at the end; special-case INT_MIN / −1.
</details>

## Clarifying Questions
- Truncate toward zero or floor? (Toward zero.)
- Can I use 64-bit integers? (Usually accepted; mention the negative-space trick if not.)
- Overflow behaviour? (Clamp to INT_MAX.)

## Example Walkthrough
10 / 3: i = 1: 10 >> 1 = 5 ≥ 3 → a = 10 − 6 = 4, q = 2. i = 0: 4 ≥ 3 → a = 1, q = 3. Answer 3.

## Approaches

### 1. Exponential Search (Doubling) Subtraction: O(log² n) time, O(1) space
While a ≥ b: double t = b (and m = 1) until 2t > a, then subtract t and add m. Each outer step at least halves a.

### 2. Bit-shift Long Division ⭐ Go-to: O(32) time, O(1) space
Try every shift from high to low once.
**Why it's the go-to:** fixed 32 iterations, and it mirrors long division.

## Dry Run (Approach 2)
dividend = 7, divisor = −3 → a = 7, b = 3, negative result.

| i | a >> i | ≥ 3? | a after | q |
|---|--------|------|---------|---|
| 31..2 | 0–1 | no | 7 | 0 |
| 1 | 3 | yes | 7 − 6 = 1 | 2 |
| 0 | 1 | no | 1 | 2 |

Sign negative → **−2**.

## Edge Case Check
- INT_MIN / −1 → clamp to INT_MAX. ✅
- INT_MIN / 1 → INT_MIN (|INT_MIN| fits in 64-bit). ✅
- |dividend| < |divisor| → 0. ✅

## ⚠️ Pitfalls
- **`abs(INT_MIN)` in 32-bit C++ is undefined:** cast to `long long` first (or work in negatives).
- **Checking `(b << i) <= a`:** the shift can overflow; compare `(a >> i) >= b` instead.
- **Python `//` floors:** −7 // 3 is −3; truncation toward zero needs the sign handled separately.
- **Forgetting the clamp** for −2³¹ / −1.

## 🎯 What the Interviewer Wants
- An O(log n) method, not repeated subtraction.
- Careful overflow handling and truncation sign.

## Follow-ups
- **Exponentiation by squaring (same doubling idea):** [LC 0050 Pow(x, n)](../14-0050-powx-n/)
- **Add without +:** [LC 0371 Sum of Two Integers](../../18-bit-manipulation/10-0371-sum-of-two-integers/)
- **32-bit overflow checks:** [LC 0007 Reverse Integer](../../18-bit-manipulation/09-0007-reverse-integer/)
