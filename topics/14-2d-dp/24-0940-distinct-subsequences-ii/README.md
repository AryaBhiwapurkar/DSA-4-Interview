---
number: 940
title: Distinct Subsequences II
difficulty: Hard
topic: 2-D Dynamic Programming
pattern: Count distinct subsequences by last character
link: https://leetcode.com/problems/distinct-subsequences-ii/
lists: [Interview Extras]
followup_of: []
related: ["0115 Distinct Subsequences", "0091 Decode Ways", "1987 Number of Unique Good Subsequences"]
---

# 0940. Distinct Subsequences II

## ⚡ 30-Second Summary
**Pattern:** DP keyed by the last character (a 26 × n table, rolled into 26 counters)
**Key insight:** Let `end[c]` = number of distinct non-empty subsequences that **end with letter c**. When you read `c`, every distinct subsequence so far (plus the empty one) can be extended by `c`. So the new `end[c] = sum(end) + 1`. It **replaces** the old `end[c]` rather than adding to it, because those older ones are all re-created by the extension. That replacement is what removes duplicates. Answer = `sum(end)` mod 10⁹+7.
**Go-to:** 26 counters, O(26·n) time, O(1) space

## Problem
Count the distinct non-empty subsequences of a string, modulo 10⁹ + 7. [LeetCode](https://leetcode.com/problems/distinct-subsequences-ii/)

**Examples:**
```
Input:  s = "abc"
Output: 7
Why:    All letters differ, so every non-empty subset of positions is distinct: 2³ − 1.

Input:  s = "aba"
Output: 6
Why:    a, b, ab, ba, aa, aba: picking the first or the last 'a' alone gives the same "a".

Input:  s = "aaa"
Output: 3
Why:    Only a, aa, aaa.
```

**Constraints:**
- 1 ≤ n ≤ 2000; lowercase letters. Answer mod 10⁹ + 7.

## Hints
<details><summary>Hint 1</summary>
Without repeated letters the answer is 2ⁿ − 1. Where do duplicates come from?
</details>
<details><summary>Hint 2</summary>
Group subsequences by their last character. When you read a 'c', what are all the distinct subsequences that end with this c?
</details>
<details><summary>Hint 3</summary>
Every distinct subsequence so far, extended by c, plus "c" itself: end[c] = sum(end) + 1. Overwrite end[c] (the old ones are a subset of the new). Answer = sum(end).
</details>

## Clarifying Questions
- Count the empty subsequence? (No.)
- Distinct as strings, not as index sets? (Yes, as strings.)
- Modulo? (10⁹ + 7.)

## Example Walkthrough
"aba": read a → end[a] = 0 + 1 = 1 {a}. Read b → end[b] = 1 + 1 = 2 {ab, b}. Read a → end[a] = (1 + 2) + 1 = 4 {aa, aba, ba, a}, replacing the old {a}. Total 4 + 2 = 6.

## Approaches

### 1. Generate All Subsequences into a Set: O(2ⁿ · n) time, O(2ⁿ · n) space
Enumerate every index subset, insert the string into a set. Only works for tiny n; useful to check the DP.

### 2. Counts by Last Character ⭐ Go-to: O(26·n) time, O(1) space
`end[c] = (sum(end) + 1) mod M` for each character.
**Why it's the go-to:** a few lines, and the "overwrite, don't add" rule is the whole trick. (Keeping a running total makes it O(n).)

## Dry Run (Approach 2)
s = "abab".

| read | sum(end) before | new end[c] | end[a] | end[b] | total |
|------|-----------------|------------|--------|--------|-------|
| a | 0 | 1 | 1 | 0 | 1 |
| b | 1 | 2 | 1 | 2 | 3 |
| a | 3 | 4 | 4 | 2 | 6 |
| b | 6 | 7 | 4 | 7 | **11** |

Check: a, b, aa, ab, ba, bb, aab, aba, abb, bab, abab = 11.

## Edge Case Check
- All the same letter → n. ✅
- All distinct letters → 2ⁿ − 1 (mod). ✅
- n = 1 → 1. ✅

## ⚠️ Pitfalls
- **Adding to end[c] instead of overwriting:** double-counts the subsequences that the new c re-creates.
- **Negative values after mod subtraction** (in the running-total version): add M before taking `% M`.
- **C++ overflow:** sum 26 values below 10⁹+7 in `long long`.

## 🎯 What the Interviewer Wants
- Seeing where duplicates come from and grouping by last character.
- Explaining why the overwrite is correct.

## Follow-ups
- **Count occurrences of t as a subsequence of s:** [LC 0115 Distinct Subsequences](../23-0115-distinct-subsequences/)
- **Same counting with a "no leading zeros" rule:** [LC 1987 Number of Unique Good Subsequences](../../13-1d-dp/20-1987-number-of-unique-good-subsequences/)
- **Counting DP with a modulus:** [LC 0091 Decode Ways](../../13-1d-dp/07-0091-decode-ways/)
