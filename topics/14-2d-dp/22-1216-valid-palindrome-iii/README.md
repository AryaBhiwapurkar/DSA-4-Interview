---
number: 1216
title: Valid Palindrome III
difficulty: Hard
topic: 2-D Dynamic Programming
pattern: Interval DP: min deletions to a palindrome ≤ k
link: https://leetcode.com/problems/valid-palindrome-iii/
lists: [Interview Extras]
followup_of: ["0680 Valid Palindrome II"]
related: ["0680 Valid Palindrome II", "0516 Longest Palindromic Subsequence", "1312 Minimum Insertion Steps to Make a String Palindrome"]
---

# 1216. Valid Palindrome III

## ⚡ 30-Second Summary
**Pattern:** Interval DP on deletions
**Key insight:** The fewest deletions that turn `s` into a palindrome is `n − LPS(s)` (keep the longest palindromic subsequence, delete the rest). So `s` is a k-palindrome iff that number is ≤ k. Compute it directly: `dp[i][j]` = deletions for `s[i..j]`; equal ends → `dp[i+1][j-1]`, else `1 + min(dp[i+1][j], dp[i][j-1])`. It's the same table as 1312 (an insertion mirrors a deletion).
**Go-to:** Interval DP, O(n²) time, O(n) space with one rolling row

## Problem
(LeetCode Premium.) Given a string `s` and an integer `k`, return true if `s` can become a palindrome by removing at most `k` characters. [LeetCode](https://leetcode.com/problems/valid-palindrome-iii/)

**Examples:**
```
Input:  s = "abcdeca", k = 2
Output: true
Why:    Remove 'b' and 'e' to get "acdca".

Input:  s = "abbababa", k = 1
Output: true
Why:    Remove the first 'b' to get "abababa".
```

**Constraints:**
- 1 ≤ n ≤ 1000; 1 ≤ k ≤ n; lowercase letters.

## Hints
<details><summary>Hint 1</summary>
0680 allowed one deletion and used two pointers with one branch. Why does branching blow up for larger k?
</details>
<details><summary>Hint 2</summary>
Instead of tracking the budget, compute the minimum deletions needed and compare it with k. What's that minimum in terms of a subsequence?
</details>
<details><summary>Hint 3</summary>
min deletions = n − longest palindromic subsequence. Interval DP: dp[i][j] = s[i]==s[j] ? dp[i+1][j-1] : 1 + min(dp[i+1][j], dp[i][j-1]). Answer dp[0][n-1] ≤ k.
</details>

## Clarifying Questions
- Deletions only, from anywhere? (Yes.)
- Is "at most k" inclusive? (Yes.)
- n up to 1000: is O(n²) acceptable? (Yes, 10⁶ cells.)

## Example Walkthrough
"abcdeca": the longest palindromic subsequence is "acdca" (5), so 7 − 5 = 2 deletions are needed. 2 ≤ k = 2 → true.

## Approaches

### 1. Two Pointers with a Deletion Budget: O(2^k · n) time, O(k) space
Walk inward; on a mismatch, branch: delete the left or the right letter, spending one unit of k. Fine for small k (it's 0680 generalised), exponential in k.

### 2. Interval DP ⭐ Go-to: O(n²) time, O(n) space
Compute min deletions with the recurrence, then compare with k. A rolling row works because row i reads only row i + 1.
**Why it's the go-to:** polynomial regardless of k, and it's the same table as 0516 / 1312.

## Dry Run (Approach 2)
s = "abca" (k = 1).

| (i, j) | substring | rule | dp |
|--------|-----------|------|----|
| (1,2) | "bc" | b≠c → 1 + 0 | 1 |
| (0,1) | "ab" | 1 | 1 |
| (2,3) | "ca" | 1 | 1 |
| (0,3) | "abca" | a=a → dp[1][2] | **1** |

1 ≤ 1 → true.

## Edge Case Check
- k ≥ n − 1 → always true (keep one letter). ✅
- Already a palindrome → 0 deletions → true. ✅
- All distinct letters with k < n − 1 → false. ✅

## ⚠️ Pitfalls
- **Greedy single branch:** deleting only the left (or only the right) letter on every mismatch misses answers.
- **Rolling row overwrite:** in the 1-D version, save the old `dp[j-1]` (the diagonal) before you overwrite it.
- **Off-by-one in "at most":** compare with `<=`, not `<`.

## 🎯 What the Interviewer Wants
- Why the 0680 branching doesn't scale, and the switch to "min deletions ≤ k".
- The LPS / interval DP connection and an O(n) space version.

## Follow-ups
- **At most one deletion (two pointers):** [LC 0680 Valid Palindrome II](../../02-two-pointers/05-0680-valid-palindrome-ii/)
- **Insertions instead of deletions (same count):** [LC 1312 Minimum Insertion Steps to Make a String Palindrome](../21-1312-minimum-insertion-steps-to-make-a-string-palindrome/)
- **The LPS itself:** [LC 0516 Longest Palindromic Subsequence](../16-0516-longest-palindromic-subsequence/)
