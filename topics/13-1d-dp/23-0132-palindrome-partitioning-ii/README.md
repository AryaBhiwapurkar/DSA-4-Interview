---
number: 132
title: Palindrome Partitioning II
difficulty: Hard
topic: 1-D Dynamic Programming
pattern: Palindrome table + min-cuts DP over prefixes
link: https://leetcode.com/problems/palindrome-partitioning-ii/
lists: [Interview Extras]
followup_of: ["0131 Palindrome Partitioning"]
related: ["0131 Palindrome Partitioning", "0647 Palindromic Substrings", "0005 Longest Palindromic Substring"]
---

# 0132. Palindrome Partitioning II

## ⚡ 30-Second Summary
**Pattern:** Two DPs: "is s[j..i] a palindrome?" and "min cuts for prefix s[0..i]"
**Key insight:** `cuts[i]` = min cuts for `s[0..i]`. If `s[0..i]` is itself a palindrome, it's 0. Otherwise try every last piece `s[j..i]` that is a palindrome: `cuts[i] = min(cuts[j−1] + 1)`. Precompute palindromes with `pal[j][i] = s[j] == s[i] && (i − j < 2 || pal[j+1][i−1])` so each check is O(1).
**Go-to:** Palindrome table + cuts DP, O(n²) time, O(n²) space

## Problem
Return the minimum number of cuts needed to split a string so that every piece is a palindrome. [LeetCode](https://leetcode.com/problems/palindrome-partitioning-ii/)

**Examples:**
```
Input:  s = "aab"
Output: 1
Why:    "aa" | "b".

Input:  s = "a"
Output: 0
Why:    Already a palindrome.

Input:  s = "ab"
Output: 1
Why:    "a" | "b".
```

**Constraints:**
- 1 ≤ s.length ≤ 2000, so O(n²) is fine and O(n³) is not.

## Hints
<details><summary>Hint 1</summary>
Listing all partitions (0131) is exponential. What single number per prefix would be enough?
</details>
<details><summary>Hint 2</summary>
cuts[i] = min over the last palindromic piece s[j..i] of cuts[j−1] + 1. How do you make the palindrome check O(1)?
</details>
<details><summary>Hint 3</summary>
Fill pal[j][i] while sweeping i left to right and j from 0 to i: s[j] == s[i] and (i − j < 2 or pal[j+1][i−1]). In the same loop, when pal[j][i]: cuts[i] = 0 if j == 0, else min(cuts[i], cuts[j−1] + 1).
</details>

## Clarifying Questions
- Cuts or pieces? (Cuts = pieces − 1.)
- Single characters count as palindromes? (Yes, so the answer is at most n − 1.)
- Character set? (Lowercase letters.)

## Example Walkthrough
"aab": cuts[0] = 0 ("a"); cuts[1] = 0 ("aa" is a palindrome); cuts[2]: "aab" no, "ab" no, "b" yes → cuts[1] + 1 = 1.

## Approaches

### 1. Palindrome Table + Cuts DP ⭐ Go-to: O(n²) time, O(n²) space
As in the key insight; one double loop fills both tables.
**Why it's the go-to:** the two recurrences are easy to state and verify; O(n²) fits n = 2000.

### 2. Expand Around Centres: O(n²) time, O(n) space
For each centre, expand while the ends match; every palindrome `s[l..r]` found updates `cuts[r] = min(cuts[r], (l == 0 ? 0 : cuts[l−1] + 1))`. No table needed.

## Dry Run (Approach 1)
s = "abccbc".

| i | char | palindromes ending at i | cuts[i] |
|---|------|-------------------------|---------|
| 0 | a | "a" | 0 |
| 1 | b | "b" | 1 |
| 2 | c | "c" | 2 |
| 3 | c | "cc", "c" | 2 (cuts[1] + 1 via "cc") |
| 4 | b | "bccb", "b" | 1 (cuts[0] + 1 via "bccb") |
| 5 | c | "cbc", "c" | 2 ("cbc" gives cuts[2] + 1 = 3; "c" gives cuts[4] + 1 = 2) |

Answer **2**: "a" | "bccb" | "c".

## Edge Case Check
- Whole string is a palindrome → 0. ✅
- All distinct letters → n − 1. ✅
- Single character → 0. ✅

## ⚠️ Pitfalls
- **Checking palindromes on the fly:** an O(n) check inside the O(n²) loop makes O(n³), which is too slow for n = 2000.
- **Filling `pal` in the wrong order:** `pal[j][i]` needs `pal[j+1][i−1]`, so for a fixed i that is already filled when i grows left to right.
- **Off-by-one for pieces starting at 0:** that case is 0 cuts, not `cuts[−1] + 1`.
- **C++ memory:** a `vector<vector<bool>>` of 2000 × 2000 is fine; `int` would be 16 MB.

## 🎯 What the Interviewer Wants
- Moving from enumerating partitions to an optimisation DP.
- O(1) palindrome checks via a precomputed table, or the O(n)-space centre trick.

## Follow-ups
- **List every partition:** [LC 0131 Palindrome Partitioning](../../10-backtracking/11-0131-palindrome-partitioning/)
- **Count palindromic substrings (centre expansion):** [LC 0647 Palindromic Substrings](../14-0647-palindromic-substrings/)
- **Longest palindromic substring:** [LC 0005 Longest Palindromic Substring](../15-0005-longest-palindromic-substring/)
