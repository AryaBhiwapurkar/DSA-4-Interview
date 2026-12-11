---
number: 930
title: Binary Subarrays With Sum
difficulty: Medium
topic: Sliding Window
pattern: Exactly goal = atMost(goal) − atMost(goal − 1) on a binary array
link: https://leetcode.com/problems/binary-subarrays-with-sum/
lists: [Interview Extras]
followup_of: ["0560 Subarray Sum Equals K"]
related: ["0560 Subarray Sum Equals K", "1248 Count Number of Nice Subarrays", "0992 Subarrays with K Different Integers"]
---

# 0930. Binary Subarrays With Sum

## ⚡ 30-Second Summary
**Pattern:** Counting windows: exactly = atMost − atMost
**Key insight:** With only 0s and 1s, a window's sum never decreases as it grows, so "sum ≤ S" is a valid sliding window that counts `r − l + 1` subarrays per step. Zeros make "sum == S" windows non-unique (a run of zeros can be added at either end), which is why you subtract atMost(S − 1) instead of shrinking to exactly S.
**Go-to:** atMost(goal) − atMost(goal − 1), O(n) time, O(1) space

## Problem
Count the non-empty contiguous subarrays of a binary array whose sum equals `goal`. [LeetCode](https://leetcode.com/problems/binary-subarrays-with-sum/)

**Examples:**
```
Input:  nums = [1,0,1,0,1], goal = 2
Output: 4
Why:    Windows with two 1s: [1,0,1], [1,0,1,0], [0,1,0,1], [1,0,1] (the last one at the end).

Input:  nums = [0,0,0,0,0], goal = 0
Output: 15
Why:    Every one of the 5·6/2 subarrays sums to 0.
```

**Constraints:**
- 1 ≤ n ≤ 3·10⁴; nums[i] ∈ {0, 1}; 0 ≤ goal ≤ n.

## Hints
<details><summary>Hint 1</summary>
This is 0560 with non-negative values. Which O(n)-space method from there still works?
</details>
<details><summary>Hint 2</summary>
For O(1) space: why can't a single window shrink to "sum exactly goal" and count everything?
</details>
<details><summary>Hint 3</summary>
Count atMost(goal) with a window adding r − l + 1 per step; answer = atMost(goal) − atMost(goal − 1), with atMost(−1) = 0.
</details>

## Clarifying Questions
- Only 0s and 1s? (Yes; the window trick relies on non-negative values.)
- goal = 0? (Count all-zero subarrays; atMost(−1) must be 0.)
- Overflow? (At most n(n+1)/2 ≈ 4.5·10⁸, fits in 32 bits.)

## Example Walkthrough
`[0,1,1,0]`, goal = 1: atMost(1) = 6, atMost(0) = 2 (the two single zeros), so 6 − 2 = 4: [0,1], [1], [1], [1,0].

## Approaches

### 1. Brute Force: O(n²) time, O(1) space
Fix a start, extend, add 1 whenever the running sum equals goal (stop once it exceeds goal).

### 2. Prefix Sum + Count Map: O(n) time, O(n) space
Running sum `s`; add `freq[s − goal]`, then `freq[s]++`, with `freq[0] = 1`.

### 3. atMost(goal) − atMost(goal − 1) ⭐ Go-to: O(n) time, O(1) space
**Why it's the go-to:** constant space, and the same template as 1248 and 0992.

## Dry Run (Approach 3, atMost(1) on [0,1,1,0])

| r | nums[r] | sum after add | shrink | l | add r − l + 1 | total |
|---|---------|---------------|--------|---|---------------|-------|
| 0 | 0 | 0 | – | 0 | 1 | 1 |
| 1 | 1 | 1 | – | 0 | 2 | 3 |
| 2 | 1 | 2 | drop 0, drop 1 | 2 | 1 | 4 |
| 3 | 0 | 1 | – | 2 | 2 | **6** |

atMost(0) = 2, so the answer is 6 − 2 = 4.

## Edge Case Check
- goal = 0 → counts zero runs; atMost(−1) = 0. ✅
- goal > total ones → 0. ✅
- All ones → n − goal + 1 windows (for goal ≥ 1). ✅

## ⚠️ Pitfalls
- **atMost(−1) not returning 0:** the window loop would shrink past r and add negative counts.
- **Shrinking to exactly goal:** zeros at the left edge give several valid starts; one window can't count them.
- **Prefix map without `freq[0] = 1`:** misses subarrays starting at index 0.

## 🎯 What the Interviewer Wants
- Why the window works here but not for 0560 (negatives).
- The exactly-from-at-most trick and the goal = 0 edge case.

## Follow-ups
- **General integers (prefix map only):** [LC 0560 Subarray Sum Equals K](../../01-arrays-hashing/35-0560-subarray-sum-equals-k/)
- **Same thing on parity:** [LC 1248 Count Number of Nice Subarrays](../14-1248-count-number-of-nice-subarrays/)
- **Exactly k distinct:** [LC 0992 Subarrays with K Different Integers](../18-0992-subarrays-with-k-different-integers/)
