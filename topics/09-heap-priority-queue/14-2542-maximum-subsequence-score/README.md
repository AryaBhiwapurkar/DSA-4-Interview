---
number: 2542
title: Maximum Subsequence Score
difficulty: Medium
topic: Heap / Priority Queue
pattern: Sort by the min factor descending, keep the k largest sums in a min-heap
link: https://leetcode.com/problems/maximum-subsequence-score/
lists: [Interview Extras]
followup_of: ["0857 Minimum Cost to Hire K Workers"]
related: ["1383 Maximum Performance of a Team", "0857 Minimum Cost to Hire K Workers", "0502 IPO"]
---

# 2542. Maximum Subsequence Score

## ⚡ 30-Second Summary
**Pattern:** Fix the minimum, then pick the best partners with a heap
**Key insight:** The score is `sum(nums1 picks) · min(nums2 picks)`. Sort indices by nums2 **descending** and walk them: when you reach index i, every earlier index has nums2 ≥ nums2[i], so if i is in the pick, the min is exactly nums2[i]. The best partners are then the k − 1 largest nums1 values seen so far. A size-k min-heap of nums1 keeps the k largest and their running sum.
**Go-to:** Sort + min-heap, O(n log n) time, O(n) space

## Problem
Given two equal-length arrays `nums1`, `nums2` and an integer k, choose exactly k indices. Their score is the sum of the chosen `nums1` values times the minimum of the chosen `nums2` values. Return the maximum possible score. [LeetCode](https://leetcode.com/problems/maximum-subsequence-score/)

**Examples:**
```
Input:  nums1 = [1,3,3,2], nums2 = [2,1,3,4], k = 3
Output: 12
Why:    Indices 0, 2, 3 give (1 + 3 + 2) · min(2, 3, 4) = 6 · 2 = 12.

Input:  nums1 = [4,2,3,1,1], nums2 = [7,5,10,9,6], k = 1
Output: 30
Why:    One index: index 2 gives 3 · 10 = 30, the best single product.
```

**Constraints:**
- 1 ≤ k ≤ n ≤ 10⁵; values up to 10⁵ (the score needs 64-bit integers).

## Hints
<details><summary>Hint 1</summary>
Two factors pull in different directions. What if you decided which index provides the minimum of nums2?
</details>
<details><summary>Hint 2</summary>
If index i provides the minimum, every other pick must have nums2 ≥ nums2[i]. Which order of processing makes "all those indices" a prefix?
</details>
<details><summary>Hint 3</summary>
Sort by nums2 descending. Keep a min-heap of the nums1 values seen, capped at size k, plus its sum. Whenever the heap has exactly k items, candidate = sum · current nums2.
</details>

## Clarifying Questions
- Exactly k indices, or at most k? (Exactly k. The "at most k" version is 1383.)
- Can values be 0? (Yes, nums2 can be 0, which makes a score 0.)
- Overflow? (Sum up to 10¹⁰ times 10⁵: use 64-bit.)

## Example Walkthrough
Example 1 sorted by nums2 descending: (nums2, nums1) = (4,2), (3,3), (2,1), (1,3).
- After (4,2), (3,3): heap {2,3}, only 2 items.
- (2,1): heap {1,2,3}, sum 6 → 6 · 2 = 12.
- (1,3): push 3, pop smallest 1 → {2,3,3}, sum 8 → 8 · 1 = 8.
Best is 12.

## Approaches

### 1. Try Every k-subset: O(C(n, k) · k) time, O(k) space
Enumerate all combinations and compute each score. Only usable for tiny n.

### 2. Sort by nums2 + Min-heap ⭐ Go-to: O(n log n) time, O(n) space
As described above.
**Why it's the go-to:** it's the standard "fix one factor, heap the other" pattern (also 0857, 1383), short to code.

## Dry Run (Approach 2)
nums1 = [4,2,3,1,1], nums2 = [7,5,10,9,6], k = 1. Sorted by nums2 desc: (10,3), (9,1), (7,4), (6,1), (5,2).

| step | push nums1 | heap after cap k=1 | sum | candidate |
|------|------------|--------------------|-----|-----------|
| (10,3) | 3 | {3} | 3 | 30 |
| (9,1) | 1 | {3} (pop 1) | 3 | 27 |
| (7,4) | 4 | {4} (pop 3) | 4 | 28 |
| (6,1) | 1 | {4} (pop 1) | 4 | 24 |
| (5,2) | 2 | {4} (pop 2) | 4 | 20 |

Best = **30**. Note the candidate uses the current nums2 even if the current index was just popped: that undercounts (the true min would be higher), so it never produces a wrong maximum.

## Edge Case Check
- k = n → the whole array; the min is the smallest nums2. ✅
- k = 1 → max of nums1[i] · nums2[i]. ✅
- A nums2 of 0 → candidate 0, never beats a positive score. ✅

## ⚠️ Pitfalls
- **Sorting by nums1 instead of nums2:** the min factor is the one you must fix by sorting.
- **Max-heap instead of min-heap:** you evict the *smallest* nums1 to keep the k largest.
- **C++ int overflow:** sum · min reaches 10¹⁵; use `long long`.
- **Computing a candidate before the heap holds k items:** the problem needs exactly k picks.

## 🎯 What the Interviewer Wants
- Spotting "product of a sum and a min" and fixing the min by sorting.
- The size-k min-heap with a running sum, and the argument for why the popped-current case is harmless.

## Follow-ups
- **At most k, with a mod:** [LC 1383 Maximum Performance of a Team](../20-1383-maximum-performance-of-a-team/)
- **Same structure with a ratio:** [LC 0857 Minimum Cost to Hire K Workers](../19-0857-minimum-cost-to-hire-k-workers/)
- **Greedy with sort + heap of the best available:** [LC 0502 IPO](../18-0502-ipo/)
