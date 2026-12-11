---
number: 1049
title: Last Stone Weight II
difficulty: Medium
topic: 1-D Dynamic Programming
pattern: Reframe as min-difference partition, then 0/1 knapsack on sums
link: https://leetcode.com/problems/last-stone-weight-ii/
lists: [Interview Extras]
followup_of: ["0416 Partition Equal Subset Sum"]
related: ["0416 Partition Equal Subset Sum", "0494 Target Sum", "1046 Last Stone Weight"]
---

# 1049. Last Stone Weight II

## ⚡ 30-Second Summary
**Pattern:** Hidden partition problem
**Key insight:** However you smash stones, the final weight is `|Σ(+) − Σ(−)|` for some way of giving each stone a sign, and every sign split is achievable. So the answer is the minimum difference between two groups: find the largest subset sum `best ≤ total / 2` and return `total − 2 · best`. That's a 0/1 knapsack over reachable sums (same as 0416).
**Go-to:** Boolean knapsack up to total / 2, O(n · S) time, O(S) space (S = total ≤ 3000)

## Problem
Each turn, smash any two stones x ≤ y: if equal, both vanish; otherwise one stone of weight y − x remains. Return the smallest possible weight of the last stone (0 if none remain). [LeetCode](https://leetcode.com/problems/last-stone-weight-ii/)

**Examples:**
```
Input:  stones = [2,7,4,1,8,1]
Output: 1
Why:    Split into {8,2,1} = 11 and {7,4,1} = 12; the total is odd, so 1 is the best possible.

Input:  stones = [31,26,33,21,40]
Output: 5
Why:    Best split is 73 ({33,40}) vs 78 ({31,26,21}), difference 5.
```

**Constraints:**
- 1 ≤ stones.length ≤ 30; 1 ≤ stones[i] ≤ 100, so total ≤ 3000.

## Hints
<details><summary>Hint 1</summary>
Track what happens to each original stone's weight in the final result. Is it added or subtracted?
</details>
<details><summary>Hint 2</summary>
Each stone ends up with a + or − sign. So you want to split the stones into two groups with sums as close as possible.
</details>
<details><summary>Hint 3</summary>
0/1 knapsack: can[s] = some subset sums to s. Sweep s downward for each stone. Answer = total − 2 · (largest reachable s ≤ total / 2).
</details>

## Clarifying Questions
- Can the result be 0? (Yes, if both groups balance.)
- Order of smashes free? (Yes, any two stones each turn.)
- Value bounds? (n ≤ 30, weights ≤ 100: total ≤ 3000, so a sum DP is cheap.)

## Example Walkthrough
[2,7,4,1,8,1]: total 23, target ≤ 11. Reachable sums include 11 (8 + 2 + 1), so the answer is 23 − 22 = 1.

## Approaches

### 1. Set of Reachable Sums: O(n · S) time, O(S) space
Start with {0}; for each stone, add `s + stone` for every s in the set. Take the largest reachable sum ≤ total / 2. Same idea as Approach 2 with a hash set.

### 2. Boolean Knapsack Array ⭐ Go-to: O(n · S) time, O(S) space
`can[0] = true`; for each stone, `for s = half down to stone: can[s] |= can[s − stone]`.
**Why it's the go-to:** the standard 0/1 knapsack loop from 0416; downward sweep, no hashing.

## Dry Run (Approach 2)
stones = [1,2,4], total 7, half 3.

| stone | can[0..3] after the downward sweep |
|-------|-------------------------------------|
| – | T F F F |
| 1 | T T F F |
| 2 | T T T T |
| 4 | T T T T (4 > half, skipped) |

Largest reachable ≤ 3 is 3 → answer 7 − 6 = **1**.

## Edge Case Check
- One stone → its own weight. ✅
- Two equal stones → 0. ✅
- All stones sum to an even total that splits evenly → 0. ✅

## ⚠️ Pitfalls
- **Simulating with a heap (like 1046):** greedy smashing of the two heaviest stones is not optimal here.
- **Upward sweep:** reuses a stone several times in one pass (that's unbounded knapsack).
- **Returning `best` instead of `total − 2 · best`.**

## 🎯 What the Interviewer Wants
- The reduction from smashing to a signed partition, with a short argument.
- The 0/1 knapsack loop and its direction.

## Follow-ups
- **Exact equal split:** [LC 0416 Partition Equal Subset Sum](../11-0416-partition-equal-subset-sum/)
- **Count sign assignments that hit a target:** [LC 0494 Target Sum](../../14-2d-dp/10-0494-target-sum/)
- **Always smash the two heaviest (heap):** [LC 1046 Last Stone Weight](../../09-heap-priority-queue/01-1046-last-stone-weight/)
