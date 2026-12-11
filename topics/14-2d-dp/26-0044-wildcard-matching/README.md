---
number: 44
title: Wildcard Matching
difficulty: Hard
topic: 2-D DP
pattern: Prefix DP over (i, j); `*` = skip it or eat one char
link: https://leetcode.com/problems/wildcard-matching/
lists: [Interview Extras]
followup_of: ["0010 Regular Expression Matching"]
related: ["0010 Regular Expression Matching", "0072 Edit Distance", "0115 Distinct Subsequences"]
---

# 0044. Wildcard Matching

## ⚡ 30-Second Summary
**Pattern:** Two-string prefix DP
**Key insight:** `dp[i][j]` = does `s[:i]` match `p[:j]`? A letter or `?` must consume one char: `dp[i−1][j−1]`. A `*` either matches nothing (`dp[i][j−1]`) or eats one more char and **stays** (`dp[i−1][j]`). That second transition is what lets one `*` cover any length without looping over lengths. Unlike 0010, `*` here stands alone; it doesn't modify the previous character.
**Go-to:** Bottom-up DP with two rows, O(mn) time, O(n) space

## Problem
Match string `s` against pattern `p`, where `?` matches any single character and `*` matches any sequence (including empty). The match must cover the whole string. [LeetCode](https://leetcode.com/problems/wildcard-matching/)

**Examples:**
```
Input:  s = "aa", p = "a"
Output: false
Why:    The pattern covers only one character.

Input:  s = "aa", p = "*"
Output: true
Why:    '*' swallows both letters.

Input:  s = "cb", p = "?a"
Output: false
Why:    '?' takes 'c', but 'a' doesn't match 'b'.
```

**Constraints:**
- 0 ≤ |s|, |p| ≤ 2000; s has lowercase letters; p has lowercase letters, `?`, `*`.

## Hints
<details><summary>Hint 1</summary>
Define a state on prefixes of both strings. What do the three kinds of pattern characters need?
</details>
<details><summary>Hint 2</summary>
For `*`, avoid trying every length. Can it consume just one character and remain available?
</details>
<details><summary>Hint 3</summary>
dp[i][j] = p[j−1]=='*' ? dp[i][j−1] || dp[i−1][j] : (p[j−1]=='?' || equal) && dp[i−1][j−1]. Base: dp[0][0] = true, dp[0][j] = dp[0][j−1] && p[j−1]=='*'.
</details>

## Clarifying Questions
- Whole-string match or substring? (Whole.)
- Does `*` repeat the previous char (regex) or match anything (glob)? (Anything.)
- Empty s or p? (Both allowed: "" matches only all-star patterns.)

## Example Walkthrough
s = "adceb", p = "*a*b": the first `*` matches "", 'a' = 'a', the second `*` eats "dce", 'b' = 'b' → true.

## Approaches

### 1. Memoised Recursion on (i, j): O(mn) time, O(mn) space
Same transitions, top-down. Deep recursion (up to m + n) can be a problem in Python.

### 2. Bottom-up DP, Two Rows ⭐ Go-to: O(mn) time, O(n) space
**Why it's the go-to:** mirrors 0010, easy to prove correct, no recursion.

### 3. Greedy with Star Backtracking: O(mn) worst case, O(1) space
Walk both strings; on `*` remember its position and the current s index. On a mismatch, return to just after the last `*` and let it eat one more char. Fast in practice; mention it as the space-optimal follow-up.

## Dry Run (Approach 2)
s = "ab", p = "*b". Rows i (s prefix), columns j (p prefix).

| i \ j | "" | * | b |
|-------|----|---|---|
| "" | T | T (star empty) | F |
| a | F | T (star eats 'a') | F ('b'≠'a') |
| ab | F | T | dp[1][1] = T and 'b'='b' → **T** |

## Edge Case Check
- s = "", p = "***" → true. ✅
- s = "abc", p = "" → false. ✅
- Pattern with no `*` → plain length + char check. ✅

## ⚠️ Pitfalls
- **Copying 0010's `*` logic:** here `*` doesn't pair with the previous character.
- **Base row:** dp[0][j] is true only while p[:j] is all stars.
- **Greedy without backtracking:** must rewind to the last `*` on mismatch, not fail.
- **Python recursion depth** with memo on 2000 × 2000: prefer bottom-up.

## 🎯 What the Interviewer Wants
- The `*` = "empty or eat one and stay" transition.
- Clean base cases; O(n) space or the greedy as a follow-up.

## Follow-ups
- **`.` and `*` as "zero or more of the previous":** [LC 0010 Regular Expression Matching](../27-0010-regular-expression-matching/)
- **Prefix DP on two strings:** [LC 0072 Edit Distance](../17-0072-edit-distance/)
- **Count matches instead of yes/no:** [LC 0115 Distinct Subsequences](../23-0115-distinct-subsequences/)
