---
number: 698
title: Partition to K Equal Sum Subsets
difficulty: Medium
topic: Backtracking
pattern: Bitmask DP over used elements (or bucket backtracking with symmetry pruning)
link: https://leetcode.com/problems/partition-to-k-equal-sum-subsets/
lists: [Interview Extras]
followup_of: ["0416 Partition Equal Subset Sum"]
related: ["0416 Partition Equal Subset Sum", "0473 Matchsticks to Square", "2305 Fair Distribution of Cookies"]
---

# 0698. Partition to K Equal Sum Subsets

## ⚡ 30-Second Summary
**Pattern:** n ≤ 16 means "subset of used elements" fits in a bitmask
**Key insight:** Each subset must sum to `target = total / k`. Fill the subsets one after another. All that matters for a set of used elements is how full the current subset is: `sum(used) % target`. So `dp[mask]` = that remainder, or −1 if `mask` can't be reached without overfilling. From a reachable mask, add any unused element that fits in the current subset. The answer is whether the full mask is reachable.
**Go-to:** Bitmask DP, O(n · 2ⁿ) time, O(2ⁿ) space

## Problem
Can the array be split into k non-empty subsets with equal sums? [LeetCode](https://leetcode.com/problems/partition-to-k-equal-sum-subsets/)

**Examples:**
```
Input:  nums = [4,3,2,3,5,2,1], k = 4
Output: true
Why:    Four groups summing to 5: (5), (1,4), (2,3), (2,3).

Input:  nums = [1,2,3,4], k = 3
Output: false
Why:    The total 10 isn't divisible by 3.
```

**Constraints:**
- 1 ≤ k ≤ n ≤ 16; 1 ≤ nums[i] ≤ 10⁴.

## Hints
<details><summary>Hint 1</summary>
What must every subset sum to? What quick checks rule the answer out immediately?
</details>
<details><summary>Hint 2</summary>
target = total / k (total must divide evenly, and no element may exceed target). With n ≤ 16, how many "sets of used elements" are there?
</details>
<details><summary>Hint 3</summary>
2¹⁶. Fill subsets one at a time: the state is the used mask, and sum(mask) % target is how full the current subset is. dp[mask] reachable → try adding each unused element that fits.
</details>

## Clarifying Questions
- Every element used exactly once? (Yes.)
- Positive values? (Yes, which keeps the remainder logic valid.)
- k = 1? (Always true.)

## Example Walkthrough
Example 1: total 20, target 5. One path: use 5 (remainder 0, a subset is closed); use 4 (4), then 1 (0); 3 + 2 (0); 3 + 2 (0) → full mask reached with remainder 0 → true.

## Approaches

### 1. Bucket Backtracking: O(kⁿ) worst case, O(n + k) space
Sort descending; place each number into one of k buckets without exceeding target. Prune: if a bucket is empty and placing fails, don't try other empty buckets (they are interchangeable). Fast in practice, but hard inputs can blow up.

### 2. Bitmask DP ⭐ Go-to: O(n · 2ⁿ) time, O(2ⁿ) space
`dp[mask]` = remainder in the current subset; each transition adds one element that fits.
**Why it's the go-to:** a guaranteed bound (about 10⁶ steps for n = 16) and short code; no tricky pruning needed.

## Dry Run (Approach 2)
nums = [1,1,1,1], k = 2, target = 2 (bits listed as 4321).

| mask | dp (remainder) | add | new mask | new dp |
|------|----------------|-----|----------|--------|
| 0000 | 0 | #1 | 0001 | 1 |
| 0001 | 1 | #2 | 0011 | 0 (subset closed) |
| 0011 | 0 | #3 | 0111 | 1 |
| 0111 | 1 | #4 | 1111 | **0 → true** |

## Edge Case Check
- total % k ≠ 0 → false immediately. ✅
- max(nums) > target → false. ✅
- k = 1 → true. ✅
- k = n → all elements must be equal. ✅

## ⚠️ Pitfalls
- **Allowing an element that overshoots the current subset** (`dp + x > target`): the remainder trick only works if you never cross a subset boundary.
- **Bucket backtracking without the empty-bucket break:** exponential blow-up from symmetric placements.
- **C++ `vector<int> dp(1 << n)` with n = 16:** fine (65k), but don't use `int` masks with `1 << 32`.

## 🎯 What the Interviewer Wants
- The quick feasibility checks.
- Either bucket backtracking with good pruning or bitmask DP, plus the complexity of each.

## Follow-ups
- **k = 2 (subset-sum DP):** [LC 0416 Partition Equal Subset Sum](../../13-1d-dp/11-0416-partition-equal-subset-sum/)
- **k = 4 with sticks:** [LC 0473 Matchsticks to Square](../16-0473-matchsticks-to-square/)
- **Minimise the max bucket instead:** [LC 2305 Fair Distribution of Cookies](../15-2305-fair-distribution-of-cookies/)
