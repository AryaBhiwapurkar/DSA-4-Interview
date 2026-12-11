---
number: 273
title: Integer to English Words
difficulty: Hard
topic: Arrays & Hashing
pattern: Chunk by thousands + word tables
link: https://leetcode.com/problems/integer-to-english-words/
lists: [Interview Extras]
followup_of: ["0012 Integer to Roman"]
related: ["0012 Integer to Roman", "0013 Roman to Integer", "0068 Text Justification"]
---

# 0273. Integer to English Words

## ⚡ 30-Second Summary
**Pattern:** Table-driven conversion in groups of three digits
**Key insight:** English repeats the same pattern for every group of three digits: "X Hundred Y" followed by a scale word (Thousand, Million, Billion). So write one helper for 0..999 (table for < 20, tens table for 20..99, then hundreds) and apply it to each non-zero group from the top. The "Hard" part is only the edge cases: zero, skipped zero groups, and no stray spaces.
**Go-to:** Chunk by thousands + helper for < 1000, O(log n) time, O(1) space

## Problem
Convert a non-negative integer (up to 2³¹ − 1) to its English words, e.g. "One Hundred Twenty Three". [LeetCode](https://leetcode.com/problems/integer-to-english-words/)

**Examples:**
```
Input:  num = 123
Output: "One Hundred Twenty Three"
Why:    One hundreds group, then twenty and three.

Input:  num = 12345
Output: "Twelve Thousand Three Hundred Forty Five"
Why:    Group 12 gets "Thousand", group 345 is read on its own.

Input:  num = 1234567
Output: "One Million Two Hundred Thirty Four Thousand Five Hundred Sixty Seven"
Why:    Three groups: 1 (Million), 234 (Thousand), 567.
```

**Constraints:**
- 0 ≤ num ≤ 2³¹ − 1, so at most "Billion" is needed.

## Hints
<details><summary>Hint 1</summary>
Read 1,234,567 aloud. What repeats for each comma-separated group?
</details>
<details><summary>Hint 2</summary>
Each group of three digits is read the same way, then followed by Billion / Million / Thousand / nothing. How would you read any number below 1000?
</details>
<details><summary>Hint 3</summary>
Tables: words for 0..19 and for the tens 20..90. helper(n < 1000) = hundreds part + "Hundred", then a 0..19 word or tens word + ones word. Loop over groups (num % 1000, then num / 1000), skip zero groups, attach the scale word, and join with single spaces. Handle 0 → "Zero" up front.
</details>

## Clarifying Questions
- Is "and" used ("One Hundred and Five")? (No.)
- Negative numbers? (No, 0 ≤ num.)
- Exact spacing and capitalisation? (Words capitalised, single spaces, no trailing space.)

## Example Walkthrough
12345 → groups from the right: 345, then 12. 345 → "Three Hundred Forty Five". 12 → "Twelve" + " Thousand". Join, largest group first: "Twelve Thousand Three Hundred Forty Five".

## Approaches

### 1. Recursive by Largest Unit: O(log n) time, O(log n) stack
words(n): below 20 → table; below 100 → tens word + words(n % 10); below 1000 → words(n / 100) + "Hundred" + words(n % 100); otherwise split by the largest of Billion / Million / Thousand and recurse on both parts.

### 2. Chunk by Thousands ⭐ Go-to: O(log n) time, O(1) space
Iterate the groups with their scale words, convert each non-zero group with the < 1000 helper, and prepend.
**Why it's the go-to:** one small helper and a flat loop; the spacing is easy to control by collecting words in a list and joining.

## Dry Run (Approach 2)
num = 1000010 (a zero group in the middle).

| group (from the right) | value | scale | words added |
|------------------------|-------|-------|-------------|
| 1 | 10 | – | "Ten" |
| 2 | 0 | Thousand | skipped (zero group) |
| 3 | 1 | Million | "One Million" |

Result: **"One Million Ten"**.

## Edge Case Check
- 0 → "Zero" (the only time "Zero" appears). ✅
- 100 → "One Hundred" (no trailing "Zero" or space). ✅
- 1000010 → zero groups skipped, so no "Thousand". ✅
- 2147483647 → the largest input, every group present. ✅

## ⚠️ Pitfalls
- **Emitting "Zero" inside larger numbers:** only num == 0 says "Zero"; a 0 group or a 0 ones digit is silent.
- **Stray spaces:** building with `+ " "` everywhere leaves double or trailing spaces. Collect words and join once.
- **Scale word on an empty group:** 1,000,010 must not say "Thousand".
- **Teens:** 10..19 are single words (Eleven, Twelve...), not "Ten One".

## 🎯 What the Interviewer Wants
- A clean decomposition: a < 1000 helper reused per group.
- Careful edge cases (0, zero groups, teens) and tidy string building.

## Follow-ups
- **Same table-driven idea with Roman numerals:** [LC 0012 Integer to Roman](../26-0012-integer-to-roman/)
- **Parse the other way:** [LC 0013 Roman to Integer](../10-0013-roman-to-integer/)
- **Careful string layout:** [LC 0068 Text Justification](../50-0068-text-justification/)
