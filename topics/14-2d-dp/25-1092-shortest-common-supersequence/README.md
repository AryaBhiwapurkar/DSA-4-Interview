---
number: 1092
title: Shortest Common Supersequence
difficulty: Hard
topic: 2-D Dynamic Programming
pattern: LCS table + backtrack to build the string
link: https://leetcode.com/problems/shortest-common-supersequence/
lists: [Interview Extras]
followup_of: ["1143 Longest Common Subsequence"]
related: ["1143 Longest Common Subsequence", "0583 Delete Operation for Two Strings", "0072 Edit Distance"]
---

# 1092. Shortest Common Supersequence

## ⚡ 30-Second Summary
**Pattern:** Reconstruct a string from an LCS table
**Key insight:** The shortest string containing both `a` and `b` as subsequences writes the LCS characters **once** and every other character once, so its length is `m + n − LCS`. To build it, walk the LCS table: on a match, emit the shared character and move both pointers; otherwise emit the character from the side whose skip keeps the larger LCS. When one string runs out, append the rest of the other.
**Go-to:** LCS table on suffixes + forward walk, O(m·n) time, O(m·n) space

## Problem
Given two strings, return a shortest string that has both of them as subsequences. Any valid answer is accepted. [LeetCode](https://leetcode.com/problems/shortest-common-supersequence/)

**Examples:**
```
Input:  str1 = "abac", str2 = "cab"
Output: "cabac"
Why:    Drop the leading c to get "abac"; drop the last two letters to get "cab". 4 + 3 − LCS("ab") 2 = 5.

Input:  str1 = "aaaaaaaa", str2 = "aaaaaaaa"
Output: "aaaaaaaa"
Why:    Identical strings: the string itself is the answer.
```

**Constraints:**
- 1 ≤ m, n ≤ 1000; lowercase letters. Any shortest answer is accepted.

## Hints
<details><summary>Hint 1</summary>
Which characters can be shared between the two strings in the answer, and how long must the answer be?
</details>
<details><summary>Hint 2</summary>
Shared characters must appear in the same order in both strings: that's a common subsequence. Sharing the longest one gives length m + n − LCS. How do you recover the actual string?
</details>
<details><summary>Hint 3</summary>
Build lcs[i][j] for suffixes a[i:], b[j:]. Walk i, j from 0: equal chars → emit once, advance both; else emit a[i] if lcs[i+1][j] ≥ lcs[i][j+1] (advance i), otherwise emit b[j] (advance j). Append the leftovers.
</details>

## Clarifying Questions
- Return the string or the length? (The string; any shortest one is fine.)
- Can the strings be identical or one contain the other? (Yes: then the longer one is the answer.)
- Only lowercase letters? (Yes.)

## Example Walkthrough
"abac" vs "cab": a ≠ c, and skipping 'c' from "cab" keeps a bigger LCS ("ab") than skipping 'a' from "abac", so emit 'c'. Then a = a, emit 'a'; b = b, emit 'b'. "cab" is used up, so append "ac". Result "cabac".

## Approaches

### 1. DP Over Suffix Strings: O(m·n·(m+n)) time, O(m·n·(m+n)) space
`scs[i][j]` stores the actual shortest string for `a[i:]`, `b[j:]`: match → `a[i] + scs[i+1][j+1]`, else the shorter of `a[i] + scs[i+1][j]` and `b[j] + scs[i][j+1]`. Correct but copies strings in every cell.

### 2. LCS Table + Walk ⭐ Go-to: O(m·n) time, O(m·n) space
Store only LCS lengths, then rebuild the string in one O(m + n) walk.
**Why it's the go-to:** it reuses the LCS template and stays O(m·n); approach 1 is the same recurrence with strings instead of numbers.

## Dry Run (Approach 2)
a = "abac", b = "cab". lcs[i][j] = LCS(a[i:], b[j:]).

| i | j | a[i] | b[j] | compare | emit | result so far |
|---|---|------|------|---------|------|---------------|
| 0 | 0 | a | c | lcs[1][0] = 1 < lcs[0][1] = 2 | c | c |
| 0 | 1 | a | a | match | a | ca |
| 1 | 2 | b | b | match | b | cab |
| 2 | 3 | a | – | b used up | ac | **cabac** |

## Edge Case Check
- Identical strings → the string itself. ✅
- No common letters → a + b (length m + n). ✅
- One string is a subsequence of the other → the longer string. ✅

## ⚠️ Pitfalls
- **Forgetting the leftovers** once one pointer reaches the end.
- **Emitting a matched character twice:** on a match advance both pointers and emit once.
- **Prefix table walked forward:** a prefix-based table must be walked backwards (then reversed); suffix tables walk forwards. Don't mix them.
- **Python string concatenation in a loop:** collect characters in a list and `"".join` at the end.

## 🎯 What the Interviewer Wants
- The length formula m + n − LCS and why it is optimal.
- Reconstruction from a DP table, not just the number.

## Follow-ups
- **Just the LCS length:** [LC 1143 Longest Common Subsequence](../13-1143-longest-common-subsequence/)
- **Deletions to make two strings equal (m + n − 2·LCS):** [LC 0583 Delete Operation for Two Strings](../14-0583-delete-operation-for-two-strings/)
- **Insert, delete and replace:** [LC 0072 Edit Distance](../17-0072-edit-distance/)
