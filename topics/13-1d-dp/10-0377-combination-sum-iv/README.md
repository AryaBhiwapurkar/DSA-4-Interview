---
number: 377
title: Combination Sum IV
difficulty: Medium
topic: 1-D DP
pattern: Count ordered sequences: target in the outer loop
link: https://leetcode.com/problems/combination-sum-iv/
lists: [Interview Extras]
followup_of: ["0039 Combination Sum", "0518 Coin Change II"]
related: ["0518 Coin Change II", "0039 Combination Sum", "0070 Climbing Stairs"]
---

# 0377. Combination Sum IV

## ⚡ 30-Second Summary
**Pattern:** Unbounded counting DP where **order matters**
**Key insight:** Despite the name, (1,2) and (2,1) count separately, so these are sequences. The last number picked is any `x`, leaving `t − x`: `dp[t] = Σ dp[t − x]`. Loop **target outside, nums inside**. The reverse loop order (nums outside) counts combinations instead: that's Coin Change II (0518).
**Go-to:** Bottom-up DP, O(target · n) time, O(target) space

## Problem
Given distinct positive integers and a target, count the ordered sequences (numbers reusable) that sum to the target. The answer fits in a 32-bit int. [LeetCode](https://leetcode.com/problems/combination-sum-iv/)

**Examples:**
```
Input:  nums = [1,2,3], target = 4
Output: 7
Why:    1111, 112, 121, 211, 22, 13, 31: different orders count separately.

Input:  nums = [9], target = 3
Output: 0
Why:    9 is already too big.
```

**Constraints:**
- 1 ≤ nums.length ≤ 200; 1 ≤ nums[i], target ≤ 1000; all distinct; answer fits in 32 bits.

## Hints
<details><summary>Hint 1</summary>
Does the order matter here? Compare with Climbing Stairs, where steps are 1 or 2.
</details>
<details><summary>Hint 2</summary>
It's Climbing Stairs with step sizes = nums. If the last step is x, how many ways reach t − x?
</details>
<details><summary>Hint 3</summary>
dp[0] = 1; for t from 1 to target, for each x ≤ t, dp[t] += dp[t − x]. Watch intermediate overflow in C++.
</details>

## Clarifying Questions
- Do different orders count separately? (Yes.)
- Negative numbers? (No. If allowed, you'd need a length limit or the count is infinite.)
- Can intermediates overflow even if the answer fits? (Yes, in C++.)

## Example Walkthrough
nums = [1,2,3], target 4: dp = [1, 1, 2, 4, 7]. For example dp[4] = dp[3] + dp[2] + dp[1] = 4 + 2 + 1.

## Approaches

### 1. Top-down Memo: O(target · n) time, O(target) space
`ways(t) = Σ ways(t − x)`, with `ways(0) = 1`, memoised. It only touches reachable remainders.

### 2. Bottom-up DP ⭐ Go-to: O(target · n) time, O(target) space
**Why it's the go-to:** two loops, and the loop order itself explains "permutations vs combinations".

## Dry Run (Approach 2)
nums = [1,2,3], target = 4.

| t | dp[t−1] | dp[t−2] | dp[t−3] | dp[t] |
|---|---------|---------|---------|-------|
| 1 | 1 | – | – | 1 |
| 2 | 1 | 1 | – | 2 |
| 3 | 2 | 1 | 1 | 4 |
| 4 | 4 | 2 | 1 | **7** |

## Edge Case Check
- All nums > target → 0. ✅
- nums = [1] → 1 (a single sequence of ones). ✅
- target reached only via large intermediates → C++ unsigned arithmetic keeps it exact. ✅

## ⚠️ Pitfalls
- **Swapping the loops:** nums outside counts combinations (gives 4 for example 1, not 7).
- **C++ overflow:** some dp[t] for t < target can exceed 2³¹ even though dp[target] fits. Use `unsigned` (wraps, defined behaviour; the final answer is still exact mod 2³²) or skip sums above INT_MAX.
- **Python recursion depth** for the memo version with target 1000 and nums containing 1: fine, but close to the default limit if target grows.

## 🎯 What the Interviewer Wants
- Recognising that order matters and choosing the loop order deliberately.
- Handling the overflow subtlety in C++.
- Follow-up answer: with negative numbers, cap the sequence length.

## Follow-ups
- **Order doesn't matter:** [LC 0518 Coin Change II](../../14-2d-dp/08-0518-coin-change-ii/)
- **List the combinations:** [LC 0039 Combination Sum](../../10-backtracking/05-0039-combination-sum/)
- **Steps of 1 or 2:** [LC 0070 Climbing Stairs](../01-0070-climbing-stairs/)
