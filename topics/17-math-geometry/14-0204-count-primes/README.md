---
number: 204
title: Count Primes
difficulty: Medium
topic: Math & Geometry
pattern: Sieve of Eratosthenes
link: https://leetcode.com/problems/count-primes/
lists: [Interview Extras]
followup_of: []
related: ["0263 Ugly Number", "0172 Factorial Trailing Zeroes", "0202 Happy Number"]
---

# 0204. Count Primes

## ⚡ 30-Second Summary
**Pattern:** Sieve of Eratosthenes
**Key insight:** Instead of testing each number, **cross out multiples**. For every prime p with p² < n, mark p², p² + p, ... as composite. Start at p² because smaller multiples k·p (k < p) were already crossed out by k's prime factors. Whatever stays unmarked in [2, n) is prime.
**Go-to:** Sieve, O(n log log n) time, O(n) space

## Problem
Return how many prime numbers are strictly less than n. [LeetCode](https://leetcode.com/problems/count-primes/)

**Examples:**
```
Input:  n = 10
Output: 4
Why:    2, 3, 5, 7.

Input:  n = 0
Output: 0
Why:    No numbers below 0 are prime.

Input:  n = 1
Output: 0
Why:    1 is not prime.
```

**Constraints:**
- 0 ≤ n ≤ 5 · 10⁶, so O(n √n) trial division is too slow.

## Hints
<details><summary>Hint 1</summary>
Testing each number up to √x works but repeats a lot of work. Can you reuse knowledge about small primes?
</details>
<details><summary>Hint 2</summary>
Every multiple of a prime (other than itself) is composite. Mark them in an array.
</details>
<details><summary>Hint 3</summary>
isPrime[0..n-1] = true except 0, 1. For p from 2 while p·p < n: if isPrime[p], mark p·p, p·p+p, ... < n false. Count the trues.
</details>

## Clarifying Questions
- Strictly less than n? (Yes; n itself isn't counted.)
- n = 0, 1, 2? (All give 0.)

## Example Walkthrough
n = 10: p = 2 marks 4, 6, 8; p = 3 marks 9; p = 4 skipped (4·4 = 16 ≥ 10 ends the loop anyway). Left: 2, 3, 5, 7 → 4.

## Approaches

### 1. Trial Division up to √x: O(n √n) time, O(1) space
For each x < n, try divisors 2..√x. Fine for small n, too slow at 5 · 10⁶.

### 2. Sieve of Eratosthenes ⭐ Go-to: O(n log log n) time, O(n) space
Cross out multiples starting at p².
**Why it's the go-to:** near-linear and a few lines; the expected answer.

## Dry Run (Approach 2)
n = 20.

| p | isPrime[p]? | marks (from p²) |
|---|-------------|-----------------|
| 2 | yes | 4 6 8 10 12 14 16 18 |
| 3 | yes | 9 12 15 18 |
| 4 | no | – |
| 5 | 25 ≥ 20 → stop | – |

Unmarked: 2 3 5 7 11 13 17 19 → **8**.

## Edge Case Check
- n ≤ 2 → 0 (no array indexing past bounds). ✅
- n = 3 → 1 (just 2). ✅
- Large n → `p * p` must not overflow (fine as long long, or loop `p <= n / p`). ✅

## ⚠️ Pitfalls
- **Counting n itself:** the range is [2, n).
- **Allocating `n` slots when n < 2** and writing isPrime[1]: guard small n first.
- **Starting marks at 2p:** correct but slower; p² is the standard optimisation.
- **C++ `vector<bool>`** is bit-packed (compact but slower); `vector<char>` is a common alternative.

## 🎯 What the Interviewer Wants
- Knowing the sieve and why marking starts at p².
- The complexity O(n log log n).

## Follow-ups
- **Prime factor checks:** LC 0263 Ugly Number (not added yet)
- **Counting factor occurrences:** [LC 0172 Factorial Trailing Zeroes](../13-0172-factorial-trailing-zeroes/)
- **Primes in a range [L, R] with huge R:** segmented sieve (mark using primes up to √R).
