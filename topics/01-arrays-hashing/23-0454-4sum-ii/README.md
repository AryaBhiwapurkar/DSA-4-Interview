---
number: 454
title: 4Sum II
difficulty: Medium
topic: Arrays & Hashing
pattern: Meet in the middle: count pair sums in a hashmap
link: https://leetcode.com/problems/4sum-ii/
lists: [Interview Extras]
followup_of: ["0001 Two Sum"]
related: ["0001 Two Sum", "0018 4Sum", "0015 3Sum"]
---

# 0454. 4Sum II

## ⚡ 30-Second Summary
**Pattern:** Meet in the middle with a counting hashmap
**Key insight:** Split the four arrays into two pairs. Count every sum `a + b` from the first two arrays in a hashmap. Then for every `c + d` from the last two, add `count[−(c + d)]`. That turns n⁴ combinations into 2 · n² work. Unlike 4Sum (0018), we count index tuples, not distinct value sets, so there's no dedup logic.
**Go-to:** Pair-sum hashmap, O(n²) time, O(n²) space

## Problem
Given four integer arrays of the same length n, count the tuples (i, j, k, l) with `nums1[i] + nums2[j] + nums3[k] + nums4[l] == 0`. [LeetCode](https://leetcode.com/problems/4sum-ii/)

**Examples:**
```
Input:  nums1 = [1,2], nums2 = [-2,-1], nums3 = [-1,2], nums4 = [0,2]
Output: 2
Why:    1 − 2 − 1 + 2 = 0 and 2 − 1 − 1 + 0 = 0; no other pick sums to 0.

Input:  nums1 = [0], nums2 = [0], nums3 = [0], nums4 = [0]
Output: 1
Why:    The only tuple sums to 0.
```

**Constraints:**
- 1 ≤ n ≤ 200, so n⁴ = 1.6·10⁹ is too slow, but n² = 40,000 is easy.
- Values up to ±2²⁸, so a four-way sum fits in a 32-bit int.

## Hints
<details><summary>Hint 1</summary>
Four nested loops are too slow. Could you precompute something for two of the arrays?
</details>
<details><summary>Hint 2</summary>
a + b + c + d = 0 means a + b = −(c + d). That's Two Sum, but between two lists of pair sums.
</details>
<details><summary>Hint 3</summary>
Hashmap: pair sum of nums1/nums2 → how many times it occurs. Loop over nums3/nums4 and add the count of −(c + d).
</details>

## Clarifying Questions
- Count index tuples or distinct value combinations? (Index tuples, so duplicates count separately.)
- Are all four arrays the same length? (Yes.)
- Overflow risk? (No; |sum| ≤ 2³⁰ here.)

## Example Walkthrough
Example 1: nums1 + nums2 sums: 1−2 = −1, 1−1 = 0, 2−2 = 0, 2−1 = 1 → {−1:1, 0:2, 1:1}. nums3 + nums4 sums: −1, 1, 2, 4 → need 1, −1, −2, −4 → counts 1 + 1 + 0 + 0 = 2.

## Approaches

### 1. Brute Force: O(n⁴) time, O(1) space
Four nested loops.

### 2. Pair-sum Hashmap ⭐ Go-to: O(n²) time, O(n²) space
Count sums of the first two arrays, then look up the negated sums of the last two.
**Why it's the go-to:** it's the classic meet-in-the-middle and fits in a few lines.

## Dry Run (Approach 2)
nums1 = [-1,-1], nums2 = [-1,1], nums3 = [-1,1], nums4 = [1,-1].

| stage | pair sums | effect |
|-------|-----------|--------|
| count nums1 + nums2 | −2, 0, −2, 0 | cnt = {−2:2, 0:2} |
| c + d = −1 + 1 = 0 | need 0 | +2 |
| c + d = −1 − 1 = −2 | need 2 | +0 |
| c + d = 1 + 1 = 2 | need −2 | +2 |
| c + d = 1 − 1 = 0 | need 0 | +2 |

Total **6**.

## Edge Case Check
- n = 1 → 1 or 0. ✅
- All zeros, n = 2 → 2⁴ = 16 tuples. ✅
- No solution → 0. ✅

## ⚠️ Pitfalls
- **C++ `cnt[x]` lookups insert zeros:** use `find` (or accept the growth) in the second loop.
- **Deduplicating like 4Sum:** this problem counts index tuples, so don't skip equal values.
- **Splitting 1 + 3 instead of 2 + 2:** that's O(n³); balance the halves.

## 🎯 What the Interviewer Wants
- The 2 + 2 split (meet in the middle) and why it gives O(n²).
- Contrasting with 4Sum, where the output is distinct value quadruples.

## Follow-ups
- **One array, distinct quadruples:** [LC 0018 4Sum](../../02-two-pointers/21-0018-4sum/)
- **The base pattern:** [LC 0001 Two Sum](../04-0001-two-sum/)
- **k arrays:** split into two halves of k/2 arrays each, giving O(n^(k/2)).
