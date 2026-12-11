---
number: 953
title: Verifying an Alien Dictionary
difficulty: Easy
topic: Advanced Graphs
pattern: Rank map + compare adjacent words at the first differing letter
link: https://leetcode.com/problems/verifying-an-alien-dictionary/
lists: [Interview Extras]
followup_of: []
related: ["0269 Alien Dictionary", "0791 Custom Sort String", "0242 Valid Anagram"]
---

# 0953. Verifying an Alien Dictionary

## ⚡ 30-Second Summary
**Pattern:** Custom ordering check
**Key insight:** A list is sorted iff every **adjacent** pair is in order, so you never compare non-neighbours. Map each letter to its rank in `order`. For each pair, find the first position where the words differ and compare ranks there. If one word is a prefix of the other, the shorter one must come first ("apple" after "app" is wrong).
**Go-to:** Adjacent-pair comparison, O(total chars) time, O(1) space

## Problem
Given words in an alien language and the alien alphabet order (a permutation of a–z), return whether the words are sorted lexicographically in that order. [LeetCode](https://leetcode.com/problems/verifying-an-alien-dictionary/)

**Examples:**
```
Input:  words = ["hello","leetcode"], order = "hlabcdefgijkmnopqrstuvwxyz"
Output: true
Why:    'h' comes before 'l' in this alphabet.

Input:  words = ["word","world","row"], order = "worldabcefghijkmnpqstuvxyz"
Output: false
Why:    At the 4th letter, 'd' comes after 'l' in this alphabet, so "word" > "world".

Input:  words = ["apple","app"], order = "abcdefghijklmnopqrstuvwxyz"
Output: false
Why:    "app" is a prefix of "apple", so it must come first.
```

**Constraints:**
- 1 ≤ words.length ≤ 100; word length ≤ 20; order has all 26 letters.

## Hints
<details><summary>Hint 1</summary>
To check that a list is sorted, which pairs do you need to compare?
</details>
<details><summary>Hint 2</summary>
Only adjacent ones. How do you compare two words in a custom alphabet?
</details>
<details><summary>Hint 3</summary>
rank[order[i]] = i. Walk both words to the first differing letter and compare ranks; if none differs, the shorter word must come first.
</details>

## Clarifying Questions
- Is `order` a full permutation of 26 letters? (Yes.)
- Equal adjacent words? (Allowed; that's still sorted.)
- Single word? (Sorted.)

## Example Walkthrough
Example 2: "word" vs "world": w = w, o = o, r = r, then d vs l: rank[d] = 4 > rank[l] = 3 → out of order → false.

## Approaches

### 1. Translate to Normal Letters, Then Compare: O(total chars) time, O(total chars) space
Replace each letter with `'a' + rank`, then check that the translated list is non-decreasing using built-in string comparison.

### 2. Adjacent-pair Comparison ⭐ Go-to: O(total chars) time, O(1) space
Compare each neighbour pair directly with the rank table.
**Why it's the go-to:** no extra strings, and it shows the prefix rule explicitly.

## Dry Run (Approach 2)
["apple","app"], normal order.

| i | apple[i] | app[i] | result |
|---|----------|--------|--------|
| 0–2 | a p p | a p p | equal |
| 3 | l | (end of "app") | no difference found; first word is longer → **false** |

## Edge Case Check
- One word → true. ✅
- Prefix in the right order ("app", "apple") → true. ✅
- Identical adjacent words → true. ✅

## ⚠️ Pitfalls
- **Forgetting the prefix case:** if all compared letters match, the longer word must not come first.
- **Comparing all pairs (O(n²))** instead of neighbours.
- **Continuing after the first differing letter:** only that position decides.

## 🎯 What the Interviewer Wants
- Adjacent-pair reasoning and the rank map.
- The prefix edge case.

## Follow-ups
- **Derive the order from sorted words (topological sort):** [LC 0269 Alien Dictionary](../10-0269-alien-dictionary/)
- **Sort a string by a custom order:** [LC 0791 Custom Sort String](../../01-arrays-hashing/20-0791-custom-sort-string/)
- **Letter counting basics:** [LC 0242 Valid Anagram](../../01-arrays-hashing/02-0242-valid-anagram/)
