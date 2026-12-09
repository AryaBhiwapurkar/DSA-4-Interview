---
number: 659
title: Split Array into Consecutive Subsequences
difficulty: Medium
topic: Greedy
pattern: Extend an existing run first, else start a new run of 3
link: https://leetcode.com/problems/split-array-into-consecutive-subsequences/
lists: [Interview Extras]
followup_of: ["0846 Hand of Straights"]
related: ["0846 Hand of Straights", "1296 Divide Array in Sets of K Consecutive Numbers"]
---

# 0659. Split Array into Consecutive Subsequences

## ⚡ 30-Second Summary
**Pattern:** Greedy with two counters (`count` left, `tails` = runs waiting for x)
**Key insight:** Scan the sorted values. For each x, **first** append it to a run ending at x − 1 (extending never hurts: that run is already valid or needs it). Only if no run wants x, start a new run x, x+1, x+2 immediately; if those aren't available, fail. Starting a new run when you could have extended is the mistake that breaks the greedy.
**Go-to:** count + tails maps, O(n) time, O(n) space

## Problem
Given a sorted integer array, decide whether it can be split into one or more subsequences, each made of consecutive increasing integers and of length at least 3. [LeetCode](https://leetcode.com/problems/split-array-into-consecutive-subsequences/)

**Examples:**
```
Input:  nums = [1,2,3,3,4,5]
Output: true
Why:    1,2,3 and 3,4,5.

Input:  nums = [1,2,3,3,4,4,5,5]
Output: true
Why:    1,2,3,4,5 and 3,4,5.

Input:  nums = [1,2,3,4,4,5]
Output: false
Why:    The second 4 can only form 4,5, which is too short.
```

**Constraints:**
- 1 ≤ n ≤ 10⁴; nums sorted non-decreasing; values in [−1000, 1000].

## Hints
<details><summary>Hint 1</summary>
Process values from smallest to largest. When you see x, what are its only two options?
</details>
<details><summary>Hint 2</summary>
Join a run that currently ends at x − 1, or start a new run at x. Which choice is never worse?
</details>
<details><summary>Hint 3</summary>
Prefer extending. Keep count[v] (unused copies) and tails[v] (runs ending at v). If tails[x−1] > 0, move one to tails[x]. Otherwise consume x+1 and x+2 right now and set tails[x+2]++; if either is missing, return false.
</details>

## Clarifying Questions
- Is the input sorted? (Yes.)
- Minimum length exactly 3, or "at least 3"? (At least 3.)
- Duplicates? (Yes, they go into different runs.)

## Example Walkthrough
Example 3, [1,2,3,4,4,5]: 1 starts 1,2,3 (tails[3] = 1). 4 extends it (tails[4] = 1). The second 4: no run ends at 3 any more, so it must start 4,5,6, and 6 is missing → false.

## Approaches

### 1. Min-heap of Run Lengths per End Value: O(n log n) time, O(n) space
For each x, if some run ends at x − 1, take the **shortest** one (min-heap of lengths) and extend it; else start a run of length 1. At the end, every length must be ≥ 3.

### 2. count + tails Greedy ⭐ Go-to: O(n) time, O(n) space
Extend if possible, otherwise start a full run of 3 at once.
**Why it's the go-to:** linear, two hashmaps, and easy to justify.

## Dry Run (Approach 2)
nums = [1,2,3,3,4,4,5,5].

| x | count left before | action | tails after |
|---|-------------------|--------|-------------|
| 1 | {1:1,2:1,3:2,4:2,5:2} | new run 1,2,3 | {3:1} |
| 2 | used | skip | {3:1} |
| 3 | count[3] = 1 | new run 3,4,5 (tails[2] = 0) | {3:1,5:1} |
| 3 | used | skip | |
| 4 | count[4] = 1 | extend run ending at 3 | {4:1,5:1} |
| 5 | count[5] = 1 | extend run ending at 4 | {5:2} |

All values placed → **true**.

## Edge Case Check
- Fewer than 3 elements → false. ✅
- All equal values ([2,2,2]) → false. ✅
- Gaps between groups (e.g. [1,2,3,10,11,12]) → true. ✅

## ⚠️ Pitfalls
- **Starting a new run before trying to extend:** on [1,2,3,4,5,5,6,7] it builds 4,5,6, then the second 5 is stranded (answer is true: 1–5 and 5–7).
- **Skipping already-used copies:** check count[x] == 0 at the top of the loop.
- **C++ `map[]` / Python `Counter`:** reading count[x+1] inserts a zero key in C++ `unordered_map`; harmless here, but use `count()` if it matters.

## 🎯 What the Interviewer Wants
- The exchange argument: extending an existing run is never worse than starting a new one.
- O(n) with two maps, or the heap version as a clear alternative.

## Follow-ups
- **Fixed group size k, every value used:** [LC 0846 Hand of Straights](../10-0846-hand-of-straights/)
- **Same as 0846:** [LC 1296 Divide Array in Sets of K Consecutive Numbers](../11-1296-divide-array-in-sets-of-k-consecutive-numbers/)
