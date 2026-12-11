---
number: 291
title: Word Pattern II
difficulty: Medium
topic: Backtracking
pattern: Backtracking a bijection: map + used set, try every split
link: https://leetcode.com/problems/word-pattern-ii/
lists: [Interview Extras]
followup_of: ["0290 Word Pattern"]
related: ["0290 Word Pattern", "0205 Isomorphic Strings", "0131 Palindrome Partitioning"]
---

# 0291. Word Pattern II

## ⚡ 30-Second Summary
**Pattern:** Partition backtracking while maintaining a bijection
**Key insight:** Walk the pattern. If the current letter already has a word, the string must continue with that exact word, so there's no branching. If not, try every possible next substring that isn't already taken by another letter (a used-set keeps the mapping one-to-one), recurse, and undo. Succeed when the pattern and the string end together.
**Go-to:** Backtracking with map + used set, exponential worst case, O(m + n) space

## Problem
(LeetCode Premium.) Does string s follow the pattern? Each pattern letter must map to a non-empty substring, distinct letters to distinct substrings, and concatenating the substrings in pattern order must give exactly s. [LeetCode](https://leetcode.com/problems/word-pattern-ii/)

**Examples:**
```
Input:  pattern = "abab", s = "redblueredblue"
Output: true
Why:    a → "red", b → "blue".

Input:  pattern = "aaaa", s = "asdasdasdasd"
Output: true
Why:    a → "asd".

Input:  pattern = "aabb", s = "xyzabcxzyabc"
Output: false
Why:    s would have to start with some word written twice ("aa"), and no prefix of s is a doubled word.
```

**Constraints:**
- 1 ≤ pattern.length, s.length ≤ 20; lowercase letters.

## Hints
<details><summary>Hint 1</summary>
In LC 290 the words were given by spaces. Here you don't know where words end. What can you do with small inputs?
</details>
<details><summary>Hint 2</summary>
Try every split. When a pattern letter is already mapped, is there any choice left?
</details>
<details><summary>Hint 3</summary>
No: s must continue with its word. For an unmapped letter, try each substring s[j..e] not yet used by another letter; assign it, recurse, undo. Success when both indices reach their ends.
</details>

## Clarifying Questions
- Must distinct letters map to distinct words? (Yes, a bijection.)
- Empty words allowed? (No.)
- Sizes? (≤ 20, so exponential search is fine.)

## Example Walkthrough
"abab", "redblueredblue": a tries "r", "re", "red", …; with a = "red", b tries "b", "bl", "blu", "blue"; with b = "blue", the third letter a must match "red" ✓ and the fourth b must match "blue" ✓ → true.

## Approaches

### 1. Try Every Cut, Then Verify: O(C(n−1, m−1) · n) time, O(m + n) space
Enumerate all ways to cut s into m non-empty pieces; check that the letter → piece mapping is a bijection.

### 2. Backtracking with Map + Used Set ⭐ Go-to: exponential worst case, much less in practice; O(m + n) space
Checks consistency as it goes: mapped letters force the next piece, and the used set blocks two letters from sharing a word.
**Why it's the go-to:** prunes immediately on conflict, and it's the expected answer.

## Dry Run (Approach 2)
pattern "ab", s "aa".

| letter | mapped? | try | used? | result |
|--------|---------|-----|-------|--------|
| a | no | "a" | no | a → "a"; next |
| b | no | "a" | **yes** (taken by a) | dead end |
| a | no | "aa" | no | a → "aa"; b has nothing left → fail |
| – | – | – | – | **false** |

## Edge Case Check
- Pattern longer than s → impossible (each word is non-empty). ✅
- One letter → always true (it maps to all of s). ✅
- Two letters forced to share a word → rejected by the used set. ✅

## ⚠️ Pitfalls
- **Forgetting the reverse check:** without the used set, "ab" matches "aa" (a → "a", b → "a").
- **Not undoing both the map entry and the used-set entry** on backtrack.
- **Off-by-one on the remaining length:** the current word can't take so many characters that the rest of the pattern has less than one character per letter.

## 🎯 What the Interviewer Wants
- Translating LC 290 to an unknown split with backtracking.
- Keeping the mapping a bijection (two-way check).

## Follow-ups
- **Words given by spaces:** [LC 0290 Word Pattern](../../01-arrays-hashing/06-0290-word-pattern/)
- **Character-level bijection:** [LC 0205 Isomorphic Strings](../../01-arrays-hashing/05-0205-isomorphic-strings/)
- **Partition backtracking template:** [LC 0131 Palindrome Partitioning](../11-0131-palindrome-partitioning/)
