---
number: 712
title: Minimum ASCII Delete Sum for Two Strings
difficulty: Medium
topic: 2-D Dynamic Programming
pattern: Prefix DP like edit distance, cost = ASCII of deleted char
link: https://leetcode.com/problems/minimum-ascii-delete-sum-for-two-strings/
lists: [Interview Extras]
followup_of: ["0583 Delete Operation for Two Strings"]
related: ["0583 Delete Operation for Two Strings", "1143 Longest Common Subsequence", "0072 Edit Distance"]
---

# 0712. Minimum ASCII Delete Sum for Two Strings

## ⚡ 30-Second Summary
**Pattern:** Two-string prefix DP with weighted deletions
**Key insight:** Same shape as 0583, but each deletion costs the letter's ASCII value instead of 1. `dp[i][j]` = cheapest way to make `s1[:i]` and `s2[:j]` equal. If the last letters match, keep both: `dp[i-1][j-1]`. Otherwise delete one of them: `min(dp[i-1][j] + s1[i-1], dp[i][j-1] + s2[j-1])`. Row 0 / column 0 = delete everything.
**Go-to:** Bottom-up prefix DP, O(mn) time, O(mn) space (O(n) with a rolling row)

## Problem
Given two strings, delete characters from either so that they become equal. Return the minimum possible sum of the ASCII values of the deleted characters. [LeetCode](https://leetcode.com/problems/minimum-ascii-delete-sum-for-two-strings/)

**Examples:**
```
Input:  s1 = "sea", s2 = "eat"
Output: 231
Why:    Delete 's' (115) from "sea" and 't' (116) from "eat": both become "ea".

Input:  s1 = "delete", s2 = "leet"
Output: 403
Why:    Keeping "let" costs d+e+e (100+101+101) plus e (101) = 403, cheaper than keeping "eet".
```

**Constraints:**
- 1 ≤ length ≤ 1000; lowercase letters only. Max total 2000 · 122 fits in an int.

## Hints
<details><summary>Hint 1</summary>
0583 asked for the fewest deletions. What changes if each deletion has a different price?
</details>
<details><summary>Hint 2</summary>
Look at the last characters of the two prefixes. Either they match (keep both), or at least one of them must be deleted.
</details>
<details><summary>Hint 3</summary>
dp[i][j] = s1[i-1] == s2[j-1] ? dp[i-1][j-1] : min(dp[i-1][j] + ord(s1[i-1]), dp[i][j-1] + ord(s2[j-1])). Base: dp[i][0] = ASCII sum of s1[:i], dp[0][j] likewise.
</details>

## Clarifying Questions
- Can both strings end up empty? (Yes; then we pay the sum of everything.)
- Only deletions, no insertions or replacements? (Yes.)
- Character set? (Lowercase letters.)

## Example Walkthrough
"sea" vs "eat": the common part we keep should have the largest ASCII weight, not just the longest length. Keeping "ea" means deleting only 's' and 't': 115 + 116 = 231.

## Approaches

### 1. Plain Recursion on Prefixes: O(2^(m+n)) time, O(m + n) space
`solve(i, j)` applies the same recurrence without memo. Exponential on mismatching strings.

### 2. Bottom-up Prefix DP ⭐ Go-to: O(mn) time, O(mn) space
Fill the table row by row with the recurrence above.
**Why it's the go-to:** it's edit distance with weights; one table, no tricks. (Equivalent view: total ASCII − 2 × max-weight common subsequence.)

## Dry Run (Approach 2)
s1 = "sea", s2 = "eat". Rows i (s1 prefix), columns j (s2 prefix).

| | "" | e | a | t |
|---|---|---|---|---|
| "" | 0 | 101 | 198 | 314 |
| s | 115 | 216 | 313 | 429 |
| e | 216 | **115** (e = e) | 212 | 328 |
| a | 313 | 212 | **115** (a = a) | **231** |

dp[3][3] = min(dp[2][3] + 'a', dp[3][2] + 't') = min(328 + 97, 115 + 116) = **231**.

## Edge Case Check
- Equal strings → 0. ✅
- No common letters → sum of both strings. ✅
- One string a subsequence of the other → sum of the extra letters. ✅

## ⚠️ Pitfalls
- **Maximising LCS length instead of weight:** the longest common subsequence isn't always the cheapest to keep ("delete"/"leet").
- **Base row/column:** they're prefix ASCII sums, not 0.
- **Python `ord` vs C++ `char`:** in C++ a `char` adds as its ASCII code automatically; in Python call `ord(c)`.

## 🎯 What the Interviewer Wants
- Spotting the LCS / edit-distance family and adapting the cost.
- A correct base row and column.

## Follow-ups
- **Unit cost per deletion:** [LC 0583 Delete Operation for Two Strings](../14-0583-delete-operation-for-two-strings/)
- **The underlying table:** [LC 1143 Longest Common Subsequence](../13-1143-longest-common-subsequence/)
- **Insert / delete / replace:** [LC 0072 Edit Distance](../17-0072-edit-distance/)
