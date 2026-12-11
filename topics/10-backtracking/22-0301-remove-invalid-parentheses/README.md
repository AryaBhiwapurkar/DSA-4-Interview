---
number: 301
title: Remove Invalid Parentheses
difficulty: Hard
topic: Backtracking
pattern: Count the minimum removals first, then DFS that spends exactly those
link: https://leetcode.com/problems/remove-invalid-parentheses/
lists: [Interview Extras]
followup_of: ["0020 Valid Parentheses"]
related: ["0020 Valid Parentheses", "1249 Minimum Remove to Make Valid Parentheses", "0022 Generate Parentheses"]
---

# 0301. Remove Invalid Parentheses

## ⚡ 30-Second Summary
**Pattern:** Precompute how many '(' and ')' must go, then backtrack
**Key insight:** One left-to-right scan tells you the minimum removals: an unmatched ')' must be deleted (count r), and leftover unmatched '(' must be deleted (count l). Then DFS over the string: at each parenthesis choose "remove it" (if that type still has budget) or "keep it" (if the open count stays ≥ 0). At the end, accept only if both budgets are 0 and the string is balanced. A set removes duplicate strings.
**Go-to:** DFS with removal budgets, O(2ⁿ · n) worst case, O(n) recursion space

## Problem
Remove the minimum number of parentheses to make the string valid. Return all distinct valid results (letters are kept). [LeetCode](https://leetcode.com/problems/remove-invalid-parentheses/)

**Examples:**
```
Input:  s = "()())()"
Output: ["(())()","()()()"]
Why:    One extra ')' must go; removing it from two different places gives two distinct strings.

Input:  s = "(a)())()"
Output: ["(a())()","(a)()()"]
Why:    Same idea; the letter stays.

Input:  s = ")("
Output: [""]
Why:    Both characters must go; the empty string is valid.
```

**Constraints:**
- 1 ≤ n ≤ 25; at most 20 parentheses; lowercase letters otherwise.

## Hints
<details><summary>Hint 1</summary>
Before searching: can you compute how many '(' and how many ')' must be removed, at minimum?
</details>
<details><summary>Hint 2</summary>
Scan with an open counter: a ')' with no open '(' must be removed (r++); the opens left at the end must be removed (l). Now search only for strings that remove exactly l '(' and r ')'.
</details>
<details><summary>Hint 3</summary>
dfs(i, l, r, open): for '(' try removing (if l > 0) and keeping (open + 1); for ')' try removing (if r > 0) and keeping (if open > 0); letters are always kept. At the end require l = r = open = 0. Collect results in a set.
</details>

## Clarifying Questions
- Minimum removals only? (Yes, all results have the same length.)
- Distinct results? (Yes; "()())()" can produce "(())()" in more than one way.)
- Characters other than parentheses? (Lowercase letters, always kept.)

## Example Walkthrough
"()())()": scan → open goes 1, 0, 1, 0, then ')' with open 0 → r = 1; l = 0. The DFS may remove exactly one ')' and must keep the rest balanced → "(())()" (remove index 1 or 3) and "()()()" (remove index 4).

## Approaches

### 1. BFS by Number of Removals: O(2ⁿ · n) worst case, O(2ⁿ) space
Level 0 = {s}. If any string in the level is valid, return all valid ones in that level. Otherwise the next level is every string with one more parenthesis removed (deduped). The first level with a valid string is minimal.

### 2. DFS with Removal Budgets ⭐ Go-to: O(2ⁿ · n) worst case, far less in practice; O(n) recursion
Only explores strings with exactly the minimum removals and never lets the open count go negative.
**Why it's the go-to:** the budgets prune almost everything, and memory stays O(n) instead of a whole BFS level. (Extra pruning: when removing, skip a parenthesis equal to the previous one that was also a removal candidate; this cuts duplicate branches.)

## Dry Run (Approach 2)
s = ")(": scan → ')' with open 0 → r = 1; '(' left open → l = 1.

| i | char | options | state after |
|---|------|---------|-------------|
| 0 | ) | remove (r 1 → 0); keep needs open > 0 ✗ | r = 0, open = 0 |
| 1 | ( | remove (l 1 → 0); keep → open 1 | two branches |
| end | – | (l 0, r 0, open 0) ✓ / (l 1, open 1) ✗ | → **[""]** |

## Edge Case Check
- Already valid → [s]. ✅
- Only letters → [s]. ✅
- Everything must go (")(") → [""]. ✅

## ⚠️ Pitfalls
- **Removing more than needed:** without the budgets, DFS finds longer-removal strings too; filter on length or use budgets.
- **Keeping ')' when open == 0:** the prefix becomes invalid and can never recover.
- **Duplicates:** use a set (or the skip-equal-neighbour trick).
- **BFS without a visited set:** the same string gets generated many times per level.

## 🎯 What the Interviewer Wants
- Computing the minimum removals with one scan.
- A search restricted to exactly those removals, with balance pruning.
- BFS as the simpler but memory-hungry alternative.

## Follow-ups
- **Just validate:** [LC 0020 Valid Parentheses](../../04-stack/01-0020-valid-parentheses/)
- **Return any one minimal result in O(n):** [LC 1249 Minimum Remove to Make Valid Parentheses](../../04-stack/06-1249-minimum-remove-to-make-valid-parentheses/)
- **Build valid strings from scratch:** [LC 0022 Generate Parentheses](../../04-stack/18-0022-generate-parentheses/)
