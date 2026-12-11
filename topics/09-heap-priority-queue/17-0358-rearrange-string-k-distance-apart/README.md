---
number: 358
title: Rearrange String k Distance Apart
difficulty: Hard
topic: Heap / Priority Queue
pattern: Max-heap of counts + cooldown queue of length k
link: https://leetcode.com/problems/rearrange-string-k-distance-apart/
lists: [Interview Extras]
followup_of: ["0767 Reorganize String"]
related: ["0767 Reorganize String", "0621 Task Scheduler", "1054 Distant Barcodes"]
---

# 0358. Rearrange String k Distance Apart

## ⚡ 30-Second Summary
**Pattern:** LC 767 generalised: greedy heap plus a "cooling" queue
**Key insight:** Always place the most frequent letter that is allowed right now. After using a letter, park it in a FIFO queue. Once the queue holds k letters, the oldest one has been away for k positions and can return to the heap. If the heap runs empty before the string is finished, it's impossible.
**Go-to:** Max-heap + cooldown queue, O(n log σ) time (σ = 26), O(σ) space

## Problem
(LeetCode Premium.) Rearrange a string so that equal letters are at least k positions apart. Return any valid arrangement, or `""` if impossible. [LeetCode](https://leetcode.com/problems/rearrange-string-k-distance-apart/)

**Examples:**
```
Input:  s = "aabbcc", k = 3
Output: "abcabc"
Why:    Each letter repeats exactly every 3 positions.

Input:  s = "aaabc", k = 3
Output: ""
Why:    Three a's need positions 0, 3, 6, but the string has only 5 positions.

Input:  s = "aaadbbcc", k = 2
Output: "abacabcd"
Why:    Equal letters are always at least 2 apart.
```

**Constraints:**
- 1 ≤ n ≤ 3·10⁵; lowercase letters; 0 ≤ k ≤ n.

## Hints
<details><summary>Hint 1</summary>
Solve k = 2 first (that's LC 767). Which letter would you place next?
</details>
<details><summary>Hint 2</summary>
The most frequent one that isn't "cooling down". How do you know when a used letter may come back?
</details>
<details><summary>Hint 3</summary>
Max-heap of (count, letter) and a FIFO queue. Pop the top, append it, push (letter, count − 1) into the queue. When the queue length reaches k, move its front back to the heap if its count > 0. If the heap is empty before n letters are placed, return "".
</details>

## Clarifying Questions
- k = 0 or 1? (No restriction: return s.)
- Any valid answer? (Yes.)
- "At least k apart" means indices differ by ≥ k? (Yes.)

## Example Walkthrough
"aabbcc", k = 3: place a, b, c (all cooling); the queue reaches 3 → a returns; place a; b returns; place b; c returns; place c → "abcabc".

## Approaches

### 1. Greedy Scan of 26 Letters per Position: O(26·n) time, O(26) space
Keep `count[c]` and `nextAllowed[c]`. At each position pick the allowed letter with the largest count (ties: smaller letter); none → "".

### 2. Max-heap + Cooldown Queue ⭐ Go-to: O(n log 26) time, O(26) space
Same greedy rule, with the heap returning the best allowed letter directly.
**Why it's the go-to:** it's the natural extension of LC 767 / LC 621, and the queue makes the k-gap explicit.

## Dry Run (Approach 2)
"aaadbbcc", k = 2. Heap order: count desc, then letter asc.

| pop | output | queue after push | released to heap |
|-----|--------|------------------|------------------|
| a3 | a | (a2) | – |
| b2 | ab | (a2, b1) | a2 |
| a2 | aba | (b1, a1) | b1 |
| c2 | abac | (a1, c1) | a1 |
| a1 | abaca | (c1, a0) | c1 |
| b1 | abacab | (a0, b0) | – (count 0) |
| c1 | abacabc | (b0, c0) | – |
| d1 | **abacabcd** | | |

## Edge Case Check
- k ≤ 1 → s unchanged. ✅
- k > number of distinct letters with repeats → "". ✅
- Exactly fits ("aabbcc", 3) → perfect cycle. ✅

## ⚠️ Pitfalls
- **Releasing from the queue before it has k entries:** the letter would come back too early.
- **Pushing count-0 letters back to the heap:** they'd be "placed" again.
- **Forgetting the final length check:** if the heap empties while letters are still cooling, the answer is "".

## 🎯 What the Interviewer Wants
- Generalising LC 767 with a cooldown queue.
- A clear invariant: the queue holds exactly the last k − 1 (or fewer) placed letters.

## Follow-ups
- **k = 2:** [LC 0767 Reorganize String](../11-0767-reorganize-string/)
- **Count idle slots instead of building the string:** [LC 0621 Task Scheduler](../10-0621-task-scheduler/)
- **Integers, k = 2:** [LC 1054 Distant Barcodes](../12-1054-distant-barcodes/)
