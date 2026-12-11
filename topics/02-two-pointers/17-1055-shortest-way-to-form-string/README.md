---
number: 1055
title: Shortest Way to Form String
difficulty: Medium
topic: Two Pointers
pattern: Greedy passes over source, each matching as much of target as possible
link: https://leetcode.com/problems/shortest-way-to-form-string/
lists: [Interview Extras]
followup_of: ["0392 Is Subsequence"]
related: ["0392 Is Subsequence", "0524 Longest Word in Dictionary through Deleting", "0792 Number of Matching Subsequences"]
---

# 1055. Shortest Way to Form String

## ⚡ 30-Second Summary
**Pattern:** Repeated Is Subsequence scans, greedy
**Key insight:** Each subsequence of source we use is one left-to-right pass over source. Greedily matching as many target characters as possible in each pass is optimal: stopping a pass early never helps a later pass. If a whole pass matches nothing, the next target char isn't in source → −1.
**Go-to:** Greedy passes, O(|source| · |target|) time, O(1) space

## Problem
(LeetCode Premium.) Return the minimum number of subsequences of `source` whose concatenation equals `target`, or −1 if that's impossible. [LeetCode](https://leetcode.com/problems/shortest-way-to-form-string/)

**Examples:**
```
Input:  source = "abc", target = "abcbc"
Output: 2
Why:    "abc" + "bc", both subsequences of "abc".

Input:  source = "abc", target = "acdbc"
Output: -1
Why:    'd' never appears in source.

Input:  source = "xyz", target = "xzyxz"
Output: 3
Why:    "xz" + "y" + "xz"; 'y' can't follow 'z' inside one pass.
```

**Constraints:**
- 1 ≤ |source|, |target| ≤ 1000; lowercase letters.

## Hints
<details><summary>Hint 1</summary>
What does one subsequence of source look like when you build it while walking source left to right?
</details>
<details><summary>Hint 2</summary>
It's one pass over source. In each pass, should you take every target char you can, or ever skip one on purpose?
</details>
<details><summary>Hint 3</summary>
Take greedily. Loop: one pass over source advancing a target pointer on matches; count passes; if a pass doesn't advance the pointer, return −1.
</details>

## Clarifying Questions
- Is a subsequence allowed to skip characters of source? (Yes, that's what subsequence means.)
- What if target has a char that's not in source? (Return −1.)
- Can source be used any number of times? (Yes; minimise the count.)

## Example Walkthrough
Example 3: pass 1 over "xyz" matches x, then z (y is skipped since target wants z) → "xz". Pass 2 matches y. Pass 3 matches x, z. Total 3.

## Approaches

### 1. Greedy Passes ⭐ Go-to: O(|source| · |target|) time, O(1) space
Repeat passes over source while matching target greedily; −1 if a pass makes no progress.
**Why it's the go-to:** five lines, provably optimal, and fast enough for the limits.

### 2. Next-occurrence Table: O(26 · |source| + |target|) time, O(26 · |source|) space
`nxt[i][c]` = first index ≥ i where c appears in source. Jump straight to the next match; when there's none, start a new pass from index 0.

## Dry Run (Approach 1)
source = "abc", target = "abcbc".

| pass | matched in this pass | target pointer after |
|------|----------------------|----------------------|
| 1 | a, b, c | 3 |
| 2 | b, c (a skipped) | 5 = end → **2** |

## Edge Case Check
- target char missing from source → a pass with no progress → −1. ✅
- target == source → 1. ✅
- target is one letter repeated, source has it once → |target| passes. ✅

## ⚠️ Pitfalls
- **Forgetting the no-progress check** turns a missing letter into an infinite loop.
- **Counting the last partial pass:** every pass that matched something counts, including the last one.
- **Pre-checking letters with a set is optional,** but the progress check already covers it.

## 🎯 What the Interviewer Wants
- Seeing each subsequence as one pass and arguing why greedy is optimal.
- The next-occurrence table as the speed-up follow-up.

## Follow-ups
- **The single check:** [LC 0392 Is Subsequence](../06-0392-is-subsequence/)
- **Best word that fits in one pass:** [LC 0524 Longest Word in Dictionary through Deleting](../16-0524-longest-word-in-dictionary-through-deleting/)
- **Many words, waiting buckets:** [LC 0792 Number of Matching Subsequences](../22-0792-number-of-matching-subsequences/)
