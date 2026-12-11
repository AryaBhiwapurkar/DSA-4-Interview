---
number: 673
title: Number of Longest Increasing Subsequence
difficulty: Medium
topic: 1-D DP
pattern: LIS DP carrying (length, count) per index
link: https://leetcode.com/problems/number-of-longest-increasing-subsequence/
lists: [Interview Extras]
followup_of: ["0300 Longest Increasing Subsequence"]
related: ["0300 Longest Increasing Subsequence", "0354 Russian Doll Envelopes", "0115 Distinct Subsequences"]
---

# 0673. Number of Longest Increasing Subsequence

## ⚡ 30-Second Summary
**Pattern:** O(n²) LIS DP extended with a counter
**Key insight:** For each i keep `len[i]` (longest strictly increasing subsequence ending at i) and `cnt[i]` (how many have that length). For every j < i with `a[j] < a[i]`: if `len[j] + 1 > len[i]`, take over (`len = len[j] + 1`, `cnt = cnt[j]`); if it's equal, **add** (`cnt += cnt[j]`). The answer sums `cnt[i]` over all i where `len[i]` is the maximum.
**Go-to:** O(n²) DP with len + cnt, O(n²) time, O(n) space

## Problem
Return how many longest strictly increasing subsequences the array has. [LeetCode](https://leetcode.com/problems/number-of-longest-increasing-subsequence/)

**Examples:**
```
Input:  nums = [1,3,5,4,7]
Output: 2
Why:    Length 4 is the max, reached by 1,3,4,7 and 1,3,5,7.

Input:  nums = [2,2,2,2,2]
Output: 5
Why:    Strictly increasing means length 1; each element alone counts.
```

**Constraints:**
- 1 ≤ n ≤ 2000, so O(n²) = 4·10⁶ is fine.

## Hints
<details><summary>Hint 1</summary>
Start from the O(n²) LIS DP: len[i] = 1 + max len[j] over j < i with a[j] < a[i]. What extra information do you need to count?
</details>
<details><summary>Hint 2</summary>
How many subsequences of length len[i] end at i. Several j can give the same best length; their counts add up.
</details>
<details><summary>Hint 3</summary>
For each valid j: a longer length resets cnt[i] to cnt[j]; an equal length adds cnt[j]. Finally sum cnt[i] where len[i] is the global max.
</details>

## Clarifying Questions
- Strictly increasing? (Yes; equal values don't extend.)
- Do subsequences at different indices with the same values count separately? (Yes, they're distinct by position.)
- n up to? (2000, so O(n²) passes.)

## Example Walkthrough
[1,3,5,4,7]: len = [1,2,3,3,4]; cnt = [1,1,1,1,?]. For 7: j = 2 (5) gives len 4, cnt 1; j = 3 (4) also gives len 4 → cnt 1 + 1 = 2. Max len 4 appears once with cnt 2 → 2.

## Approaches

### 1. Enumerate Subsequences: O(2ⁿ · n) time, O(n) space
Try every subset, keep the increasing ones, tally by length. Only for tiny n.

### 2. O(n²) DP with len + cnt ⭐ Go-to: O(n²) time, O(n) space
**Why it's the go-to:** a small change to the LIS DP everyone knows. (O(n log n) exists with a segment tree / BIT over values storing (len, cnt) pairs, but it's rarely expected.)

## Dry Run (Approach 2)
nums = [1,2,4,3,5,4,7,2].

| i | a[i] | len[i] | cnt[i] | from |
|---|------|--------|--------|------|
| 0 | 1 | 1 | 1 | – |
| 1 | 2 | 2 | 1 | 1 |
| 2 | 4 | 3 | 1 | 2 |
| 3 | 3 | 3 | 1 | 2 |
| 4 | 5 | 4 | 2 | 4 (cnt 1) + 3 (cnt 1) |
| 5 | 4 | 4 | 1 | 3 |
| 6 | 7 | 5 | 3 | 5 (cnt 2) + 4 (cnt 1) |
| 7 | 2 | 2 | 1 | 1 |

Max len 5 → **3**.

## Edge Case Check
- One element → 1. ✅
- All equal → n. ✅
- Strictly increasing → 1. ✅
- Strictly decreasing → n (every single element). ✅

## ⚠️ Pitfalls
- **Resetting vs adding:** a strictly longer length **replaces** cnt; an equal length **adds**.
- **Summing only the last index's count:** the longest subsequences can end anywhere.
- **Using the O(n log n) tails array:** it gives the length but loses counts.

## 🎯 What the Interviewer Wants
- Extending a known DP with an extra state (count).
- Handling the replace-vs-add rule carefully.

## Follow-ups
- **Length only, O(n log n):** [LC 0300 Longest Increasing Subsequence](../17-0300-longest-increasing-subsequence/)
- **2-D LIS:** [LC 0354 Russian Doll Envelopes](../24-0354-russian-doll-envelopes/)
- **Counting subsequences matching a pattern:** [LC 0115 Distinct Subsequences](../../14-2d-dp/23-0115-distinct-subsequences/)
