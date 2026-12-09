---
number: 646
title: Maximum Length of Pair Chain
difficulty: Medium
topic: Intervals
pattern: Activity selection: sort by end, take every pair that starts after the last end
link: https://leetcode.com/problems/maximum-length-of-pair-chain/
lists: [Interview Extras]
followup_of: ["0435 Non-overlapping Intervals"]
related: ["0435 Non-overlapping Intervals", "0452 Minimum Number of Arrows to Burst Balloons", "0300 Longest Increasing Subsequence"]
---

# 0646. Maximum Length of Pair Chain

## ⚡ 30-Second Summary
**Pattern:** Interval scheduling (activity selection)
**Key insight:** A chain is a set of pairwise non-overlapping intervals (strictly: next start > previous end). To fit the most, always pick the pair that **ends earliest**: it leaves the most room for the rest. Sort by end; greedily take a pair whenever its start > the last taken end.
**Go-to:** Sort by end + greedy, O(n log n) time, O(1) extra space

## Problem
Given pairs `[left, right]` with left < right, a pair [c, d] can follow [a, b] if b < c. Pairs may be used in any order. Return the length of the longest chain. [LeetCode](https://leetcode.com/problems/maximum-length-of-pair-chain/)

**Examples:**
```
Input:  pairs = [[1,2],[2,3],[3,4]]
Output: 2
Why:    [1,2] → [3,4]; [2,3] can't follow [1,2] because 2 is not < 2.

Input:  pairs = [[1,2],[7,8],[4,5]]
Output: 3
Why:    Reorder as [1,2] → [4,5] → [7,8].
```

**Constraints:**
- 1 ≤ n ≤ 1000; −1000 ≤ left < right ≤ 1000.

## Hints
<details><summary>Hint 1</summary>
Order doesn't matter, so sort. Sorting by start gives an LIS-like DP. Can you do better?
</details>
<details><summary>Hint 2</summary>
This is "max number of non-overlapping intervals". Which interval should the chain start with?
</details>
<details><summary>Hint 3</summary>
The one that ends first. Sort by right end; keep `cur = -inf`; for each pair, if left > cur, take it and set cur = right.
</details>

## Clarifying Questions
- Strict or non-strict chaining? (Strict: b < c.)
- Can pairs be reordered? (Yes, any order.)
- Duplicate pairs? (Possible; only one of them can be used.)

## Example Walkthrough
Example 2 sorted by end: [1,2], [4,5], [7,8]. Take [1,2] (cur = 2), 4 > 2 take (cur = 5), 7 > 5 take → 3.

## Approaches

### 1. Sort by Start + LIS-style DP: O(n²) time, O(n) space
dp[i] = longest chain ending with pair i = 1 + max dp[j] over j < i with pairs[j][1] < pairs[i][0].

### 2. Sort by End + Greedy ⭐ Go-to: O(n log n) time, O(1) extra space
**Why it's the go-to:** the classic exchange argument; swapping the first chosen pair for the earliest-ending one never hurts.

## Dry Run (Approach 2)
Example 1 sorted by end: [1,2], [2,3], [3,4].

| pair | left > cur? | cur after | length |
|------|-------------|-----------|--------|
| [1,2] | 1 > −∞ ✅ | 2 | 1 |
| [2,3] | 2 > 2 ❌ | 2 | 1 |
| [3,4] | 3 > 2 ✅ | 4 | **2** |

## Edge Case Check
- One pair → 1. ✅
- All pairs overlap → 1. ✅
- Negative values → start cur at −∞ (or INT_MIN). ✅

## ⚠️ Pitfalls
- **Sorting by start for the greedy:** a long early interval blocks many short ones.
- **Using ≥ instead of >:** the chain needs strictly b < c.
- **Initialising cur to 0 or −1:** values can be as low as −1000; use INT_MIN / −inf.

## 🎯 What the Interviewer Wants
- Recognising activity selection and the earliest-end rule.
- The O(n²) DP as the "first idea", improved to greedy.

## Follow-ups
- **Minimum removals to make intervals disjoint (n − this answer, non-strict):** [LC 0435 Non-overlapping Intervals](../06-0435-non-overlapping-intervals/)
- **Arrows = same greedy with ≥:** [LC 0452 Minimum Number of Arrows to Burst Balloons](../07-0452-minimum-number-of-arrows-to-burst-balloons/)
- **The DP version's cousin:** [LC 0300 Longest Increasing Subsequence](../../13-1d-dp/17-0300-longest-increasing-subsequence/)
