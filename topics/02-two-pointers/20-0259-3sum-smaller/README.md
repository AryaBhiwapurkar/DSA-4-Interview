---
number: 259
title: 3Sum Smaller
difficulty: Medium
topic: Two Pointers
pattern: Sort + fix one + two pointers, count a whole range at once
link: https://leetcode.com/problems/3sum-smaller/
lists: [Interview Extras]
followup_of: ["0015 3Sum"]
related: ["0015 3Sum", "0016 3Sum Closest", "0611 Valid Triangle Number"]
---

# 0259. 3Sum Smaller

## ⚡ 30-Second Summary
**Pattern:** 3Sum skeleton, but counting instead of listing
**Key insight:** After sorting, fix i and put l = i + 1, r = n − 1. If `nums[i] + nums[l] + nums[r] < target`, then every r' in (l, r] also works with this l, because those values are ≤ nums[r]. So add `r − l` in one go and move l. Otherwise the sum is too big and r must move left.
**Go-to:** Sort + two pointers, O(n²) time, O(1) extra space

## Problem
(LeetCode Premium.) Count index triplets i < j < k with nums[i] + nums[j] + nums[k] < target. [LeetCode](https://leetcode.com/problems/3sum-smaller/)

**Examples:**
```
Input:  nums = [-2,0,1,3], target = 2
Output: 2
Why:    Only (-2,0,1) = -1 and (-2,0,3) = 1 are below 2.

Input:  nums = [], target = 0
Output: 0
Why:    No triplets exist.

Input:  nums = [0], target = 0
Output: 0
Why:    One number can't form a triplet.
```

**Constraints:**
- 0 ≤ n ≤ 3500; −100 ≤ nums[i], target ≤ 100.

## Hints
<details><summary>Hint 1</summary>
Index triplets are counted, but does the order of the array matter for the count?
</details>
<details><summary>Hint 2</summary>
No: sorting doesn't change which value-triples exist. After sorting, fix the smallest element and look for pairs to its right.
</details>
<details><summary>Hint 3</summary>
With l and r: if the sum is below target, all r − l pairs (l, l+1..r) work, so count them and move l. Otherwise move r.
</details>

## Clarifying Questions
- Are we counting index triplets, not distinct values? (Yes; duplicates count separately.)
- Strictly less than target? (Yes.)
- Can the array be empty? (Yes → 0.)

## Example Walkthrough
Example 1, already sorted: i = 0 (−2): l = 1, r = 3: −2 + 0 + 3 = 1 < 2 → add 3 − 1 = 2, l = 2: −2 + 1 + 3 = 2, not < 2 → r = 2 → stop. i = 1: 0 + 1 + 3 = 4 → r moves, stop. Total 2.

## Approaches

### 1. Brute Force: O(n³) time, O(1) space
Three nested loops.

### 2. Sort + Two Pointers ⭐ Go-to: O(n²) time, O(1) extra space
Fix i, sweep l and r, add `r − l` whenever the sum is small enough.
**Why it's the go-to:** the 3Sum template with one counting twist.

## Dry Run (Approach 2)
nums = [3,1,0,-2] → sorted [-2,0,1,3], target = 4.

| i | l | r | sum | action | count |
|---|---|---|-----|--------|-------|
| 0 | 1 | 3 | 1 | < 4 → +2, l++ | 2 |
| 0 | 2 | 3 | 2 | < 4 → +1, l++ | 3 |
| 1 | 2 | 3 | 4 | not < 4 → r-- | 3 |

Answer **3**.

## Edge Case Check
- n < 3 → 0. ✅
- All equal values → each l step counts its range correctly. ✅
- Everything below target → C(n, 3). ✅

## ⚠️ Pitfalls
- **Adding 1 instead of `r − l`** when the sum is small: that undercounts.
- **Skipping duplicates as in 3Sum:** here every index triplet counts, so don't skip.
- **Moving the wrong pointer:** small sum → l++ (after counting), big sum → r--.

## 🎯 What the Interviewer Wants
- Reusing 3Sum and justifying the `r − l` batch count.
- Noting that sorting is allowed because only the count is asked.

## Follow-ups
- **List the zero-sum triplets:** [LC 0015 3Sum](../18-0015-3sum/)
- **Closest sum instead:** [LC 0016 3Sum Closest](../19-0016-3sum-closest/)
- **Same counting trick with a triangle condition:** LC 0611 Valid Triangle Number (not added yet)
