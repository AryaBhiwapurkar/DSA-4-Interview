---
number: 1248
title: Count Number of Nice Subarrays
difficulty: Medium
topic: Sliding Window
pattern: Exactly k = atMost(k) − atMost(k − 1), counting windows
link: https://leetcode.com/problems/count-number-of-nice-subarrays/
lists: [Interview Extras]
followup_of: ["0992 Subarrays with K Different Integers"]
related: ["0992 Subarrays with K Different Integers", "0930 Binary Subarrays With Sum", "0560 Subarray Sum Equals K"]
---

# 1248. Count Number of Nice Subarrays

## ⚡ 30-Second Summary
**Pattern:** Counting subarrays with "exactly k" via two "at most" windows
**Key insight:** Map each number to 1 (odd) or 0 (even); now count subarrays with sum exactly k. "At most k odds" is monotone, so a sliding window counts it by adding `r − l + 1` per step. Then exactly(k) = atMost(k) − atMost(k − 1). A prefix-count hashmap (0560) also works in O(n) with O(n) space.
**Go-to:** atMost(k) − atMost(k − 1), O(n) time, O(1) space

## Problem
Count the contiguous subarrays that contain exactly `k` odd numbers. [LeetCode](https://leetcode.com/problems/count-number-of-nice-subarrays/)

**Examples:**
```
Input:  nums = [1,1,2,1,1], k = 3
Output: 2
Why:    Only [1,1,2,1] and [1,2,1,1] hold exactly three odd numbers.

Input:  nums = [2,4,6], k = 1
Output: 0
Why:    There are no odd numbers at all.

Input:  nums = [2,2,2,1,2,2,1,2,2,2], k = 2
Output: 16
Why:    Any subarray must include both 1s: 4 choices of start × 4 choices of end.
```

**Constraints:**
- 1 ≤ n ≤ 5·10⁴; 1 ≤ nums[i] ≤ 10⁵; 1 ≤ k ≤ n.

## Hints
<details><summary>Hint 1</summary>
Only parity matters. What does the problem become if odd → 1 and even → 0?
</details>
<details><summary>Hint 2</summary>
"Exactly k" can't be shrunk greedily, but "at most k" can. How do you get exactly from at-most?
</details>
<details><summary>Hint 3</summary>
atMost(k): window with odd count ≤ k; every r adds r − l + 1 subarrays. Answer = atMost(k) − atMost(k − 1).
</details>

## Clarifying Questions
- Contiguous subarrays? (Yes.)
- Could the answer overflow 32 bits? (Up to ~1.25·10⁹ for n = 5·10⁴, fits, but use 64-bit to be safe.)
- k larger than the number of odds? (Answer 0.)

## Example Walkthrough
Example 1: atMost(3) = 14 (all 15 subarrays except the full array, which has 4 odds), atMost(2) = 12. 14 − 12 = 2.

## Approaches

### 1. Brute Force: O(n²) time, O(1) space
Fix the start, extend the end, count odds, add 1 whenever the count equals k.

### 2. Prefix Odd Counts + Hashmap: O(n) time, O(n) space
Running odd count `c`; add `freq[c − k]` at each step, then `freq[c]++` (same as 0560).

### 3. atMost(k) − atMost(k − 1) ⭐ Go-to: O(n) time, O(1) space
**Why it's the go-to:** constant space and the same template as 0992 and 0930.

## Dry Run (Approach 3, atMost(2) on example 1)
`[1,1,2,1,1]`.

| r | nums[r] | odds after add | shrink | l | add r − l + 1 | total |
|---|---------|----------------|--------|---|---------------|-------|
| 0 | 1 | 1 | – | 0 | 1 | 1 |
| 1 | 1 | 2 | – | 0 | 2 | 3 |
| 2 | 2 | 2 | – | 0 | 3 | 6 |
| 3 | 1 | 3 | drop index 0 | 1 | 3 | 9 |
| 4 | 1 | 3 | drop index 1 | 2 | 3 | **12** |

atMost(3) gives 14, so the answer is 14 − 12 = 2.

## Edge Case Check
- No odd numbers → 0. ✅
- k = number of odds → subarrays covering all of them. ✅
- Single odd element with k = 1 → 1. ✅

## ⚠️ Pitfalls
- **Shrinking an "exactly k" window directly:** misses subarrays that start in the run of evens before the first odd.
- **Forgetting atMost(k − 1)** or computing atMost(−1) as something other than 0.
- **Prefix map without `freq[0] = 1`:** misses subarrays starting at index 0.

## 🎯 What the Interviewer Wants
- The parity reduction to a binary sum.
- The exactly = atMost − atMost trick, or the prefix-count map, with trade-offs.

## Follow-ups
- **Same trick with distinct counts:** [LC 0992 Subarrays with K Different Integers](../18-0992-subarrays-with-k-different-integers/)
- **Binary array, target sum:** [LC 0930 Binary Subarrays With Sum](../13-0930-binary-subarrays-with-sum/)
- **General integers, prefix map:** [LC 0560 Subarray Sum Equals K](../../01-arrays-hashing/35-0560-subarray-sum-equals-k/)
