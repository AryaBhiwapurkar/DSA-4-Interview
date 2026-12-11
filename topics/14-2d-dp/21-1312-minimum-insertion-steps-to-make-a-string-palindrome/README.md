---
number: 1312
title: Minimum Insertion Steps to Make a String Palindrome
difficulty: Hard
topic: 2-D Dynamic Programming
pattern: Interval DP on (i, j); equals n − longest palindromic subsequence
link: https://leetcode.com/problems/minimum-insertion-steps-to-make-a-string-palindrome/
lists: [Interview Extras]
followup_of: ["0516 Longest Palindromic Subsequence"]
related: ["0516 Longest Palindromic Subsequence", "1216 Valid Palindrome III", "1143 Longest Common Subsequence"]
---

# 1312. Minimum Insertion Steps to Make a String Palindrome

## ⚡ 30-Second Summary
**Pattern:** Interval DP / LPS reduction
**Key insight:** Letters that already form a palindromic subsequence can stay; every other letter needs a mirror partner inserted. So the answer is `n − LPS(s)`. Directly as interval DP: `dp[i][j]` = insertions for `s[i..j]`; if the ends match, `dp[i+1][j-1]`; otherwise `1 + min(dp[i+1][j], dp[i][j-1])` (insert a partner for one end).
**Go-to:** Interval DP, O(n²) time, O(n²) space

## Problem
In one step you may insert any character anywhere in the string. Return the minimum number of steps to make `s` a palindrome. [LeetCode](https://leetcode.com/problems/minimum-insertion-steps-to-make-a-string-palindrome/)

**Examples:**
```
Input:  s = "zzazz"
Output: 0
Why:    Already a palindrome.

Input:  s = "mbadm"
Output: 2
Why:    The ends match (m…m); the middle "bad" needs 2 insertions, e.g. "mbdadbm".

Input:  s = "leetcode"
Output: 5
Why:    The longest palindromic subsequence is "eee" (length 3), so 8 − 3 = 5 letters need partners.
```

**Constraints:**
- 1 ≤ n ≤ 500; lowercase letters.

## Hints
<details><summary>Hint 1</summary>
Look at the first and last characters. If they're equal, what's left to fix?
</details>
<details><summary>Hint 2</summary>
If they differ, one of them must get a new partner inserted on the other side. Which subproblems remain?
</details>
<details><summary>Hint 3</summary>
dp[i][j] = s[i]==s[j] ? dp[i+1][j-1] : 1 + min(dp[i+1][j], dp[i][j-1]); dp[i][i] = 0. Equivalently n − LPS(s) = n − LCS(s, reverse(s)).
</details>

## Clarifying Questions
- Insertions only (no deletions or replacements)? (Yes.)
- Return the count or the palindrome? (The count.)
- Empty string? (n ≥ 1; a single letter needs 0.)

## Example Walkthrough
"mbadm": ends 'm' = 'm' → solve "bad". 'b' ≠ 'd' → 1 + min("ad", "ba") = 1 + 1 = 2.

## Approaches

### 1. n − LCS(s, reverse(s)): O(n²) time, O(n²) space
The LCS of a string and its reverse is its longest palindromic subsequence. Reuse the 1143 table.

### 2. Interval DP ⭐ Go-to: O(n²) time, O(n²) space
The recurrence above, filled by increasing interval length (or i from n−1 down).
**Why it's the go-to:** it models the insertion decision directly and is short to code.

## Dry Run (Approach 2)
s = "mbadm" (indices 0..4).

| (i, j) | substring | rule | dp |
|--------|-----------|------|----|
| (1,2) | "ba" | b≠a → 1 + min(0, 0) | 1 |
| (2,3) | "ad" | a≠d → 1 | 1 |
| (1,3) | "bad" | b≠d → 1 + min(dp[2][3], dp[1][2]) | 2 |
| (0,4) | "mbadm" | m=m → dp[1][3] | **2** |

## Edge Case Check
- Single character → 0. ✅
- All distinct letters → n − 1. ✅
- Already a palindrome → 0. ✅

## ⚠️ Pitfalls
- **Fill order:** dp[i][j] needs dp[i+1][…], so loop i downward (or by length).
- **Empty inner interval:** when j = i + 1 and the ends match, dp[i+1][j−1] is an empty range = 0; make sure the table defaults to 0 there.
- **Greedy two-pointer:** inserting at the first mismatch without trying both sides gives wrong answers.

## 🎯 What the Interviewer Wants
- The n − LPS insight, or the direct interval recurrence.
- Correct fill order and O(n²) complexity.

## Follow-ups
- **The LPS itself:** [LC 0516 Longest Palindromic Subsequence](../16-0516-longest-palindromic-subsequence/)
- **Deletions with a budget k:** [LC 1216 Valid Palindrome III](../22-1216-valid-palindrome-iii/)
- **Only one deletion allowed:** [LC 0680 Valid Palindrome II](../../02-two-pointers/05-0680-valid-palindrome-ii/)
