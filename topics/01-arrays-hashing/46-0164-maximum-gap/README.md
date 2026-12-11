---
number: 164
title: Maximum Gap
difficulty: Medium
topic: Arrays & Hashing
pattern: Pigeonhole buckets (min/max per bucket)
link: https://leetcode.com/problems/maximum-gap/
lists: [Interview Extras]
followup_of: []
related: ["0912 Sort an Array", "0220 Contains Duplicate III", "0347 Top K Frequent Elements"]
---

# 0164. Maximum Gap

## ⚡ 30-Second Summary
**Pattern:** Bucket by value range, keep only each bucket's min and max
**Key insight:** With n numbers spanning [lo, hi], the largest gap is at least `(hi − lo) / (n − 1)` (pigeonhole). Use buckets of that width (at least 1): two numbers in the same bucket differ by less than the width, so the answer **never lies inside a bucket**. It's always `min(next non-empty bucket) − max(previous non-empty bucket)`. Store only min and max per bucket and scan once.
**Go-to:** Buckets, O(n) time, O(n) space

## Problem
Return the maximum difference between successive elements in the sorted form of the array, or 0 if it has fewer than 2 elements. The solution must run in linear time and space. [LeetCode](https://leetcode.com/problems/maximum-gap/)

**Examples:**
```
Input:  nums = [3,6,9,1]
Output: 3
Why:    Sorted it's 1,3,6,9: the gaps 3-to-6 and 6-to-9 are both 3.

Input:  nums = [10]
Output: 0
Why:    A single number has no neighbours.
```

**Constraints:**
- 1 ≤ n ≤ 10⁵; 0 ≤ nums[i] ≤ 10⁹.
- Linear time and space required (so plain sorting doesn't qualify).

## Hints
<details><summary>Hint 1</summary>
Sorting gives O(n log n). What's the smallest the maximum gap could possibly be, given n numbers between lo and hi?
</details>
<details><summary>Hint 2</summary>
At least (hi − lo) / (n − 1). If you put numbers into buckets narrower than that, can the max gap be between two numbers in the same bucket?
</details>
<details><summary>Hint 3</summary>
Width = max(1, (hi − lo) // (n − 1)), count = (hi − lo) // width + 1. Track min and max per bucket; the answer is the largest min[b] − max[previous non-empty b].
</details>

## Clarifying Questions
- Fewer than 2 numbers? (Return 0.)
- Negative numbers? (Not here, but bucketing by `x − lo` handles them anyway.)
- Duplicates? (Fine; they land in the same bucket.)

## Example Walkthrough
Example 1: lo = 1, hi = 9, n = 4 → width = 8 // 3 = 2, count = 8 // 2 + 1 = 5. Buckets: 1 → b0, 3 → b1, 6 → b2, 9 → b4 (b3 empty). Gaps: 3 − 1 = 2, 6 − 3 = 3, 9 − 6 = 3 → 3.

## Approaches

### 1. Sort and Scan: O(n log n) time, O(1)–O(n) space
Sort, then take the maximum adjacent difference. The answer to give first, but it breaks the linear-time requirement.

### 2. Pigeonhole Buckets ⭐ Go-to: O(n) time, O(n) space
Min/max per bucket, then one pass over the buckets.
**Why it's the go-to:** it meets the linear requirement with a short proof. (Radix sort is the other linear option, but it's longer to code.)

## Dry Run (Approach 2)
nums = [1,3,100], lo = 1, hi = 100, width = 99 // 2 = 49, count = 99 // 49 + 1 = 3.

| x | bucket (x − lo) // 49 | bucket min/max after |
|---|-----------------------|----------------------|
| 1 | 0 | b0: 1/1 |
| 3 | 0 | b0: 1/3 |
| 100 | 2 | b2: 100/100 |

Scan: prev max = 3 (b0), b1 empty, b2 min 100 → gap 97 → **97**.

## Edge Case Check
- n < 2 → 0. ✅
- All equal → lo == hi → 0. ✅
- Two numbers → their difference. ✅

## ⚠️ Pitfalls
- **Width 0:** when hi − lo < n − 1, integer division gives 0; clamp it to at least 1.
- **Looking for the gap inside buckets:** it's always between buckets; empty buckets just get skipped.
- **Bucket count off by one:** use `(hi − lo) // width + 1` so hi has a bucket.

## 🎯 What the Interviewer Wants
- Explaining why the pigeonhole bound rules out within-bucket gaps.
- A clean O(n) implementation that handles the degenerate cases.

## Follow-ups
- **Sorting from scratch:** [LC 0912 Sort an Array](../40-0912-sort-an-array/)
- **Buckets of width t+1 for near-duplicates:** [LC 0220 Contains Duplicate III](../../03-sliding-window/21-0220-contains-duplicate-iii/)
- **Bucket sort by frequency:** [LC 0347 Top K Frequent Elements](../21-0347-top-k-frequent-elements/)
