---
number: 1231
title: Divide Chocolate
difficulty: Hard
topic: Binary Search
pattern: Binary search on the answer (maximise the minimum) + greedy cuts
link: https://leetcode.com/problems/divide-chocolate/
lists: [Interview Extras]
followup_of: ["0410 Split Array Largest Sum"]
related: ["0410 Split Array Largest Sum", "1011 Capacity To Ship Packages Within D Days", "0875 Koko Eating Bananas"]
---

# 1231. Divide Chocolate

## ⚡ 30-Second Summary
**Pattern:** Binary search on the answer, mirrored from 0410 (max-min instead of min-max)
**Key insight:** "Can I make k + 1 consecutive pieces, each with sweetness ≥ x?" is easy to check greedily: cut as soon as the running sum reaches x. Feasibility is monotone (if x works, any smaller x works), so binary search for the **largest** feasible x.
**Go-to:** Binary search + greedy, O(n log(S/k)) time, O(1) space

## Problem
(LeetCode Premium.) A chocolate bar is a row of chunks with sweetness values. Cut it into k + 1 pieces of consecutive chunks; you eat the piece with the smallest total sweetness and give the rest to k friends. Maximise the sweetness you get. [LeetCode](https://leetcode.com/problems/divide-chocolate/)

**Examples:**
```
Input:  sweetness = [1,2,3,4,5,6,7,8,9], k = 5
Output: 6
Why:    Pieces [1,2,3], [4,5], [6], [7], [8], [9]; the smallest has 6.

Input:  sweetness = [5,6,7,8,9,1,2,3,4], k = 8
Output: 1
Why:    9 pieces from 9 chunks means every chunk alone; the smallest is 1.

Input:  sweetness = [1,2,2,1,2,2,1,2,2], k = 2
Output: 5
Why:    Pieces [1,2,2], [1,2,2], [1,2,2] each total 5.
```

**Constraints:**
- 0 ≤ k < n ≤ 10⁴; 1 ≤ sweetness[i] ≤ 10⁵ (sum ≤ 10⁹ fits in 32 bits, but use 64-bit to be safe).

## Hints
<details><summary>Hint 1</summary>
Guess the answer x. How do you check whether every piece can have at least x?
</details>
<details><summary>Hint 2</summary>
Scan left to right and cut as soon as the current piece reaches x. Why is cutting early never worse? Count the pieces.
</details>
<details><summary>Hint 3</summary>
x is feasible if the greedy makes ≥ k + 1 pieces (extra pieces can merge into a neighbour). Binary search the largest feasible x in [1, sum / (k + 1)] with an upper midpoint.
</details>

## Clarifying Questions
- Must pieces be consecutive? (Yes, cuts only.)
- Is k = 0 allowed? (Yes, then you take the whole bar.)
- Do all chunks have positive sweetness? (Yes, which makes the greedy valid.)

## Example Walkthrough
Example 1: sum = 45, so x ≤ 45 / 6 = 7. Check 6: pieces [1,2,3] [4,5] [6] [7] [8] [9] = 6 pieces ✓. Check 7: [1..4]=10 [5,6] [7] [8] [9] = 5 pieces ✗. Answer 6.

## Approaches

### 1. Try Every Value: O(n · S/k) time, O(1) space
Test x = 1, 2, … with the greedy until it fails. Fine for tiny sums only.

### 2. Binary Search + Greedy ⭐ Go-to: O(n log(S/k)) time, O(1) space
Feasible(mid) → lo = mid, else hi = mid − 1; use `mid = (lo + hi + 1) / 2`.
**Why it's the go-to:** the standard answer-search template with a one-loop check.

## Dry Run (Approach 2)
sweetness = [1,2,2,1,2,2,1,2,2], k = 2 (need 3 pieces). Sum 15 → hi = 5.

| lo | hi | mid | greedy pieces | feasible | action |
|----|----|-----|---------------|----------|--------|
| 1 | 5 | 3 | [1,2] [2,1] [2,2] [1,2] [2,2] → 5 | ✓ | lo = 3 |
| 3 | 5 | 4 | [1,2,2] [1,2,2] [1,2,2] → 3 | ✓ | lo = 4 |
| 4 | 5 | 5 | [1,2,2] [1,2,2] [1,2,2] → 3 | ✓ | lo = 5 → **5** |

(A trailing partial piece below mid is not counted; it merges into the previous piece.)

## Edge Case Check
- k = 0 → the whole sum. ✅
- k = n − 1 → the minimum chunk. ✅
- All equal chunks → sum / (k + 1) rounded down to a multiple. ✅

## ⚠️ Pitfalls
- **Lower midpoint with `lo = mid`:** loops forever; use the upper midpoint when maximising.
- **Requiring exactly k + 1 pieces:** ≥ k + 1 is right, since extra pieces merge without lowering the minimum.
- **Counting the trailing partial piece:** it's below x; only completed pieces count.

## 🎯 What the Interviewer Wants
- Mapping "maximise the minimum piece" to binary search on the answer.
- A clean greedy feasibility proof and the right midpoint for a "largest feasible" search.

## Follow-ups
- **Minimise the maximum piece:** [LC 0410 Split Array Largest Sum](../23-0410-split-array-largest-sum/)
- **Same template with days as the budget:** [LC 1011 Capacity To Ship Packages Within D Days](../20-1011-capacity-to-ship-packages-within-d-days/)
- **Answer search, simplest form:** [LC 0875 Koko Eating Bananas](../18-0875-koko-eating-bananas/)
