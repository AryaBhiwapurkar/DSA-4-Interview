---
number: 583
title: Delete Operation for Two Strings
difficulty: Medium
topic: 2-D DP
pattern: LCS: answer = m + n − 2·LCS
link: https://leetcode.com/problems/delete-operation-for-two-strings/
lists: [Interview Extras]
followup_of: ["1143 Longest Common Subsequence"]
related: ["1143 Longest Common Subsequence", "0072 Edit Distance", "0712 Minimum ASCII Delete Sum for Two Strings"]
---

# 0583. Delete Operation for Two Strings

## ⚡ 30-Second Summary
**Pattern:** LCS in disguise
**Key insight:** Deleting from both strings until they're equal leaves a common subsequence. To delete as little as possible, keep the **longest** one. So the answer is `m + n − 2·LCS(a, b)`. A direct "delete distance" DP (edit distance with only deletions) gives the same number.
**Go-to:** LCS with a rolling row, O(mn) time, O(n) space

## Problem
Return the minimum number of single-character deletions (from either string) needed to make `word1` and `word2` equal. [LeetCode](https://leetcode.com/problems/delete-operation-for-two-strings/)

**Examples:**
```
Input:  word1 = "sea", word2 = "eat"
Output: 2
Why:    Delete 's' from "sea" and 't' from "eat"; both become "ea".

Input:  word1 = "leetcode", word2 = "etco"
Output: 4
Why:    Keep "etco" (in both), delete the other 4 letters of "leetcode".
```

**Constraints:**
- 1 ≤ m, n ≤ 500, lowercase letters.

## Hints
<details><summary>Hint 1</summary>
After all deletions, what is the remaining string relative to the two originals?
</details>
<details><summary>Hint 2</summary>
It's a common subsequence. Fewer deletions means a longer kept subsequence.
</details>
<details><summary>Hint 3</summary>
Compute LCS with the classic dp over prefixes; answer = m + n − 2·LCS.
</details>

## Clarifying Questions
- Only deletions (no inserts or replacements)? (Yes.)
- Can both strings be edited? (Yes.)
- Case-sensitive? (Lowercase only.)

## Example Walkthrough
"sea" vs "eat": LCS = "ea" (2). Deletions = 3 + 3 − 4 = 2.

## Approaches

### 1. Direct Delete-distance DP: O(mn) time, O(mn) space
`dp[i][j]` = deletions to equalise prefixes: equal chars → `dp[i-1][j-1]`, else `1 + min(dp[i-1][j], dp[i][j-1])`, base `dp[i][0] = i`, `dp[0][j] = j`.

### 2. LCS, Rolling Row ⭐ Go-to: O(mn) time, O(n) space
**Why it's the go-to:** reuses the LCS template from 1143 and the reduction is the insight they want to hear.

## Dry Run (Approach 2)
"sea" (rows) vs "eat" (cols), LCS table.

| | "" | e | a | t |
|---|---|---|---|---|
| "" | 0 | 0 | 0 | 0 |
| s | 0 | 0 | 0 | 0 |
| e | 0 | 1 | 1 | 1 |
| a | 0 | 1 | **2** | 2 |

LCS = 2 → 3 + 3 − 4 = **2**.

## Edge Case Check
- Identical strings → 0. ✅
- No common letters → m + n. ✅
- One string a subsequence of the other → difference in lengths. ✅

## ⚠️ Pitfalls
- **Forgetting the factor 2:** each kept character saves one deletion in **each** string.
- **Rolling row without the diagonal:** save `prev` (old dp[j-1]) before overwriting.
- **Base row/column in the direct DP:** dp[i][0] = i, not 0.

## 🎯 What the Interviewer Wants
- Spotting the LCS reduction quickly.
- Space optimisation to one row.

## Follow-ups
- **The base problem:** [LC 1143 Longest Common Subsequence](../13-1143-longest-common-subsequence/)
- **Insert / delete / replace:** [LC 0072 Edit Distance](../17-0072-edit-distance/)
- **Weighted deletions (ASCII cost):** [LC 0712 Minimum ASCII Delete Sum for Two Strings](../15-0712-minimum-ascii-delete-sum-for-two-strings/)
