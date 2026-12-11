---
number: 767
title: Reorganize String
difficulty: Medium
topic: Heap / Priority Queue
pattern: Greedy with a max-heap of counts (take the two most frequent)
link: https://leetcode.com/problems/reorganize-string/
lists: [Interview Extras]
followup_of: []
related: ["0621 Task Scheduler", "0358 Rearrange String k Distance Apart", "1054 Distant Barcodes"]
---

# 0767. Reorganize String

## ⚡ 30-Second Summary
**Pattern:** Max-heap of (count, char), pop two at a time
**Key insight:** The arrangement is possible iff the most frequent letter appears at most ⌈n/2⌉ times. Greedily place the two most frequent letters side by side; they differ, so no two equal letters touch, and the counts stay as level as possible. Even simpler: fill even indices with the most frequent letter first, then the rest.
**Go-to:** Max-heap, pop two, O(n log σ) time (σ = 26), O(σ) space

## Problem
Rearrange the letters of a string so that no two adjacent letters are equal. Return any valid arrangement, or `""` if none exists. [LeetCode](https://leetcode.com/problems/reorganize-string/)

**Examples:**
```
Input:  s = "aab"
Output: "aba"
Why:    The two a's need a b between them.

Input:  s = "aaab"
Output: ""
Why:    Three a's need at least two separators; there is only one b.
```

**Constraints:**
- 1 ≤ n ≤ 500; lowercase letters.

## Hints
<details><summary>Hint 1</summary>
When is it impossible? Think about the most frequent letter.
</details>
<details><summary>Hint 2</summary>
If it appears more than (n + 1) / 2 times, two copies must touch. Otherwise, which letters should you place first?
</details>
<details><summary>Hint 3</summary>
Max-heap of counts. Pop the top two, append both, decrement and push back if still positive. If one letter is left with count 1, append it; with more, return "".
</details>

## Clarifying Questions
- Any valid answer accepted? (Yes.)
- Alphabet? (Lowercase only, so the heap has at most 26 entries.)
- Return value when impossible? (Empty string.)

## Example Walkthrough
"vvvlo": counts v3, l1, o1. Pop v, l → "vl"; v back with 2. Pop v, o → "vlvo"; v back with 1. One letter left with count 1 → "vlvov".

## Approaches

### 1. Max-heap, Pop Two ⭐ Go-to: O(n log σ) time, O(σ) space
Always place the two most frequent remaining letters.
**Why it's the go-to:** easy to argue correct, and the same heap idea solves LC 621 and LC 358.

### 2. Even-Index Fill: O(n + σ) time, O(σ) space
Check the max count; write the most frequent letter at indices 0, 2, 4, …, then the other letters continuing over even indices and wrapping to 1, 3, 5, …. The most frequent letter can't touch itself, and every other letter has fewer than ⌈n/2⌉ copies, so it can't either. Mention it as the O(n) alternative.

## Dry Run (Approach 1)
"aaab": counts a3, b1.

| heap | pop | output | push back |
|------|-----|--------|-----------|
| (a3, b1) | a, b | "ab" | a2 |
| (a2) | only one left | count 2 > 1 | → **""** |

## Edge Case Check
- Single letter → itself. ✅
- "aa" → "". ✅
- Max count exactly ⌈n/2⌉ with odd n ("aab") → that letter sits at both ends. ✅

## ⚠️ Pitfalls
- **Popping one at a time without a "previous" guard:** you can place the same letter twice in a row.
- **Python `heapq` is a min-heap:** push `(-count, ch)`.
- **C++ tie order:** `priority_queue<pair<int,char>>` breaks ties by the larger char. Harmless, but outputs differ from Python unless you store `-ch`.

## 🎯 What the Interviewer Wants
- The feasibility condition (max ≤ ⌈n/2⌉).
- The greedy heap, with a short argument for why it works.
- Awareness of the O(n) even-index trick.

## Follow-ups
- **Minimum time with cooldown n:** [LC 0621 Task Scheduler](../10-0621-task-scheduler/)
- **Same letters at least k apart:** [LC 0358 Rearrange String k Distance Apart](../17-0358-rearrange-string-k-distance-apart/)
- **Same problem on integers:** [LC 1054 Distant Barcodes](../12-1054-distant-barcodes/)
