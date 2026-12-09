---
number: 639
title: Decode Ways II
difficulty: Hard
topic: 1-D Dynamic Programming
pattern: Decode Ways DP with per-case multipliers for '*'
link: https://leetcode.com/problems/decode-ways-ii/
lists: [Interview Extras]
followup_of: ["0091 Decode Ways"]
related: ["0091 Decode Ways", "0070 Climbing Stairs", "0139 Word Break"]
---

# 0639. Decode Ways II

## ⚡ 30-Second Summary
**Pattern:** Same recurrence as Decode Ways, weighted by counts
**Key insight:** `dp[i] = one(s[i−1]) · dp[i−1] + two(s[i−2], s[i−1]) · dp[i−2]`, where `one(c)` = ways to read c as a single letter (`*` → 9, `0` → 0, else 1) and `two(a, b)` = ways to read "ab" as a letter from 10-26. The only new work is counting the `*` cases for `two`: `**` → 15, `*d` → 2 if d ≤ 6 else 1, `1*` → 9, `2*` → 6. Take everything mod 10⁹ + 7.
**Go-to:** Rolling DP with two variables, O(n) time, O(1) space

## Problem
A message of digits and `*` (the `*` can be any digit 1-9) is decoded with A = 1 … Z = 26. Return the number of ways to decode it, mod 10⁹ + 7. [LeetCode](https://leetcode.com/problems/decode-ways-ii/)

**Examples:**
```
Input:  s = "*"
Output: 9
Why:    "*" can be any of 1-9, each a single letter.

Input:  s = "1*"
Output: 18
Why:    9 ways as two single letters, plus 9 two-digit codes 11-19.

Input:  s = "2*"
Output: 15
Why:    9 ways as two single letters, plus 6 two-digit codes 21-26.
```

**Constraints:**
- 1 ≤ s.length ≤ 10⁵; characters are digits or '*'.
- Answer modulo 10⁹ + 7.

## Hints
<details><summary>Hint 1</summary>
Write down the Decode Ways (0091) recurrence. Which part changes when a character can stand for several digits?
</details>
<details><summary>Hint 2</summary>
The terms become multipliers: how many single letters can this char be, and how many 10-26 codes can this pair be?
</details>
<details><summary>Hint 3</summary>
one('*') = 9, one('0') = 0, else 1. two: "**" = 15 (11-19, 21-26); "*d" = 2 if d ≤ 6 else 1; "1*" = 9; "2*" = 6; other "x*" = 0; plain digits = 1 if 10 ≤ value ≤ 26. Roll two variables, mod after each step.
</details>

## Clarifying Questions
- Can `*` be 0? (No, only 1-9.)
- Leading zero or a lone "0"? (Contributes 0 ways for that reading.)
- Modulus? (10⁹ + 7.)

## Example Walkthrough
"1*": dp[0] = 1, dp[1] = one('1') = 1. dp[2] = one('*') · dp[1] + two('1','*') · dp[0] = 9 · 1 + 9 · 1 = 18.

## Approaches

### 1. Memoized Recursion on the Index: O(n) time, O(n) space
`ways(i) = one(s[i]) · ways(i+1) + two(s[i], s[i+1]) · ways(i+2)`, with `ways(n) = 1`. Recursion depth n = 10⁵ needs care (Python limit, or go bottom-up).

### 2. Rolling Two-variable DP ⭐ Go-to: O(n) time, O(1) space
Keep `prev2 = dp[i−2]`, `prev1 = dp[i−1]`.
**Why it's the go-to:** constant space, no recursion depth, and the case table is the whole trick.

## Dry Run (Approach 2)
s = "**".

| i | char | one | two (with previous) | dp[i] |
|---|------|-----|---------------------|-------|
| 0 | – | – | – | 1 |
| 1 | * | 9 | – | 9 |
| 2 | * | 9 | "**" = 15 | 9 · 9 + 15 · 1 = **96** |

## Edge Case Check
- "0" → 0. ✅
- "*0" → 2 (only "10" and "20"). ✅
- "*1" → 11 (9 single-letter pairs + "11" and "21"). ✅

## ⚠️ Pitfalls
- **"**" pair = 15, not 17:** `*` can't be 0, and 27-29 are too big (11-19 and 21-26).
- **Overflow in C++:** `9 · dp` fits in `long long`; mod after every step.
- **Forgetting `*d` with d ≥ 7:** only "1d" works → 1, not 2.
- **Python recursion on 10⁵ characters:** use the iterative version.

## 🎯 What the Interviewer Wants
- Reusing the Decode Ways recurrence and enumerating the `*` cases carefully.
- Correct modular arithmetic and O(1) space.

## Follow-ups
- **No wildcards:** [LC 0091 Decode Ways](../07-0091-decode-ways/)
- **The same two-term recurrence:** [LC 0070 Climbing Stairs](../01-0070-climbing-stairs/)
- **Segmentation with a dictionary instead of codes:** [LC 0139 Word Break](../13-0139-word-break/)
