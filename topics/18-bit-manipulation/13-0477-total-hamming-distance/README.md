---
number: 477
title: Total Hamming Distance
difficulty: Medium
topic: Bit Manipulation
pattern: Per-bit contribution: ones × zeros
link: https://leetcode.com/problems/total-hamming-distance/
lists: [Interview Extras]
followup_of: ["0461 Hamming Distance"]
related: ["0461 Hamming Distance", "0191 Number of 1 Bits", "0137 Single Number II"]
---

# 0477. Total Hamming Distance

## ⚡ 30-Second Summary
**Pattern:** Count per bit position instead of per pair
**Key insight:** The total over all pairs splits by bit. At bit i, a pair contributes 1 exactly when one number has the bit and the other doesn't. If k numbers have bit i set, that's `k · (n − k)` pairs. Summing over 32 bits gives the answer in O(32n), with no pair loop.
**Go-to:** Per-bit ones × zeros, O(32 n) time, O(1) space

## Problem
Return the sum of Hamming distances between all pairs of numbers in the array. [LeetCode](https://leetcode.com/problems/total-hamming-distance/)

**Examples:**
```
Input:  nums = [4,14,2]
Output: 6
Why:    d(4,14) = 2, d(4,2) = 2, d(14,2) = 2.

Input:  nums = [4,14,4]
Output: 4
Why:    d(4,14) = 2 twice, d(4,4) = 0.
```

**Constraints:**
- 1 ≤ n ≤ 10⁴; 0 ≤ nums[i] ≤ 10⁹; answer fits in 32-bit.

## Hints
<details><summary>Hint 1</summary>
All pairs is O(n²) = 10⁸ popcounts. Can you count per bit instead of per pair?
</details>
<details><summary>Hint 2</summary>
At one bit position, which pairs differ?
</details>
<details><summary>Hint 3</summary>
Those with one 1 and one 0: ones × zeros. Sum k · (n − k) over bits 0..31 (30 is enough for ≤ 10⁹).
</details>

## Clarifying Questions
- Unordered pairs (each once)? (Yes.)
- Value range? (Up to 10⁹, so 30 bits matter.)

## Example Walkthrough
[4,14,2] = 0100, 1110, 0010.
- Bit 0: k = 0 → 0.
- Bit 1: k = 2 → 2 · 1 = 2.
- Bit 2: k = 2 → 2.
- Bit 3: k = 1 → 1 · 2 = 2.

Total 6.

## Approaches

### 1. All Pairs + Popcount: O(n² · 32) time, O(1) space
Sum popcount(a ^ b) for every pair. Too slow at n = 10⁴ in Python, borderline in C++.

### 2. Per-bit Ones × Zeros ⭐ Go-to: O(32 n) time, O(1) space
**Why it's the go-to:** linear, and the "contribution per bit" idea applies to many pair-sum problems.

## Dry Run (Approach 2)
nums = [4,14,4] = 0100, 1110, 0100, n = 3.

| bit | ones k | k · (n − k) | running |
|-----|--------|-------------|---------|
| 0 | 0 | 0 | 0 |
| 1 | 1 | 2 | 2 |
| 2 | 3 | 0 | 2 |
| 3 | 1 | 2 | **4** |

## Edge Case Check
- n = 1 → 0. ✅
- All equal → every bit has k = 0 or n → 0. ✅
- Bits above 30 are 0 for valid input → contribute 0. ✅

## ⚠️ Pitfalls
- **k · (n − k) in 32-bit:** fine here (≤ 2.5 · 10⁷ per bit), but use long long in variants with larger n.
- **Counting ordered pairs** (doubling the answer).
- **Pair loop with n = 10⁴:** TLE in Python.

## 🎯 What the Interviewer Wants
- Switching from pairs to per-bit contribution.
- The k · (n − k) formula.

## Follow-ups
- **One pair:** [LC 0461 Hamming Distance](../05-0461-hamming-distance/)
- **Per-bit counting mod 3:** [LC 0137 Single Number II](../12-0137-single-number-ii/)
- **Sum of XOR / AND over all pairs:** same per-bit decomposition.
