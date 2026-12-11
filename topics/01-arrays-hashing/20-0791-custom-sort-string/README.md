---
number: 791
title: Custom Sort String
difficulty: Medium
topic: Arrays & Hashing
pattern: Count letters, emit in the custom order
link: https://leetcode.com/problems/custom-sort-string/
lists: [Interview Extras]
followup_of: []
related: ["0242 Valid Anagram", "0953 Verifying an Alien Dictionary", "1122 Relative Sort Array"]
---

# 0791. Custom Sort String

## ⚡ 30-Second Summary
**Pattern:** Counting sort with a custom alphabet
**Key insight:** Count every letter of s. Walk `order` and emit each of its letters as many times as it appears in s, then append the letters that aren't in `order` (any position is valid for them). That's O(|s| + |order|), with no comparison sort.
**Go-to:** Count and emit, O(n + 26) time, O(26) space

## Problem
`order` lists distinct letters in a custom order. Rearrange s so its letters follow that order: if x comes before y in `order`, every x in the result must come before every y. Letters not in `order` can go anywhere; return any valid answer. [LeetCode](https://leetcode.com/problems/custom-sort-string/)

**Examples:**
```
Input:  order = "cba", s = "abcd"
Output: "cbad"
Why:    c, b, a follow the custom order; d isn't ranked, so it can go anywhere.

Input:  order = "bcafg", s = "abcd"
Output: "bcad"
Why:    b, c, a in custom order; f and g don't occur in s; d is free.
```

**Constraints:**
- |order| ≤ 26 (distinct letters); |s| ≤ 200; lowercase letters only.
- Any valid arrangement is accepted.

## Hints
<details><summary>Hint 1</summary>
You could sort s with a comparator based on each letter's position in `order`. Can you avoid sorting entirely?
</details>
<details><summary>Hint 2</summary>
Only 26 letters exist. If you know how many times each appears in s, how would you write out the answer?
</details>
<details><summary>Hint 3</summary>
Count letters of s. For each letter in order: append it count times and zero the count. Then append whatever counts remain.
</details>

## Clarifying Questions
- Where do letters missing from `order` go? (Anywhere; I'll put them at the end in their original order.)
- Is `order` free of duplicates? (Yes.)
- Only lowercase? (Yes, so a 26-slot array works.)

## Example Walkthrough
Example 1: counts of "abcd" are a1 b1 c1 d1. Walk "cba": c, b, a → "cba". Remaining: d → "cbad".

## Approaches

### 1. Sort with a Rank Comparator: O(n log n) time, O(n) space
rank[c] = index in order (26 for missing letters), then a stable sort of s by rank.

### 2. Count and Emit ⭐ Go-to: O(n + 26) time, O(26) space
Counting sort over the custom alphabet.
**Why it's the go-to:** linear and very short; it shows you spotted the small alphabet.

## Dry Run (Approach 2)
order = "kqep", s = "pekeq".

| step | emitted | counts left |
|------|---------|-------------|
| count s | – | p1 e2 k1 q1 |
| k | "k" | p1 e2 q1 |
| q | "kq" | p1 e2 |
| e | "kqee" | p1 |
| p | "kqeep" | – |
| leftovers | "kqeep" | – |

## Edge Case Check
- No letter of s in order → s unchanged. ✅
- s uses only letters from order → pure custom order. ✅
- Repeated letters → grouped together. ✅

## ⚠️ Pitfalls
- **Forgetting the leftovers:** letters outside `order` still have to appear in the result.
- **Unstable leftovers (if you compare outputs):** emit them by walking s, not by walking a–z, if you want s's original order.
- **Comparator rank for missing letters:** give them a rank like 26 (or −1) consistently; a missing-key lookup in C++ `map[]` would silently insert 0.

## 🎯 What the Interviewer Wants
- Recognising counting sort when the alphabet is tiny.
- Handling letters that aren't in the custom order.

## Follow-ups
- **Check that words follow a custom order:** [LC 0953 Verifying an Alien Dictionary](../../12-advanced-graphs/01-0953-verifying-an-alien-dictionary/)
- **Letter counting basics:** [LC 0242 Valid Anagram](../02-0242-valid-anagram/)
- **Same idea on numbers:** LC 1122 Relative Sort Array (not added yet)
- **Sort by frequency instead:** LC 0451 Sort Characters By Frequency (not added yet)
