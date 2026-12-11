---
number: 516
title: Longest Palindromic Subsequence
difficulty: Medium
topic: 2-D DP
pattern: Interval DP on (i, j), or LCS of s and reverse(s)
link: https://leetcode.com/problems/longest-palindromic-subsequence/
lists: [Interview Extras]
followup_of: ["1143 Longest Common Subsequence"]
related: ["1143 Longest Common Subsequence", "0005 Longest Palindromic Substring", "0647 Palindromic Substrings"]
---

# 0516. Longest Palindromic Subsequence

## ⚡ 30-Second Summary
**Pattern:** Interval DP over substrings
**Key insight:** `dp[i][j]` is the longest palindromic subsequence inside `s[i..j]`. If the ends match, they wrap the best inside: `2 + dp[i+1][j-1]`. If not, drop one end: `max(dp[i+1][j], dp[i][j-1])`. Fill i from the right so `i+1` rows are ready. Equivalently, it's the LCS of `s` and `reverse(s)`.
**Go-to:** Interval DP, O(n²) time, O(n) space with one rolling row

## Problem
Return the length of the longest subsequence of `s` (delete characters, keep the order) that reads the same both ways. [LeetCode](https://leetcode.com/problems/longest-palindromic-subsequence/)

**Examples:**
```
Input:  s = "bbbab"
Output: 4
Why:    Drop the 'a' to get "bbbb".

Input:  s = "cbbd"
Output: 2
Why:    "bb" is the best; no length-3 palindrome can be picked.
```

**Constraints:**
- 1 ≤ n ≤ 1000, lowercase letters.

## Hints
<details><summary>Hint 1</summary>
Subsequence, not substring: characters can be skipped. Think about the two ends of a range.
</details>
<details><summary>Hint 2</summary>
If s[i] == s[j], both ends can be the outer pair of the palindrome. If not, at least one of them is unused.
</details>
<details><summary>Hint 3</summary>
dp[i][j] = s[i]==s[j] ? 2 + dp[i+1][j-1] : max(dp[i+1][j], dp[i][j-1]); dp[i][i] = 1. Loop i from n-1 down, j from i+1 up.
</details>

## Clarifying Questions
- Subsequence (gaps allowed) or substring? (Subsequence.)
- Return the length or the string? (Length.)
- Empty string? (n ≥ 1.)

## Example Walkthrough
"bbbab": the ends 'b','b' match → 2 + best of "bba". In "bba" the ends differ → max("bb", "ba") = 2. Total 4.

## Approaches

### 1. Recursion over (i, j) without memo: O(2ⁿ) time, O(n) space
Try both drops on every mismatch.

### 2. LCS of s and reverse(s): O(n²) time, O(n²) space
Any palindromic subsequence is common to s and reverse(s), and the LCS length of the two equals the LPS length.

### 3. Interval DP ⭐ Go-to: O(n²) time, O(n) space
Direct recurrence on (i, j), rolling over i.
**Why it's the go-to:** the same interval template as 0005/0647/0312, and it explains itself.

## Dry Run (Approach 3)
s = "cbbd" (dp[i][j], only j ≥ i shown).

| i \ j | 0 c | 1 b | 2 b | 3 d |
|-------|-----|-----|-----|-----|
| 3 d | | | | 1 |
| 2 b | | | 1 | max(1,1) = 1 |
| 1 b | | 1 | b==b → 2 + 0 = 2 | max(dp[2][3]=1, dp[1][2]=2) = 2 |
| 0 c | 1 | max(1,1) = 1 | max(2,1) = 2 | max(dp[1][3]=2, dp[0][2]=2) = **2** |

## Edge Case Check
- One character → 1. ✅
- Already a palindrome → n. ✅
- All distinct → 1. ✅

## ⚠️ Pitfalls
- **Wrong loop order:** dp[i][j] needs row i+1, so i must go downwards.
- **Matching ends with j == i + 1:** inner range is empty → 2 + 0 (keep dp of an empty range = 0).
- **Rolling row:** save the old `dp[j-1]` (diagonal) before overwriting it.
- **Confusing with 0005:** substring needs contiguity and a different recurrence.

## 🎯 What the Interviewer Wants
- The match / mismatch recurrence and a correct fill order.
- Seeing the LCS-with-reverse equivalence.

## Follow-ups
- **Two-string version:** [LC 1143 Longest Common Subsequence](../13-1143-longest-common-subsequence/)
- **Contiguous palindrome:** [LC 0005 Longest Palindromic Substring](../../13-1d-dp/15-0005-longest-palindromic-substring/)
- **Min insertions to make a palindrome = n − LPS:** [LC 1312 Minimum Insertion Steps to Make a String Palindrome](../21-1312-minimum-insertion-steps-to-make-a-string-palindrome/)
