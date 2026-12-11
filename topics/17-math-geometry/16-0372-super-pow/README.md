---
number: 372
title: Super Pow
difficulty: Medium
topic: Math & Geometry
pattern: Modular exponentiation, one exponent digit at a time
link: https://leetcode.com/problems/super-pow/
lists: [Interview Extras]
followup_of: ["0050 Pow(x, n)"]
related: ["0050 Pow(x, n)", "0043 Multiply Strings"]
---

# 0372. Super Pow

## ⚡ 30-Second Summary
**Pattern:** Horner's rule on the exponent + fast modular power
**Key insight:** The exponent is a huge decimal number given as digits. If the prefix so far is e and the next digit is d, then a^(10e + d) = (a^e)^10 · a^d. So keep `res = a^prefix mod 1337` and update `res = pow(res, 10) · pow(a, d) mod 1337` for each digit. Every power is tiny (≤ 10), and reducing mod 1337 after each multiply keeps numbers small.
**Go-to:** Left-to-right digits (Horner), O(len(b)) time, O(1) space

## Problem
Compute a^b mod 1337, where a is a positive integer and b is an extremely large positive integer given as an array of decimal digits. [LeetCode](https://leetcode.com/problems/super-pow/)

**Examples:**
```
Input:  a = 2, b = [3]
Output: 8
Why:    2³ = 8.

Input:  a = 2, b = [1,0]
Output: 1024
Why:    2¹⁰ = 1024, still below 1337.

Input:  a = 1, b = [4,3,3,8,5,2]
Output: 1
Why:    1 to any power is 1.

Input:  a = 2147483647, b = [2,0,0]
Output: 1198
Why:    a mod 1337 = 932, and 932²⁰⁰ mod 1337 works out to 1198.
```

**Constraints:**
- 1 ≤ a ≤ 2³¹ − 1; b has up to 2000 digits, no leading zeros.

## Hints
<details><summary>Hint 1</summary>
You can't build b as an integer. How does a^(10e + d) split into smaller powers?
</details>
<details><summary>Hint 2</summary>
a^(10e + d) = (a^e)^10 · a^d. Process b's digits left to right, carrying a^prefix.
</details>
<details><summary>Hint 3</summary>
res = 1; for each digit d: res = pow(res, 10) · pow(a, d) mod 1337, with a reduced mod 1337 first and a small powmod helper.
</details>

## Clarifying Questions
- Is the modulus always 1337? (Yes.)
- Can a be larger than 1337? (Yes; reduce it first.)
- b's digits most significant first? (Yes.)

## Example Walkthrough
a = 2, b = [1,0]: res = 1. Digit 1: res = 1¹⁰ · 2¹ = 2. Digit 0: res = 2¹⁰ · 2⁰ = 1024. Answer 1024.

## Approaches

### 1. Right-to-left Digits: O(len(b)) time, O(1) space
Process digits from the least significant: res ·= base^d, then base = base^10. base holds a^(10^k).

### 2. Left-to-right Digits (Horner) ⭐ Go-to: O(len(b)) time, O(1) space
res = res^10 · a^d per digit.
**Why it's the go-to:** reads the array in natural order and the identity is easy to state. (A number-theory alternative reduces b mod φ(1337) = 1140, but needs care when gcd(a, 1337) ≠ 1.)

## Dry Run (Approach 2)
a = 2, b = [1,1] (2¹¹ = 2048).

| digit | res¹⁰ mod 1337 | 2^d | res after (mod 1337) |
|-------|----------------|-----|----------------------|
| 1 | 1¹⁰ = 1 | 2 | 2 |
| 1 | 2¹⁰ = 1024 | 2 | 2048 → **711** |

Check: 2048 − 1337 = 711. ✅

## Edge Case Check
- a multiple of 1337 → 0. ✅
- a = 1 → 1. ✅
- Huge a → reduce first so products fit (1336² < 2³¹). ✅

## ⚠️ Pitfalls
- **Not reducing a mod 1337 first:** a · a overflows 32-bit in C++ for large a.
- **Converting b to an integer:** impossible for 2000 digits (Python could, but it's slow and misses the point).
- **Applying Euler's theorem blindly:** a^(b mod 1140) is wrong when a shares a factor with 1337 (7 or 191) and b mod 1140 = 0.

## 🎯 What the Interviewer Wants
- The exponent-splitting identity and modular reduction at every step.
- A correct fast-power helper.

## Follow-ups
- **Fast power with a normal exponent:** [LC 0050 Pow(x, n)](../15-0050-powx-n/)
- **Arithmetic on digit arrays:** [LC 0043 Multiply Strings](../17-0043-multiply-strings/)
