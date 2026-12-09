---
number: 279
title: Perfect Squares
difficulty: Medium
topic: 1-D DP
pattern: Unbounded knapsack over square "coins"
link: https://leetcode.com/problems/perfect-squares/
lists: [Interview Extras]
followup_of: ["0322 Coin Change"]
related: ["0322 Coin Change", "0070 Climbing Stairs", "0204 Count Primes"]
---

# 0279. Perfect Squares

## ⚡ 30-Second Summary
**Pattern:** Coin Change with coins 1, 4, 9, 16, …
**Key insight:** The fewest squares summing to `i` is one square `j²` plus the best for `i − j²`: `dp[i] = 1 + min(dp[i − j²])`. That's exactly Coin Change (0322) with the squares ≤ n as coins. BFS over remainders gives the same answer level by level, and Lagrange's four-square theorem says the answer is always ≤ 4.
**Go-to:** Bottom-up DP, O(n√n) time, O(n) space

## Problem
Return the least number of perfect squares (1, 4, 9, …) that sum to `n`. [LeetCode](https://leetcode.com/problems/perfect-squares/)

**Examples:**
```
Input:  n = 12
Output: 3
Why:    4 + 4 + 4; no two squares make 12.

Input:  n = 13
Output: 2
Why:    4 + 9.
```

**Constraints:**
- 1 ≤ n ≤ 10⁴.

## Hints
<details><summary>Hint 1</summary>
If the last square you use is j², what's left to solve?
</details>
<details><summary>Hint 2</summary>
The same problem for n − j². Which classic problem has "pick any coin, unlimited times, fewest coins"?
</details>
<details><summary>Hint 3</summary>
dp[0] = 0; for i from 1 to n, dp[i] = 1 + min over all j with j² ≤ i of dp[i − j²].
</details>

## Clarifying Questions
- Can a square be reused? (Yes, unlimited.)
- Does 1 count as a square? (Yes, so an answer always exists.)
- Range of n? (Up to 10⁴, so O(n√n) ≈ 10⁶ is fine.)

## Example Walkthrough
n = 12: dp[12] = 1 + min(dp[11], dp[8], dp[3]). dp[8] = 2 (4 + 4), dp[11] = 3 (9 + 1 + 1), dp[3] = 3 (1 + 1 + 1). Min is 2 → dp[12] = 3.

## Approaches

### 1. BFS over Remainders: O(n√n) time, O(n) space
Start at n; each level subtracts any square. The first level that reaches 0 is the answer. Same bound, but with a queue and visited set.

### 2. Bottom-up DP ⭐ Go-to: O(n√n) time, O(n) space
`dp[i] = 1 + min(dp[i − j²])`.
**Why it's the go-to:** five lines, the Coin Change template. (A math answer exists: 4 iff n = 4ᵃ(8b + 7), else check 1 and 2, else 3. It's O(√n) but rarely expected.)

## Dry Run (Approach 2)
n = 13.

| i | candidates (j² ≤ i) | dp[i] |
|---|---------------------|-------|
| 1 | dp[0] | 1 |
| 4 | dp[3]=3, dp[0]=0 | 1 |
| 5 | dp[4]=1, dp[1]=1 | 2 |
| 9 | dp[8]=2, dp[5]=2, dp[0]=0 | 1 |
| 12 | dp[11]=3, dp[8]=2, dp[3]=3 | 3 |
| 13 | dp[12]=3, dp[9]=1, dp[4]=1 | **2** |

## Edge Case Check
- n = 1 → 1. ✅
- n a perfect square → 1. ✅
- n = 7 (form 8b + 7) → 4. ✅

## ⚠️ Pitfalls
- **Greedy (largest square first) fails:** 12 → 9 + 1 + 1 + 1 = 4, but 4 + 4 + 4 = 3.
- **Inner loop bound `j * j <= i`:** compute j² as an integer; `sqrt` floating-point checks can be off by one.
- **Python speed:** O(n√n) pure Python is ~10⁶ steps, fine; precompute the squares list once.

## 🎯 What the Interviewer Wants
- Mapping to unbounded knapsack / Coin Change.
- Explaining why greedy fails, with a counterexample.
- Bonus: the BFS view, or knowing the four-square bound.

## Follow-ups
- **General coins:** [LC 0322 Coin Change](../08-0322-coin-change/)
- **Count ways instead of min:** [LC 0518 Coin Change II](../../14-2d-dp/08-0518-coin-change-ii/)
- **Number theory warm-up:** [LC 0204 Count Primes](../../17-math-geometry/13-0204-count-primes/)
