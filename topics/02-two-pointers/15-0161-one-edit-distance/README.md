---
number: 161
title: One Edit Distance
difficulty: Medium
topic: Two Pointers
pattern: Scan both strings to the first mismatch, then compare the rest
link: https://leetcode.com/problems/one-edit-distance/
lists: [Interview Extras]
followup_of: ["0072 Edit Distance"]
related: ["0072 Edit Distance", "0680 Valid Palindrome II", "0392 Is Subsequence"]
---

# 0161. One Edit Distance

## ⚡ 30-Second Summary
**Pattern:** Two pointers with one allowed mismatch
**Key insight:** Make s the shorter string. If the lengths differ by more than 1, the answer is false. Walk to the first index where the strings differ. Equal lengths → the rest must match after **skipping one char in both** (replace). Lengths differ by one → the rest of s must match t **skipping one char in t** (insert). With no mismatch at all, the only valid case is t being exactly one char longer.
**Go-to:** Single scan, O(n) time, O(1) extra space

## Problem
(LeetCode Premium.) Return true if strings s and t are exactly one edit apart, where an edit inserts, deletes or replaces one character. Identical strings are zero edits apart, so they return false. [LeetCode](https://leetcode.com/problems/one-edit-distance/)

**Examples:**
```
Input:  s = "ab", t = "acb"
Output: true
Why:    Inserting 'c' into "ab" gives "acb".

Input:  s = "", t = ""
Output: false
Why:    The strings are already equal; zero edits is not one edit.
```

**Constraints:**
- 0 ≤ |s|, |t| ≤ 10⁴; any ASCII letters and digits.

## Hints
<details><summary>Hint 1</summary>
Full edit distance is O(mn). Do you need it to tell whether the distance is exactly 1?
</details>
<details><summary>Hint 2</summary>
Look at the length difference first. What edit is possible when lengths are equal? When they differ by one?
</details>
<details><summary>Hint 3</summary>
Find the first mismatch i. Equal lengths: compare s[i+1:] with t[i+1:]. t longer by one: compare s[i:] with t[i+1:]. No mismatch: true only if t is one char longer.
</details>

## Clarifying Questions
- Are identical strings "one edit apart"? (No → false.)
- Is the comparison case-sensitive? (Yes.)
- Can either string be empty? (Yes: "" and "a" → true.)

## Example Walkthrough
s = "ab", t = "acb": index 0 matches, index 1 has 'b' vs 'c'. The lengths differ by one, so compare s[1:] = "b" with t[2:] = "b" → equal → true.

## Approaches

### 1. Edit Distance DP: O(mn) time, O(mn) space
Fill the LC 72 table and check that the distance equals 1. Correct but far too heavy.

### 2. Single Scan ⭐ Go-to: O(n) time, O(1) extra space
Swap so |s| ≤ |t|, reject a gap > 1, scan to the first mismatch, then compare the tails.
**Why it's the go-to:** linear, and the three cases (replace, insert, no mismatch) map directly to a few lines of code.

## Dry Run (Approach 2)
s = "abc", t = "abd" (equal lengths).

| i | s[i] | t[i] | action |
|---|------|------|--------|
| 0 | a | a | match |
| 1 | b | b | match |
| 2 | c | d | mismatch, equal lengths → compare s[3:] = "" with t[3:] = "" → **true** |

## Edge Case Check
- s == t → no mismatch and equal lengths → false. ✅
- "" vs "a" → no mismatch, t longer by one → true. ✅
- Lengths differ by 2 → rejected up front. ✅

## ⚠️ Pitfalls
- **Returning true for equal strings:** the no-mismatch case is true only when |t| = |s| + 1.
- **Forgetting to swap** so s is the shorter string; otherwise the insert case needs two branches.
- **Building substrings in a loop** in C++ (`substr` per comparison is fine once, but don't do it inside the scan).

## 🎯 What the Interviewer Wants
- Not reaching for the O(mn) DP when only "distance == 1" is asked.
- Clean handling of the three cases with no off-by-one errors.

## Follow-ups
- **The full distance:** [LC 0072 Edit Distance](../../14-2d-dp/17-0072-edit-distance/)
- **One deletion allowed, for a palindrome:** [LC 0680 Valid Palindrome II](../05-0680-valid-palindrome-ii/)
- **One pointer per string:** [LC 0392 Is Subsequence](../06-0392-is-subsequence/)
