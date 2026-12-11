---
number: 524
title: Longest Word in Dictionary through Deleting
difficulty: Medium
topic: Two Pointers
pattern: Subsequence check per word, keep the best
link: https://leetcode.com/problems/longest-word-in-dictionary-through-deleting/
lists: [Interview Extras]
followup_of: ["0392 Is Subsequence"]
related: ["0392 Is Subsequence", "0792 Number of Matching Subsequences", "1055 Shortest Way to Form String"]
---

# 0524. Longest Word in Dictionary through Deleting

## ⚡ 30-Second Summary
**Pattern:** Is Subsequence, run once per dictionary word
**Key insight:** A word can be formed by deleting letters from s exactly when it is a subsequence of s, which a two-pointer scan checks in O(|s|). Check every word and keep the best by (longer, then lexicographically smaller). No sorting is needed: compare each candidate with the current best.
**Go-to:** One pass with a running best, O(n · |s|) time, O(1) extra space

## Problem
Given a string s and a list of words, return the longest word that can be obtained by deleting some characters of s. Break ties by the lexicographically smallest word; return "" if no word works. [LeetCode](https://leetcode.com/problems/longest-word-in-dictionary-through-deleting/)

**Examples:**
```
Input:  s = "abpcplea", dictionary = ["ale","apple","monkey","plea"]
Output: "apple"
Why:    "apple" fits inside s in order and is the longest word that does.

Input:  s = "abpcplea", dictionary = ["a","b","c"]
Output: "a"
Why:    All three fit, all have length 1, and "a" is smallest.
```

**Constraints:**
- 1 ≤ |s| ≤ 1000; up to 1000 words of length ≤ 1000; lowercase letters.

## Hints
<details><summary>Hint 1</summary>
"Obtained by deleting characters" is another way of saying what?
</details>
<details><summary>Hint 2</summary>
The word is a subsequence of s. How do you check that in one pass?
</details>
<details><summary>Hint 3</summary>
Two pointers: advance in the word only when its current char matches s[i]. Do it for each word, and keep it if it's longer, or equally long and smaller, than the best so far.
</details>

## Clarifying Questions
- Ties: longest first, then lexicographically smallest? (Yes.)
- Can the dictionary contain duplicates? (Yes; it doesn't change the answer.)
- What if nothing matches? (Return "".)

## Example Walkthrough
Example 1: "ale" ✓ (best = "ale"), "apple" ✓ and longer (best = "apple"), "monkey" ✗, "plea" ✓ but shorter. Answer "apple".

## Approaches

### 1. Sort, Then Take the First Match: O(n log n · L + n · |s|) time, O(log n) space
Sort words by (length descending, word ascending); return the first one that's a subsequence of s.

### 2. One Pass with a Running Best ⭐ Go-to: O(n · (|s| + L)) time, O(1) extra space
Check each word; replace the best when the new word wins the tie-break.
**Why it's the go-to:** no sort, and the tie-break is a single comparison. For many words against one long s, precompute a next-occurrence table (as in LC 792) so each check costs O(word length).

## Dry Run (Approach 2)
s = "bab", dictionary = ["ba", "ab", "a"].

| word | subsequence? | best after |
|------|--------------|------------|
| "ba" | b(0) a(1) ✓ | "ba" |
| "ab" | a(1) b(2) ✓; same length, "ab" < "ba" | "ab" |
| "a" | ✓ but shorter | **"ab"** |

## Edge Case Check
- No word fits → "". ✅
- Word longer than s → the subsequence check fails naturally. ✅
- Duplicate words → equal comparisons, no change. ✅

## ⚠️ Pitfalls
- **Wrong tie-break:** the smaller word wins only between words of equal length.
- **Checking with `find` from scratch per char** instead of one forward pointer: that can match letters out of order.
- **Sorting with a broken comparator** in C++ (not a strict weak ordering) is undefined behaviour; the running-best version avoids it.

## 🎯 What the Interviewer Wants
- Recognising "delete characters" = subsequence and reusing the two-pointer check.
- A clean tie-break and the next-occurrence table as a scaling follow-up.

## Follow-ups
- **The single check:** [LC 0392 Is Subsequence](../06-0392-is-subsequence/)
- **Many words against one string:** [LC 0792 Number of Matching Subsequences](../22-0792-number-of-matching-subsequences/)
- **Cover a target with repeated passes over s:** [LC 1055 Shortest Way to Form String](../17-1055-shortest-way-to-form-string/)
