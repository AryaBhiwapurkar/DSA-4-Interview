---
number: 740
title: Delete and Earn
difficulty: Medium
topic: 1-D DP
pattern: Bucket values by sum, then House Robber over the value axis
link: https://leetcode.com/problems/delete-and-earn/
lists: [Interview Extras]
followup_of: ["0198 House Robber"]
related: ["0198 House Robber", "0213 House Robber II", "0337 House Robber III"]
---

# 0740. Delete and Earn

## ⚡ 30-Second Summary
**Pattern:** Reduce to House Robber
**Key insight:** Taking value `v` earns **all** copies of v (`v · count[v]`) and forbids `v − 1` and `v + 1`. So build `points[v] = v · count[v]` for v = 0..max; adjacent indices can't both be taken. That's exactly House Robber on `points`: `dp[v] = max(dp[v−1], dp[v−2] + points[v])`.
**Go-to:** Buckets + House Robber, O(n + maxV) time, O(maxV) space

## Problem
Pick any `nums[i]` to earn its value; every element equal to `nums[i] − 1` or `nums[i] + 1` is then deleted. Repeat as you like. Return the maximum total points. [LeetCode](https://leetcode.com/problems/delete-and-earn/)

**Examples:**
```
Input:  nums = [3,4,2]
Output: 6
Why:    Take 4 (deletes 3), then 2: 4 + 2.

Input:  nums = [2,2,3,3,3,4]
Output: 9
Why:    Take all three 3s (deletes the 2s and the 4).
```

**Constraints:**
- 1 ≤ n ≤ 2·10⁴; 1 ≤ nums[i] ≤ 10⁴.

## Hints
<details><summary>Hint 1</summary>
If you take one copy of a value, should you take the others too?
</details>
<details><summary>Hint 2</summary>
Yes, the neighbours are already gone. So each distinct value is a single "house" worth v · count. Which values conflict?
</details>
<details><summary>Hint 3</summary>
Values v and v + 1 conflict. Lay out points[0..max] and run House Robber: dp[v] = max(dp[v−1], dp[v−2] + points[v]).
</details>

## Clarifying Questions
- Does taking v delete other copies of v? (No, only v ± 1; you then take the other copies too.)
- Value range? (Up to 10⁴, so an array indexed by value is fine.)
- Negative values? (No.)

## Example Walkthrough
Example 2: points = [0, 0, 4, 9, 4]. House Robber: dp = 0, 0, 4, max(4, 0 + 9) = 9, max(9, 4 + 4) = 9 → 9.

## Approaches

### 1. Sort Distinct Values + Robber with Gap Check: O(n log n) time, O(n) space
Walk distinct values in order. If the current value is exactly previous + 1, use the robber recurrence; otherwise there's no conflict, so add freely. Good when values are huge but few.

### 2. Value Buckets + House Robber ⭐ Go-to: O(n + maxV) time, O(maxV) space
**Why it's the go-to:** a direct reduction to a known problem, two rolling variables.

## Dry Run (Approach 2)
nums = [3,4,2] → points = [0,0,2,3,4].

| v | points[v] | take = prev2 + points | skip = prev1 | dp[v] |
|---|-----------|-----------------------|--------------|-------|
| 1 | 0 | 0 | 0 | 0 |
| 2 | 2 | 0 + 2 = 2 | 0 | 2 |
| 3 | 3 | 0 + 3 = 3 | 2 | 3 |
| 4 | 4 | 2 + 4 = 6 | 3 | **6** |

## Edge Case Check
- One element → its value. ✅
- All equal → v · n. ✅
- Values with gaps (1, 3, 5) → all taken (no conflicts). ✅

## ⚠️ Pitfalls
- **Treating copies separately:** taking v once and not the other copies loses points for nothing.
- **Running robber on the original array order:** the conflict is by value, not by index.
- **Bucket array sized n instead of max value + 1.**

## 🎯 What the Interviewer Wants
- Spotting the House Robber reduction quickly.
- Explaining why all copies of a value go together.

## Follow-ups
- **The base problem:** [LC 0198 House Robber](../03-0198-house-robber/)
- **Circle:** [LC 0213 House Robber II](../04-0213-house-robber-ii/)
- **Tree:** [LC 0337 House Robber III](../06-0337-house-robber-iii/)
