---
number: 325
title: Maximum Size Subarray Sum Equals k
difficulty: Medium
topic: Arrays & Hashing
pattern: Prefix sum + first-index map
link: https://leetcode.com/problems/maximum-size-subarray-sum-equals-k/
lists: [Interview Extras]
followup_of: ["0560 Subarray Sum Equals K"]
related: ["0560 Subarray Sum Equals K", "0525 Contiguous Array", "0523 Continuous Subarray Sum", "0209 Minimum Size Subarray Sum"]
---

# 0325. Maximum Size Subarray Sum Equals k

## ⚡ 30-Second Summary
**Pattern:** Prefix sums + earliest index per prefix value
**Key insight:** A subarray (i, j] sums to k when `P[j] − P[i] = k`. To make it **longest**, pair each j with the **earliest** i where `P[i] = P[j] − k`. So store only the first index of each prefix sum (seeded `{0: −1}`) and never overwrite it.
**Go-to:** Prefix sum + first-index map, O(n) time, O(n) space

## Problem
(LeetCode Premium.) Return the length of the longest contiguous subarray whose sum is exactly k, or 0 if none exists. Values can be negative. [LeetCode](https://leetcode.com/problems/maximum-size-subarray-sum-equals-k/)

**Examples:**
```
Input:  nums = [1,-1,5,-2,3], k = 3
Output: 4
Why:    [1,-1,5,-2] adds up to 3 and nothing longer does.

Input:  nums = [-2,-1,2,1], k = 1
Output: 2
Why:    [-1,2] adds up to 1; the longer candidates don't.
```

**Constraints:**
- 1 ≤ n ≤ 2·10⁵; −10⁴ ≤ nums[i] ≤ 10⁴; −10⁹ ≤ k ≤ 10⁹.
- Negatives allowed, so a sliding window doesn't work. Prefix sums reach ±2·10⁹, past a 32-bit int.

## Hints
<details><summary>Hint 1</summary>
Express any subarray sum as a difference of two prefix sums.
</details>
<details><summary>Hint 2</summary>
For a fixed end j you need an earlier prefix equal to P[j] − k. Which of several such prefixes gives the longest subarray?
</details>
<details><summary>Hint 3</summary>
The earliest one. Map prefix value → first index (start with {0: −1}); for each j, if P[j] − k is in the map, update best with j − map[P[j] − k]; insert P[j] only if it's new.
</details>

## Clarifying Questions
- Can values or k be negative? (Yes, both.)
- What if no subarray works? (Return 0.)
- Length or the subarray itself? (Just the length.)

## Example Walkthrough
Example 1: prefixes 1, 0, 5, 3, 6. At j = 3 (P = 3) we need 0, first seen at index −1 → length 4. At j = 4 (P = 6) we need 3, first seen at index 3 → length 1. Best = 4.

## Approaches

### 1. All Subarrays with Running Sum: O(n²) time, O(1) space
Fix a start, extend the end with a running sum, and record the length whenever the sum is k.

### 2. Prefix Sum + First-index Map ⭐ Go-to: O(n) time, O(n) space
**Why it's the go-to:** the 0560 template, but storing the first index instead of a count.

## Dry Run (Approach 2)
nums = [-2,-1,2,1], k = 1.

| j | num | P | need P − k | first[need] | length | first after |
|---|-----|---|------------|-------------|--------|-------------|
| – | – | 0 | – | – | – | {0: −1} |
| 0 | −2 | −2 | −3 | – | – | + {−2: 0} |
| 1 | −1 | −3 | −4 | – | – | + {−3: 1} |
| 2 | 2 | −1 | −2 | 0 | 2 | + {−1: 2} |
| 3 | 1 | 0 | −1 | 2 | 1 | 0 already stored, keep −1 |

Best = **2**.

## Edge Case Check
- No subarray sums to k → 0. ✅
- Whole array sums to k → n (thanks to the `{0: −1}` seed). ✅
- Repeated prefix values (zeros in the array) → the first index is kept, so lengths stay maximal. ✅

## ⚠️ Pitfalls
- **Overwriting the first index:** later indices give shorter subarrays. Insert only when the key is absent.
- **Sliding window:** fails with negative numbers; the window can't decide when to shrink.
- **C++ overflow:** prefix sums reach 2·10⁹ and `P − k` can go further. Use `long long`.

## 🎯 What the Interviewer Wants
- Recognising prefix-sum differences and why "earliest index" gives "longest".
- Explaining why a two-pointer window doesn't apply with negatives.

## Follow-ups
- **Count subarrays instead of the longest:** [LC 0560 Subarray Sum Equals K](../35-0560-subarray-sum-equals-k/)
- **Equal 0s and 1s (map 0 → −1, k = 0):** [LC 0525 Contiguous Array](../38-0525-contiguous-array/)
- **Sum divisible by k, length ≥ 2:** [LC 0523 Continuous Subarray Sum](../37-0523-continuous-subarray-sum/)
- **Positive numbers only, shortest with sum ≥ target:** [LC 0209 Minimum Size Subarray Sum](../../03-sliding-window/04-0209-minimum-size-subarray-sum/)
