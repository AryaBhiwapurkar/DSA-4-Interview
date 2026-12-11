---
number: 1541
title: Minimum Insertions to Balance a Parentheses String
difficulty: Medium
topic: Stack
pattern: Balance counter where each '(' needs "))"
link: https://leetcode.com/problems/minimum-insertions-to-balance-a-parentheses-string/
lists: [Interview Extras]
followup_of: ["0921 Minimum Add to Make Parentheses Valid"]
related: ["0921 Minimum Add to Make Parentheses Valid", "1249 Minimum Remove to Make Valid Parentheses", "0020 Valid Parentheses"]
---

# 1541. Minimum Insertions to Balance a Parentheses String

## ⚡ 30-Second Summary
**Pattern:** Greedy balance counter (one bracket type, so no real stack)
**Key insight:** Track `need` = how many ')' are still owed. Each '(' adds 2. A ')' pays 1; if nothing was owed, insert a '(' first. The twist: two ')' must be **adjacent**, so when a new '(' arrives while `need` is odd, a lone ')' is stranded: insert one ')' right away.
**Go-to:** Counter with odd-need fix, O(n) time, O(1) space

## Problem
Here every '(' must be closed by two consecutive ')' ("))"), and the '(' must come first. Return the minimum number of '(' or ')' insertions that make the string balanced under this rule. [LeetCode](https://leetcode.com/problems/minimum-insertions-to-balance-a-parentheses-string/)

**Examples:**
```
Input:  s = "(()))"
Output: 1
Why:    The inner '(' takes "))", the outer one only has one ')' left, so add one more.

Input:  s = "())"
Output: 0
Why:    One '(' followed by exactly "))".

Input:  s = "))())("
Output: 3
Why:    The leading "))" needs a '(' (1), the middle "())" is fine,
        and the trailing '(' needs "))" (2).
```

**Constraints:**
- 1 ≤ n ≤ 10⁵; only '(' and ')'.

## Hints
<details><summary>Hint 1</summary>
With a single bracket type, you only need a count of unmatched '(' rather than a stack. What should the count measure here?
</details>
<details><summary>Hint 2</summary>
Count the ')' you still owe. A ')' with nothing owed means a '(' must be inserted before it.
</details>
<details><summary>Hint 3</summary>
need += 2 per '(', need -= 1 per ')'. If need goes negative, insert '(' and set need = 1. If a '(' arrives while need is odd, insert one ')' first (the pair can't be split). Answer = insertions + final need.
</details>

## Clarifying Questions
- Must the two ')' be consecutive? (Yes: "))" as a unit.)
- Are only insertions allowed (no deletions)? (Yes.)
- Empty string? (Not possible by constraints; it would be 0.)

## Example Walkthrough
"(()))": '(' need 2 → '(' need 4 → ')' 3 → ')' 2 → ')' 1. No insertions during the scan; 1 ')' still owed at the end → **1**.

## Approaches

### 1. Stack of Open Brackets: O(n) time, O(n) space
Push each '('. On ')': if the next char is also ')', consume both; otherwise count one inserted ')'. Then pop a '(' if there is one, else count an inserted '('. At the end, each leftover '(' needs 2 insertions.

### 2. Owed-')' Counter ⭐ Go-to: O(n) time, O(1) space
As in the hints: `need` for owed ')', `res` for insertions, plus the odd-need fix when a '(' arrives.
**Why it's the go-to:** one pass, no extra memory, and it extends 0921's counter with one rule.

## Dry Run (Approach 2)
s = "()()))" (hits the odd-need fix).

| char | action | need | res |
|------|--------|------|-----|
| ( | need += 2 | 2 | 0 |
| ) | need -= 1 | 1 | 0 |
| ( | need odd → insert ')', need 0; then += 2 | 2 | 1 |
| ) | need -= 1 | 1 | 1 |
| ) | need -= 1 | 0 | 1 |
| ) | need -1 < 0 → insert '(', need = 1 | 1 | 2 |
| end | res + need | | **3** |

## Edge Case Check
- All '(' ("(((") → 2 each → 6. ✅
- All ')' (")))))))", 7 chars) → 3 pairs each need a '(' (3), the last lone ')' needs '(' and ')' (2) → 5. ✅
- Already balanced ("())") → 0. ✅

## ⚠️ Pitfalls
- **Forgetting adjacency:** "()()))" is not balanced even though the counts work out; the odd-need fix catches it.
- **Resetting need to 0 instead of 1:** after inserting '(' for a lone ')', that '(' still owes one more ')'.
- **Returning only `res`:** add the `need` left at the end.

## 🎯 What the Interviewer Wants
- Recognising one bracket type → counter, not stack.
- Handling the "two consecutive" rule cleanly (odd need when a '(' arrives).
- O(1) space and a short trace on a tricky input.

## Follow-ups
- **Standard pairs, insertions only:** [LC 0921 Minimum Add to Make Parentheses Valid](../04-0921-minimum-add-to-make-parentheses-valid/)
- **Deletions instead, return the string:** [LC 1249 Minimum Remove to Make Valid Parentheses](../06-1249-minimum-remove-to-make-valid-parentheses/)
- **Multiple bracket types:** need a real stack: [LC 0020 Valid Parentheses](../01-0020-valid-parentheses/)
