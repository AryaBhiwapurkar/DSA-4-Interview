---
number: 415
title: Add Strings
difficulty: Easy
topic: Math & Geometry
pattern: Right-to-left digit addition with carry
link: https://leetcode.com/problems/add-strings/
lists: [Interview Extras]
followup_of: []
related: ["0067 Add Binary", "0043 Multiply Strings", "0002 Add Two Numbers", "0066 Plus One"]
---

# 0415. Add Strings

## ⚡ 30-Second Summary
**Pattern:** Grade-school addition
**Key insight:** Walk both strings from the right with two pointers, adding digit + digit + carry. A missing digit counts as 0. Keep looping while **either** pointer is valid **or** the carry is 1, then reverse the collected digits.
**Go-to:** Two pointers from the right, O(max(m, n)) time, O(max(m, n)) space

## Problem
Given two non-negative integers as decimal strings, return their sum as a string without converting the whole inputs to integers or using big-integer libraries. [LeetCode](https://leetcode.com/problems/add-strings/)

**Examples:**
```
Input:  num1 = "11", num2 = "123"
Output: "134"
Why:    1 + 3 = 4, 1 + 2 = 3, then the 1 from "123" alone.

Input:  num1 = "456", num2 = "77"
Output: "533"
Why:    6 + 7 = 13 (write 3, carry 1), 5 + 7 + 1 = 13 (write 3, carry 1), 4 + 1 = 5.

Input:  num1 = "0", num2 = "0"
Output: "0"
Why:    Nothing to carry.
```

**Constraints:**
- Lengths up to 10⁴, so the numbers don't fit in any built-in integer.
- No leading zeros except for "0" itself.

## Hints
<details><summary>Hint 1</summary>
How do you add two long numbers on paper?
</details>
<details><summary>Hint 2</summary>
Start from the last digits and move left, remembering a carry. What if one number is shorter?
</details>
<details><summary>Hint 3</summary>
i, j at the ends; while i ≥ 0 or j ≥ 0 or carry: sum = carry + digit(i) + digit(j) (0 if out of range); push sum % 10; carry = sum / 10. Reverse at the end.
</details>

## Clarifying Questions
- Can inputs have leading zeros? (No, except "0".)
- Negative numbers? (No.)
- Can I convert to int? (No; the inputs are too long anyway.)

## Example Walkthrough
"999" + "1": 9+1 = 10 → 0 c1; 9+1 = 10 → 0 c1; 9+1 = 10 → 0 c1; both done but carry 1 → 1. Digits 0,0,0,1 reversed → "1000".

## Approaches

### 1. Reverse, Add Index by Index, Reverse Back: O(max(m, n)) time, O(max(m, n)) space
Reverse both strings so index k is the 10^k digit, add position by position up to the longer length, append the final carry, reverse the result.

### 2. Two Pointers from the Right ⭐ Go-to: O(max(m, n)) time, O(max(m, n)) space
No input copies; one loop condition covers uneven lengths and the final carry.
**Why it's the go-to:** the same loop solves Add Binary, Add Two Numbers and Plus One.

## Dry Run (Approach 2)
"456" + "77".

| i | j | d1 | d2 | carry in | sum | write | carry out |
|---|---|----|----|----------|-----|-------|-----------|
| 2 | 1 | 6 | 7 | 0 | 13 | 3 | 1 |
| 1 | 0 | 5 | 7 | 1 | 13 | 3 | 1 |
| 0 | -1 | 4 | 0 | 1 | 5 | 5 | 0 |

Collected "335" → reversed **"533"**.

## Edge Case Check
- Final carry ("999" + "1") → extra leading 1. ✅
- Different lengths → missing digit = 0. ✅
- "0" + "0" → "0". ✅

## ⚠️ Pitfalls
- **Stopping when both pointers end:** a leftover carry is lost ("5" + "5" → "0").
- **Prepending to a string in a loop:** O(n²); append then reverse.
- **Forgetting `- '0'` / `int(ch)`:** adds ASCII codes (C++ `'4' + '5'` is 105).

## 🎯 What the Interviewer Wants
- A single loop handling uneven lengths and the final carry.
- No big-integer shortcuts.

## Follow-ups
- **Base 2:** [LC 0067 Add Binary](../../18-bit-manipulation/08-0067-add-binary/)
- **Multiply instead:** [LC 0043 Multiply Strings](../17-0043-multiply-strings/)
- **Digits in a linked list:** [LC 0002 Add Two Numbers](../../06-linked-list/12-0002-add-two-numbers/)
- **Add one to a digit array:** [LC 0066 Plus One](../02-0066-plus-one/)
