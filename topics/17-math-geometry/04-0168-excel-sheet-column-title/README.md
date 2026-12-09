---
number: 168
title: Excel Sheet Column Title
difficulty: Easy
topic: Math & Geometry
pattern: Bijective base 26: subtract 1 before each digit
link: https://leetcode.com/problems/excel-sheet-column-title/
lists: [Interview Extras]
followup_of: []
related: ["0171 Excel Sheet Column Number", "0415 Add Strings", "0007 Reverse Integer"]
---

# 0168. Excel Sheet Column Title

## ⚡ 30-Second Summary
**Pattern:** Base conversion with no zero digit
**Key insight:** Column letters are base 26 with digits 1..26 (A..Z) and **no 0**. Ordinary `n % 26` breaks on multiples of 26 (26 → "Z", not "A0"). Shift to 0-based first: `n -= 1`, then the digit is `'A' + n % 26` and `n /= 26`. Collect digits right to left and reverse.
**Go-to:** Decrement-then-mod, O(log₂₆ n) time, O(1) extra space

## Problem
Given a positive column number, return its spreadsheet column title (1 → A, 26 → Z, 27 → AA, ...). [LeetCode](https://leetcode.com/problems/excel-sheet-column-title/)

**Examples:**
```
Input:  columnNumber = 1
Output: "A"
Why:    The first column.

Input:  columnNumber = 28
Output: "AB"
Why:    One full A-Z block (26) plus 2 more → A then B.

Input:  columnNumber = 701
Output: "ZY"
Why:    26 · 26 + 25 = 701: Z in the 26s place, Y in the units place.
```

**Constraints:**
- 1 ≤ columnNumber ≤ 2³¹ − 1.

## Hints
<details><summary>Hint 1</summary>
It looks like base 26. What goes wrong for 26 and 52?
</details>
<details><summary>Hint 2</summary>
There's no zero digit: Z means 26, not 0. How can you turn 1..26 into 0..25 before taking the remainder?
</details>
<details><summary>Hint 3</summary>
Loop: n−−, append 'A' + n % 26, n /= 26. Reverse at the end.
</details>

## Clarifying Questions
- Is the input always ≥ 1? (Yes.)
- Uppercase letters? (Yes.)

## Example Walkthrough
52: n−1 = 51 → 51 % 26 = 25 → 'Z', n = 51 / 26 = 1. n−1 = 0 → 'A', n = 0. Reversed → "AZ".

## Approaches

### 1. Mod 26 with a Z Fix-up: O(log₂₆ n) time, O(1) extra space
r = n % 26. If r == 0, the digit is Z and n = n / 26 − 1 (borrow); else the digit is 'A' + r − 1 and n /= 26.

### 2. Decrement Before Each Digit ⭐ Go-to: O(log₂₆ n) time, O(1) extra space
`n−−` turns each step into a normal base-26 digit.
**Why it's the go-to:** no special case; one line explains the whole trick.

## Dry Run (Approach 2)
n = 701.

| n before | n − 1 | (n − 1) % 26 | letter | n after (= (n − 1) / 26) |
|----------|-------|--------------|--------|-----------|
| 701 | 700 | 24 | Y | 26 |
| 26 | 25 | 25 | Z | 0 |

Collected "YZ" → reversed **"ZY"**.

## Edge Case Check
- 26 → "Z" (not "A@" or "A0"). ✅
- 27 → "AA". ✅
- INT_MAX → "FXSHRXW". ✅

## ⚠️ Pitfalls
- **Plain base 26:** gives wrong digits whenever a remainder is 0.
- **Building the string front-first with insert:** fine for ≤ 7 letters, but append + reverse is the habit.
- **C++ `'A' + n % 26` is an int:** wrap in `char(...)` before appending.

## 🎯 What the Interviewer Wants
- Spotting the missing zero (bijective numeration) and the −1 fix.
- Tests on 26, 27 and 52.

## Follow-ups
- **Reverse direction (title → number):** LC 0171 Excel Sheet Column Number (not added yet)
- **Digit-by-digit string arithmetic:** [LC 0415 Add Strings](../03-0415-add-strings/)
