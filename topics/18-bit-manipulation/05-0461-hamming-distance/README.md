---
number: 461
title: Hamming Distance
difficulty: Easy
topic: Bit Manipulation
pattern: popcount(x ^ y)
link: https://leetcode.com/problems/hamming-distance/
lists: [Interview Extras]
followup_of: ["0191 Number of 1 Bits"]
related: ["0191 Number of 1 Bits", "0477 Total Hamming Distance", "0338 Counting Bits"]
---

# 0461. Hamming Distance

## ⚡ 30-Second Summary
**Pattern:** XOR then count bits
**Key insight:** `x ^ y` has a 1 exactly where x and y differ, so the answer is the number of 1-bits in `x ^ y`. Count them with `n & (n − 1)` (Kernighan: one step per set bit) or a built-in popcount.
**Go-to:** popcount of x ^ y, O(number of differing bits) time, O(1) space

## Problem
Return the number of bit positions where the two non-negative integers x and y differ. [LeetCode](https://leetcode.com/problems/hamming-distance/)

**Examples:**
```
Input:  x = 1, y = 4
Output: 2
Why:    0001 vs 0100 differ at bits 0 and 2.

Input:  x = 3, y = 1
Output: 1
Why:    11 vs 01 differ only at bit 1.
```

**Constraints:**
- 0 ≤ x, y ≤ 2³¹ − 1.

## Hints
<details><summary>Hint 1</summary>
Which bitwise operator marks positions where two bits differ?
</details>
<details><summary>Hint 2</summary>
XOR. Now it's a known problem: count the 1-bits.
</details>
<details><summary>Hint 3</summary>
z = x ^ y; while z: z &= z − 1, count++.
</details>

## Clarifying Questions
- Non-negative inputs only? (Yes.)
- Built-in popcount allowed? (Usually; know the manual way too.)

## Example Walkthrough
x = 1, y = 4: z = 0101. z & (z − 1) = 0100 (count 1), then 0000 (count 2). Answer 2.

## Approaches

### 1. Compare Bit by Bit: O(32) time, O(1) space
For i in 0..31, add ((x >> i) & 1) != ((y >> i) & 1).

### 2. XOR + Kernighan Popcount ⭐ Go-to: O(k) time, O(1) space (k = differing bits)
**Why it's the go-to:** reuses 0191; the XOR step is the whole insight.

## Dry Run (Approach 2)
x = 3, y = 1 → z = 3 ^ 1 = 10₂.

| z | z & (z − 1) | count |
|---|-------------|-------|
| 10 | 00 | 1 |

Answer **1**.

## Edge Case Check
- x == y → 0. ✅
- 0 vs 2³¹ − 1 → 31. ✅

## ⚠️ Pitfalls
- **Using `&` or `|` instead of `^`:** counts shared or combined bits, not differences.
- **Python `while z: z >>= 1` on a negative z** never ends (sign extension keeps it at −1). Inputs here are non-negative, but variants with negatives need `z & 0xFFFFFFFF` first.

## 🎯 What the Interviewer Wants
- XOR → popcount in one line, plus the manual bit-count loop.

## Follow-ups
- **Bit counting basics:** [LC 0191 Number of 1 Bits](../03-0191-number-of-1-bits/)
- **Sum over all pairs:** [LC 0477 Total Hamming Distance](../13-0477-total-hamming-distance/)
- **Popcount of every number 0..n:** [LC 0338 Counting Bits](../06-0338-counting-bits/)
