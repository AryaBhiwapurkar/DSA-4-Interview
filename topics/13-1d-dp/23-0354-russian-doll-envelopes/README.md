---
number: 354
title: Russian Doll Envelopes
difficulty: Hard
topic: 1-D DP
pattern: Sort (w asc, h desc) then LIS on heights with binary search
link: https://leetcode.com/problems/russian-doll-envelopes/
lists: [Interview Extras]
followup_of: ["0300 Longest Increasing Subsequence"]
related: ["0300 Longest Increasing Subsequence", "0673 Number of Longest Increasing Subsequence", "0646 Maximum Length of Pair Chain"]
---

# 0354. Russian Doll Envelopes

## ⚡ 30-Second Summary
**Pattern:** 2-D nesting → 1-D LIS
**Key insight:** Sort by width ascending, and for **equal widths by height descending**. Now any strictly increasing run of heights automatically has strictly increasing widths: equal-width envelopes appear in decreasing height order, so at most one of them can be in an increasing sequence. The answer is the LIS of the heights, in O(n log n) with the tails + `lower_bound` trick.
**Go-to:** Sort + LIS with binary search, O(n log n) time, O(n) space

## Problem
Envelope [w, h] fits inside another only if both its width and height are strictly smaller. Return the maximum number of envelopes you can nest (no rotation). [LeetCode](https://leetcode.com/problems/russian-doll-envelopes/)

**Examples:**
```
Input:  envelopes = [[5,4],[6,4],[6,7],[2,3]]
Output: 3
Why:    [2,3] → [5,4] → [6,7].

Input:  envelopes = [[1,1],[1,1],[1,1]]
Output: 1
Why:    Identical envelopes can't nest.
```

**Constraints:**
- 1 ≤ n ≤ 10⁵, so O(n²) times out; need O(n log n).

## Hints
<details><summary>Hint 1</summary>
If envelopes were sorted by width, what would remain to solve on the heights?
</details>
<details><summary>Hint 2</summary>
LIS on heights. But two envelopes with the same width must not both be picked. How can the sort order prevent that?
</details>
<details><summary>Hint 3</summary>
Sort equal widths by height descending, so they can never form an increasing pair. Then LIS on heights with tails + lower_bound.
</details>

## Clarifying Questions
- Strictly smaller in both dimensions? (Yes.)
- Rotation allowed? (No.)
- n up to? (10⁵, so O(n log n).)

## Example Walkthrough
Example 1 sorted: [2,3], [5,4], [6,7], [6,4]. Heights 3, 4, 7, 4. Tails grow to [3,4,7]; the last 4 lands on the existing 4 (`lower_bound` index 1), so it can't extend anything. Strict LIS 3, 4, 7 → 3. Had [6,4] come before [6,7], heights 4 → 7 would wrongly nest two width-6 envelopes.

## Approaches

### 1. Sort + O(n²) DP: O(n²) time, O(n) space
Sort by width, then `dp[i] = 1 + max dp[j]` over j with both dimensions strictly smaller. Correct, but times out at 10⁵.

### 2. Sort (w asc, h desc) + LIS with Binary Search ⭐ Go-to: O(n log n) time, O(n) space
**Why it's the go-to:** the only approach that passes; the sort trick is the whole problem.

## Dry Run (Approach 2)
[[1,3],[3,5],[6,7],[6,8],[8,4],[9,5]] → sorted [1,3],[3,5],[6,8],[6,7],[8,4],[9,5]; heights 3,5,8,7,4,5.

| h | lower_bound position | tails after |
|---|----------------------|-------------|
| 3 | 0 (append) | [3] |
| 5 | 1 (append) | [3,5] |
| 8 | 2 (append) | [3,5,8] |
| 7 | 2 (replace 8) | [3,5,7] |
| 4 | 1 (replace 5) | [3,4,7] |
| 5 | 2 (replace 7) | [3,4,5] |

Length **3** (e.g. [1,3] → [3,5] → [6,7]).

## Edge Case Check
- One envelope → 1. ✅
- All the same width → 1 (descending heights). ✅
- All identical → 1 (`lower_bound` replaces instead of appending). ✅

## ⚠️ Pitfalls
- **Sorting equal widths by height ascending:** then [6,4] → [6,7] would count as a nest.
- **`upper_bound` instead of `lower_bound`:** that computes non-decreasing LIS, so equal heights would nest.
- **C++ comparator:** `a[0] != b[0] ? a[0] < b[0] : a[1] > b[1]`; it must be a strict weak ordering (no `<=`).

## 🎯 What the Interviewer Wants
- Reducing 2-D to 1-D with the tie-breaking sort, and explaining why it works.
- O(n log n) LIS.

## Follow-ups
- **The 1-D building block:** [LC 0300 Longest Increasing Subsequence](../17-0300-longest-increasing-subsequence/)
- **Count the longest chains:** [LC 0673 Number of Longest Increasing Subsequence](../18-0673-number-of-longest-increasing-subsequence/)
- **Pairs chained by a < c (greedy):** [LC 0646 Maximum Length of Pair Chain](../../16-intervals/08-0646-maximum-length-of-pair-chain/)
