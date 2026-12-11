---
number: 1054
title: Distant Barcodes
difficulty: Medium
topic: Heap / Priority Queue
pattern: Fill even indices then odd indices, most frequent value first
link: https://leetcode.com/problems/distant-barcodes/
lists: [Interview Extras]
followup_of: ["0767 Reorganize String"]
related: ["0767 Reorganize String", "0621 Task Scheduler", "0358 Rearrange String k Distance Apart"]
---

# 1054. Distant Barcodes

## ⚡ 30-Second Summary
**Pattern:** Rearrange so equal neighbours never touch (0767 on integers)
**Key insight:** Place values in the order "most frequent first", writing into indices 0, 2, 4, … and then 1, 3, 5, …. The most frequent value fills only even slots, so it can never touch itself, and any other value's run is split by the jump from the last even slot to index 1. An answer is guaranteed to exist. The max-heap version (always place the most frequent value that differs from the last one) is the general 0767 / 0358 template.
**Go-to:** Count + even/odd fill, O(n log n) time (O(n) with a counting sort), O(n) space

## Problem
Rearrange an array of barcodes so that no two adjacent barcodes are equal. Any valid answer is accepted, and one is guaranteed to exist. [LeetCode](https://leetcode.com/problems/distant-barcodes/)

**Examples:**
```
Input:  barcodes = [1,1,1,2,2,2]
Output: [2,1,2,1,2,1]   (any valid arrangement)
Why:    Alternating the two values keeps equal ones apart.

Input:  barcodes = [1,1,1,1,2,2,3,3]
Output: [1,3,1,3,1,2,1,2]   (any valid arrangement)
Why:    The four 1s take every other slot; 2s and 3s fill the gaps.
```

**Constraints:**
- 1 ≤ n ≤ 10⁴; values ≤ 10⁴; a valid answer always exists (max count ≤ ⌈n/2⌉).

## Hints
<details><summary>Hint 1</summary>
Which value is the hardest to place?
</details>
<details><summary>Hint 2</summary>
The most frequent one. If it occupies every other slot starting at 0, it can't be adjacent to itself. What about the rest?
</details>
<details><summary>Hint 3</summary>
Sort values by count descending and write them one by one into indices 0, 2, 4, …; when you run off the end, continue at 1, 3, 5, …. Same values stay contiguous in this sequence, so they land two apart.
</details>

## Clarifying Questions
- Is an answer guaranteed? (Yes. Without the guarantee, check max count ≤ ⌈n/2⌉ first.)
- Any valid arrangement accepted? (Yes.)
- Can I modify the input? (Return a new array.)

## Example Walkthrough
Example 2: counts 1:4, 2:2, 3:2 → write order 1,1,1,1,2,2,3,3 into slots 0,2,4,6,1,3,5,7:
`[1,2,1,2,1,3,1,3]`. Every neighbour pair differs.

## Approaches

### 1. Max-heap Greedy: O(n log k) time, O(k) space
Repeatedly pop the most frequent value; if it equals the last placed value, pop the next one instead, place it, and push both back with updated counts. Same as 0767.

### 2. Count + Even/Odd Fill ⭐ Go-to: O(n log n) time, O(n) space
Sort the distinct values by count descending, expand, and fill even slots then odd slots.
**Why it's the go-to:** no heap bookkeeping, and the proof fits in two sentences.

## Dry Run (Approach 2)
barcodes = [1,1,1,2,2,2] → counts 1:3, 2:3 (tie: smaller value first) → write order 1,1,1,2,2,2.

| value | slot | result |
|-------|------|--------|
| 1, 1, 1 | 0, 2, 4 | [1,_,1,_,1,_] |
| 2, 2, 2 | 1, 3, 5 | [1,2,1,2,1,2] |

## Edge Case Check
- One element → returned as is. ✅
- Max count = ⌈n/2⌉ with odd n → that value fills all even slots. ✅
- All distinct → any order works. ✅

## ⚠️ Pitfalls
- **Not putting the most frequent value first:** e.g. [1,2,2] filled in value order gives [1,2,2]-style collisions.
- **Heap version: pushing a value back before placing the second one** → the same value is popped twice in a row.
- **C++ `priority_queue` tie order** differs from Python's `heapq`; fix the tie-break explicitly if output order matters.

## 🎯 What the Interviewer Wants
- Seeing that the most frequent element is the bottleneck.
- Either the even/odd fill with its argument, or the 0767 heap greedy.

## Follow-ups
- **Same task on a string, return "" if impossible:** [LC 0767 Reorganize String](../11-0767-reorganize-string/)
- **Equal values at least k apart:** [LC 0358 Rearrange String k Distance Apart](../17-0358-rearrange-string-k-distance-apart/)
- **Count the idle slots instead:** [LC 0621 Task Scheduler](../10-0621-task-scheduler/)
