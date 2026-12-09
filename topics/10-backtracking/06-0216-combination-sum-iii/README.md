---
number: 216
title: Combination Sum III
difficulty: Medium
topic: Backtracking
pattern: Choose increasing digits with sum/size pruning
link: https://leetcode.com/problems/combination-sum-iii/
lists: [Interview Extras]
followup_of: ["0039 Combination Sum"]
related: ["0039 Combination Sum", "0040 Combination Sum II", "0077 Combinations"]
---

# 0216. Combination Sum III

## ⚡ 30-Second Summary
**Pattern:** LC 77 (choose k from 1..9) with a target sum
**Key insight:** Digits are distinct and used at most once, so pick them in increasing order (`start` index). This avoids duplicates without any sets. Prune hard: stop the loop once a digit exceeds the remaining sum, and stop a branch once it has k digits.
**Go-to:** Backtracking with pruning, O(C(9, k) · k) time, O(k) space

## Problem
Find all combinations of k distinct digits from 1–9 that add up to n. Each digit can be used at most once, and each combination appears only once. [LeetCode](https://leetcode.com/problems/combination-sum-iii/)

**Examples:**
```
Input:  k = 3, n = 7
Output: [[1,2,4]]
Why:    1 + 2 + 4 is the only way to make 7 from three different digits.

Input:  k = 3, n = 9
Output: [[1,2,6],[1,3,5],[2,3,4]]
Why:    The three distinct triples summing to 9.

Input:  k = 4, n = 1
Output: []
Why:    The smallest four digits already sum to 10.
```

**Constraints:**
- 2 ≤ k ≤ 9; 1 ≤ n ≤ 60.

## Hints
<details><summary>Hint 1</summary>
How many subsets of {1..9} are there? Could you just test them all?
</details>
<details><summary>Hint 2</summary>
512 subsets is tiny, but in an interview backtracking is expected. How do you avoid generating [1,2,4] and [2,1,4] separately?
</details>
<details><summary>Hint 3</summary>
Only add digits larger than the last one (pass `start`). Stop the loop when the digit exceeds the remaining sum; record the path when it has k digits and the remainder is 0.
</details>

## Clarifying Questions
- Digits 1–9 only, no 0? (Yes.)
- Order of output? (Any.)
- Impossible cases? (Return an empty list.)

## Example Walkthrough
k = 3, n = 7: start with 1 (remaining 6) → 2 (remaining 4) → 4 (remaining 0, 3 digits) ✓. 1 → 2 → 5 exceeds 4 → stop that loop. 1 → 3 needs 3, but the next digit must be ≥ 4 → nothing. Answer [[1,2,4]].

## Approaches

### 1. Bitmask Over All 512 Subsets: O(2⁹ · 9) time, O(1) extra space
Keep the masks with popcount k and digit sum n.

### 2. Backtracking with Pruning ⭐ Go-to: O(C(9, k) · k) time, O(k) space
Increasing digits plus early break.
**Why it's the go-to:** the expected technique, and the same skeleton as LC 39/40/77.

## Dry Run (Approach 2)
k = 3, n = 9 (only branches that reach depth 3 shown).

| path | remaining | next tries | result |
|------|-----------|------------|--------|
| [1,2] | 6 | 3, 4, 5, 6 | 6 → **[1,2,6]** |
| [1,3] | 5 | 4, 5 | 5 → **[1,3,5]** |
| [1,4] | 4 | 5 > 4 → break | – |
| [2,3] | 4 | 4 | **[2,3,4]** |
| [2,4] | 3 | 5 > 3 → break | – |

## Edge Case Check
- n too small (k = 4, n = 1) → []. ✅
- n too large (k = 2, n = 18; max is 9 + 8 = 17) → []. ✅
- k = 9, n = 45 → [[1..9]]. ✅

## ⚠️ Pitfalls
- **Reusing digits:** recurse with `i + 1`, not `i` (that's LC 39's rule).
- **Only checking the sum:** the length must be exactly k too.
- **`continue` instead of `break` when a digit exceeds the remainder:** still correct, but loses the pruning (later digits are even bigger).

## 🎯 What the Interviewer Wants
- The standard combination template with a start index.
- Pruning on both sum and size.

## Follow-ups
- **Unlimited reuse:** [LC 0039 Combination Sum](../05-0039-combination-sum/)
- **Duplicates in the input:** [LC 0040 Combination Sum II](../08-0040-combination-sum-ii/)
- **Just choose k:** [LC 0077 Combinations](../02-0077-combinations/)
