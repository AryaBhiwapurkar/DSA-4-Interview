---
number: 1673
title: Find the Most Competitive Subsequence
difficulty: Medium
topic: Stack
pattern: Monotonic increasing stack with a "can still fill k" guard
link: https://leetcode.com/problems/find-the-most-competitive-subsequence/
lists: [Interview Extras]
followup_of: ["0402 Remove K Digits"]
related: ["0402 Remove K Digits", "0316 Remove Duplicate Letters", "0321 Create Maximum Number"]
---

# 1673. Find the Most Competitive Subsequence

## ⚡ 30-Second Summary
**Pattern:** Greedy monotonic stack (0402 in disguise)
**Key insight:** The lexicographically smallest length-k subsequence is built left to right: when a smaller value arrives, pop bigger tops, **but only while enough elements remain to still reach length k**: `len(stack) − 1 + (n − i) ≥ k`. Push while the stack has fewer than k items.
**Go-to:** Monotonic stack, O(n) time, O(k) space

## Problem
Given an integer array and k, return the "most competitive" subsequence of length k, i.e. the lexicographically smallest one (compare at the first differing position). [LeetCode](https://leetcode.com/problems/find-the-most-competitive-subsequence/)

**Examples:**
```
Input:  nums = [3,5,2,6], k = 2
Output: [2,6]
Why:    Starting with 2 beats starting with 3 or 5, and 6 is the only thing after it.

Input:  nums = [2,4,3,3,5,4,9,6], k = 4
Output: [2,3,3,4]
Why:    Keep 2, drop 4 for the smaller 3s, then the smallest that still leaves room is 4.
```

**Constraints:**
- 1 ≤ k ≤ n ≤ 10⁵, so O(n·k) can be too slow.

## Hints
<details><summary>Hint 1</summary>
Lexicographic order is decided by the first position. What should the first chosen element be?
</details>
<details><summary>Hint 2</summary>
The smallest value among positions that still leave k − 1 elements after it. Can you make all these choices in one pass?
</details>
<details><summary>Hint 3</summary>
Keep an increasing stack. For each x, pop while the top is bigger than x and (stack size − 1) + (elements left including x) ≥ k. Push x if the stack has fewer than k items.
</details>

## Clarifying Questions
- Subsequence keeps the original order? (Yes.)
- Ties: equal values allowed? (Yes; pop only on strictly bigger.)
- k = n? (Return the whole array.)

## Example Walkthrough
[3,5,2,6], k=2: push 3, push 5. At 2: elements left including 2 = 2, so popping 5 leaves 1 + 2 ≥ 2 → pop; popping 3 leaves 0 + 2 ≥ 2 → pop; push 2. At 6: push (size 1 < 2). Result [2,6].

## Approaches

### 1. Pick the Window Minimum k Times: O(n·k) time, O(1) extra space
For the j-th pick, scan from the previous pick + 1 to n − (k − j) and take the first minimum.

### 2. Monotonic Stack ⭐ Go-to: O(n) time, O(k) space
As in the hints. Each element is pushed and popped at most once.
**Why it's the go-to:** linear, and it is the same template as 0402 (where "remove k" becomes "keep k").

## Dry Run (Approach 2)
nums = [2,4,3,3,5,4,9,6], k = 4, n = 8.

| i | x | left incl. x | pops | stack after |
|---|---|--------------|------|-------------|
| 0 | 2 | 8 | – | [2] |
| 1 | 4 | 7 | – | [2,4] |
| 2 | 3 | 6 | 4 (1+6 ≥ 4) | [2,3] |
| 3 | 3 | 5 | – (not bigger) | [2,3,3] |
| 4 | 5 | 4 | – | [2,3,3,5] |
| 5 | 4 | 3 | 5 (3+3 ≥ 4) | [2,3,3,4] |
| 6 | 9 | 2 | – (full) | [2,3,3,4] |
| 7 | 6 | 1 | 9 never pushed; 4 < 6 | **[2,3,3,4]** |

## Edge Case Check
- k = n → no pops can happen (guard fails) → whole array. ✅
- Strictly decreasing, k = 1 → keeps popping → the last (smallest) element. ✅
- All equal → nothing pops; the first k. ✅

## ⚠️ Pitfalls
- **Missing the remaining-length guard:** you may pop so much that fewer than k elements are left.
- **Popping on equal values:** harmless here but breaks the variants that need stability; use strict `>`.
- **Pushing past k:** check the size before pushing (or trim at the end).

## 🎯 What the Interviewer Wants
- Recognising "lexicographically smallest subsequence" → greedy monotonic stack.
- The exact guard condition, explained.
- The link to 0402 (remove k digits = keep n − k).

## Follow-ups
- **Same thing on digits, return a string:** [LC 0402 Remove K Digits](../14-0402-remove-k-digits/)
- **Each letter exactly once:** [LC 0316 Remove Duplicate Letters](../16-0316-remove-duplicate-letters/)
- **Largest, from two arrays:** [LC 0321 Create Maximum Number](../25-0321-create-maximum-number/)
