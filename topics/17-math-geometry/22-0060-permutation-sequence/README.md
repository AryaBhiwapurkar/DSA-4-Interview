---
number: 60
title: Permutation Sequence
difficulty: Hard
topic: Math & Geometry
pattern: Factorial number system: each block of (i-1)! permutations shares a first digit
link: https://leetcode.com/problems/permutation-sequence/
lists: [Interview Extras]
followup_of: ["0031 Next Permutation"]
related: ["0031 Next Permutation", "0046 Permutations", "0047 Permutations II"]
---

# 0060. Permutation Sequence

## ⚡ 30-Second Summary
**Pattern:** Factorial number system (counting blocks)
**Key insight:** In lexicographic order, the n! permutations of 1..n come in n blocks of (n−1)! that each start with the same digit. With a 0-based k, the first digit is the `k / (n−1)!`-th smallest unused digit; recurse on `k % (n−1)!` with one fewer digit. That builds the answer digit by digit without generating anything.
**Go-to:** Factorial digits, O(n²) time, O(n) space

## Problem
Return the k-th permutation (1-indexed, in lexicographic order) of the numbers 1..n, as a string. [LeetCode](https://leetcode.com/problems/permutation-sequence/)

**Examples:**
```
Input:  n = 3, k = 3
Output: "213"
Why:    The order is 123, 132, 213, ... so the third one is 213.

Input:  n = 4, k = 9
Output: "2314"
Why:    Each first digit owns 6 permutations; the 9th is the 3rd one starting with 2, which is 2314.

Input:  n = 3, k = 1
Output: "123"
Why:    The first permutation is the sorted one.
```

**Constraints:**
- 1 ≤ n ≤ 9; 1 ≤ k ≤ n!.

## Hints
<details><summary>Hint 1</summary>
How many permutations of 1..n start with the digit 1? With 2?
</details>
<details><summary>Hint 2</summary>
(n−1)! each, and they come in order of the first digit. So the first digit is decided by which block k falls into.
</details>
<details><summary>Hint 3</summary>
Use k − 1 (0-based). For i = n down to 1: idx = k / (i−1)!, take and remove the idx-th smallest unused digit, k %= (i−1)!.
</details>

## Clarifying Questions
- Is k 1-indexed? (Yes: convert to 0-based first.)
- Is k always valid? (Yes, 1 ≤ k ≤ n!.)
- Output as a string of digits? (Yes; n ≤ 9 so each number is one digit.)

## Example Walkthrough
n = 4, k = 9 → k = 8 (0-based). Unused [1,2,3,4]. 3! = 6: idx 8/6 = 1 → digit 2, k = 2. Unused [1,3,4], 2! = 2: idx 1 → 3, k = 0. Unused [1,4], 1! = 1: idx 0 → 1. Last: 4. Answer "2314".

## Approaches

### 1. Step Forward k − 1 Times: O(k · n) time, O(n) space
Start from "12…n" and apply Next Permutation k − 1 times. Up to 9! · 9 ≈ 3·10⁶ steps, which passes, but it doesn't scale.

### 2. Factorial Digits ⭐ Go-to: O(n²) time, O(n) space
Pick each digit by dividing k by the block size (i−1)!.
**Why it's the go-to:** direct, exact, and the n² comes only from removing digits from a list (n ≤ 9).

## Dry Run (Approach 2)
n = 3, k = 3 → k = 2.

| i | (i−1)! | idx = k / f | unused before | pick | k after |
|---|--------|-------------|---------------|------|---------|
| 3 | 2 | 1 | [1,2,3] | 2 | 0 |
| 2 | 1 | 0 | [1,3] | 1 | 0 |
| 1 | 1 | 0 | [3] | 3 | 0 |

Answer **"213"**.

## Edge Case Check
- k = 1 → sorted digits. ✅
- k = n! → digits in descending order. ✅
- n = 1 → "1". ✅

## ⚠️ Pitfalls
- **Forgetting k − 1:** with a 1-based k the block index is off by one at block boundaries.
- **Picking from the original list:** you must pick from the *unused* digits, removing each one after use.
- **Recomputing factorials inside the loop:** precompute them once (n ≤ 9, fits in `int`).

## 🎯 What the Interviewer Wants
- The counting argument (blocks of (n−1)!) instead of generating permutations.
- Clean 0-based indexing.

## Follow-ups
- **Just the next permutation:** [LC 0031 Next Permutation](../../01-arrays-hashing/31-0031-next-permutation/)
- **Generate all permutations:** [LC 0046 Permutations](../../10-backtracking/03-0046-permutations/)
- **With duplicate values:** [LC 0047 Permutations II](../../10-backtracking/10-0047-permutations-ii/)
