---
number: 523
title: Continuous Subarray Sum
difficulty: Medium
topic: Arrays & Hashing
pattern: Prefix sum mod k + first-index map
link: https://leetcode.com/problems/continuous-subarray-sum/
lists: [Interview Extras]
followup_of: ["0974 Subarray Sums Divisible by K"]
related: ["0560 Subarray Sum Equals K", "0974 Subarray Sums Divisible by K", "0525 Contiguous Array", "0325 Maximum Size Subarray Sum Equals k"]
---

# 0523. Continuous Subarray Sum

## ⚡ 30-Second Summary
**Pattern:** Prefix remainders + earliest index per remainder
**Key insight:** A subarray sum is a multiple of k exactly when the two prefix sums around it have the **same remainder mod k**. Store the **first** index where each remainder appears, seeded with `{0: −1}`. When a remainder repeats at least 2 positions later, the subarray between them has length ≥ 2 and a sum divisible by k.
**Go-to:** Prefix mod + first-index map, O(n) time, O(min(n, k)) space

## Problem
Return true if the array has a contiguous subarray of **length at least 2** whose sum is a multiple of k (0 counts as a multiple). [LeetCode](https://leetcode.com/problems/continuous-subarray-sum/)

**Examples:**
```
Input:  nums = [23,2,4,6,7], k = 6
Output: true
Why:    [2,4] adds up to 6.

Input:  nums = [23,2,6,4,7], k = 6
Output: true
Why:    The whole array adds up to 42 = 7 · 6.

Input:  nums = [23,2,6,4,7], k = 13
Output: false
Why:    No run of two or more numbers adds up to a multiple of 13.
```

**Constraints:**
- 1 ≤ n ≤ 10⁵, so O(n²) is too slow.
- 0 ≤ nums[i] ≤ 10⁹, and the total sum fits in a 32-bit int; 1 ≤ k ≤ 2³¹ − 1.

## Hints
<details><summary>Hint 1</summary>
Write the subarray sum as a difference of two prefix sums. When is that difference a multiple of k?
</details>
<details><summary>Hint 2</summary>
When both prefix sums leave the same remainder mod k. So you're looking for a repeated remainder, but the two positions must be at least 2 apart.
</details>
<details><summary>Hint 3</summary>
Map remainder → first index seen, starting with {0: −1}. For each i, update the running remainder; if it's in the map and i − map[r] ≥ 2, return true; only insert when absent, so the earliest index is kept.
</details>

## Clarifying Questions
- Does the subarray need at least 2 elements? (Yes, which is the whole trap.)
- Does a sum of 0 count as a multiple of k? (Yes: 0 = 0 · k.)
- Can values be negative? (No here, but the method works with a non-negative modulo anyway.)

## Example Walkthrough
Example 1, k = 6. Prefix remainders after each element: 23 → 5, +2 → 1, +4 → 5. Remainder 5 was first seen at index 0 and again at index 2, which is 2 apart, so [2,4] (indices 1..2) works → true.

## Approaches

### 1. All Subarrays with Running Sum: O(n²) time, O(1) space
For each start, extend the end and keep a running sum; check `sum % k == 0` once the length is ≥ 2.

### 2. Prefix Mod + First-index Map ⭐ Go-to: O(n) time, O(min(n, k)) space
Equal remainders mark a divisible subarray; keeping the earliest index maximises the length so the "≥ 2" check is as easy to pass as possible.
**Why it's the go-to:** one pass, and it's the 0974 idea with a length check.

## Dry Run (Approach 2)
nums = [5,0,0,0], k = 3 (the zeros make a length-2 subarray with sum 0).

| i | num | r = prefix mod 3 | first[r] before | i − first[r] | action |
|---|-----|------------------|-----------------|--------------|--------|
| – | – | 0 | – | – | first = {0: −1} |
| 0 | 5 | 2 | absent | – | first[2] = 0 |
| 1 | 0 | 2 | 0 | 1 | too short; keep first[2] = 0 |
| 2 | 0 | 2 | 0 | 2 | **true** ([0,0] at indices 1..2) |

## Edge Case Check
- Single element → false (length < 2). ✅
- [0,0] with any k → true (sum 0 is a multiple). ✅
- A repeated remainder only 1 apart, e.g. [1,2,12] with k = 6 → false. ✅

## ⚠️ Pitfalls
- **Overwriting the stored index:** keep the FIRST index per remainder; updating it can make a valid long subarray look too short.
- **Forgetting the `{0: −1}` seed:** misses subarrays that start at index 0 (example 2).
- **C++ overflow:** `r + nums[i]` can exceed `INT_MAX` (r < 2³¹, nums[i] ≤ 10⁹). Use `long long` for the running value.

## 🎯 What the Interviewer Wants
- Translating "multiple of k" into "same prefix remainder".
- Handling the length-≥-2 rule cleanly with earliest indices.

## Follow-ups
- **Count subarrays divisible by k:** [LC 0974 Subarray Sums Divisible by K](../36-0974-subarray-sums-divisible-by-k/)
- **Longest subarray with sum exactly k:** [LC 0325 Maximum Size Subarray Sum Equals k](../39-0325-maximum-size-subarray-sum-equals-k/)
- **Count subarrays with sum k:** [LC 0560 Subarray Sum Equals K](../35-0560-subarray-sum-equals-k/)
