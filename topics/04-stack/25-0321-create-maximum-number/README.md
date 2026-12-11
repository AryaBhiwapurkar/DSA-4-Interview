---
number: 321
title: Create Maximum Number
difficulty: Hard
topic: Stack
pattern: Split k, max subsequence per array (monotonic stack), greedy merge by suffix
link: https://leetcode.com/problems/create-maximum-number/
lists: [Interview Extras]
followup_of: ["0402 Remove K Digits"]
related: ["0402 Remove K Digits", "1673 Find the Most Competitive Subsequence", "0179 Largest Number"]
---

# 0321. Create Maximum Number

## ⚡ 30-Second Summary
**Pattern:** Decompose into two easier problems, try every split
**Key insight:** If i digits come from nums1 and k − i from nums2, the best choice is the largest length-i subsequence of nums1 (monotonic decreasing stack, as in 0402/1673) and the largest length-(k − i) subsequence of nums2, merged greedily. The merge must compare the **remaining suffixes**, not just the current digits, so ties pick the side that wins later. Take the best over all splits.
**Go-to:** Split + stack + suffix merge, O(k·(m + n + k²)) time, O(m + n + k) space

## Problem
Given two digit arrays and k ≤ m + n, build the largest possible number of exactly k digits by picking digits from both arrays while keeping each array's relative order. Return it as an array of digits. [LeetCode](https://leetcode.com/problems/create-maximum-number/)

**Examples:**
```
Input:  nums1 = [3,4,6,5], nums2 = [9,1,2,5,8,3], k = 5
Output: [9,8,6,5,3]
Why:    Take 9, 8, 3 from nums2 and 6, 5 from nums1, interleaved so bigger digits come first.

Input:  nums1 = [6,7], nums2 = [6,0,4], k = 5
Output: [6,7,6,0,4]
Why:    All digits are used; starting with nums1's 6 lets 7 come second.

Input:  nums1 = [3,9], nums2 = [8,9], k = 3
Output: [9,8,9]
Why:    9 from nums1 first, then 8 and 9 from nums2.
```

**Constraints:**
- 1 ≤ m, n ≤ 500; k ≤ m + n; digits 0-9.

## Hints
<details><summary>Hint 1</summary>
Suppose you knew how many digits come from each array. What would you take from each one?
</details>
<details><summary>Hint 2</summary>
The largest subsequence of a given length from one array is the greedy stack from Remove K Digits (with > instead of <). Then merge two sequences into the largest one. When the current digits are equal, which side do you take?
</details>
<details><summary>Hint 3</summary>
Try every split i (respecting both lengths). For each: maxSub(nums1, i), maxSub(nums2, k − i), merge by always taking from the sequence whose remaining suffix is lexicographically larger. Keep the largest result.
</details>

## Clarifying Questions
- Must the result have exactly k digits? (Yes.)
- Leading zeros allowed? (Yes; it's a digit array, not an integer.)
- Relative order kept within each array, but arrays interleave freely? (Yes.)

## Example Walkthrough
Example 1, split i = 2: maxSub([3,4,6,5], 2) = [6,5]; maxSub([9,1,2,5,8,3], 3) = [9,8,3]. Merge: 9 (from B), then 8 vs 6 → 8, then 6 vs 3 → 6, 5 vs 3 → 5, then 3 → [9,8,6,5,3]. Other splits give smaller numbers.

## Approaches

### 1. Split + Window-Max Picking: O(k·(m + n)·k + k³) time, O(k) space
Same split and merge, but build each max subsequence by repeatedly scanning a window for the first maximum (k scans).

### 2. Split + Monotonic Stack + Suffix Merge ⭐ Go-to: O(k·(m + n + k²)) time, O(m + n + k) space
maxSub in O(len) with a decreasing stack and a drop budget; the merge compares suffixes.
**Why it's the go-to:** each piece is a known pattern; the only new idea is the suffix comparison in the merge.

## Dry Run (Approach 2, the merge with a tie)
A = [6,7], B = [6,0,4] (example 2, split 2 + 3).

| step | A rest | B rest | compare suffixes | take |
|------|--------|--------|------------------|------|
| 1 | [6,7] | [6,0,4] | [6,7] > [6,0,4] | 6 from A |
| 2 | [7] | [6,0,4] | [7] > [6,…] | 7 |
| 3 | [] | [6,0,4] | A empty | 6, 0, 4 |

Result **[6,7,6,0,4]**. Comparing only the front digits (6 vs 6) and taking B first would give [6,6,7,0,4].

## Edge Case Check
- k = m + n → only one split; the merge alone decides. ✅
- Equal front digits (example 2) → suffix comparison resolves it. ✅
- Split bounds: i from max(0, k − n) to min(k, m). ✅

## ⚠️ Pitfalls
- **Merging on the current digit only:** ties pick the wrong side.
- **Bad split range:** i must keep both picks feasible (k − i ≤ n and i ≤ m).
- **Wrong drop budget in maxSub:** you may drop at most len − t digits.
- **C++:** use `lexicographical_compare` on iterator ranges (or a helper) for the suffix test; copying suffixes each step costs extra.

## 🎯 What the Interviewer Wants
- Decomposition into "max subsequence" + "max merge" + "try all splits".
- The suffix-comparison merge, with a tie example.
- A clear complexity statement.

## Follow-ups
- **Single array, smallest after removing k:** [LC 0402 Remove K Digits](../14-0402-remove-k-digits/)
- **Smallest subsequence of length k:** [LC 1673 Find the Most Competitive Subsequence](../15-1673-find-the-most-competitive-subsequence/)
- **Order whole numbers to form the largest number:** LC 0179 Largest Number (not added yet)
