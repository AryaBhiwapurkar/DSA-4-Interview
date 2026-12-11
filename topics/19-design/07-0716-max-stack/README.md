---
number: 716
title: Max Stack
difficulty: Hard
topic: Design
pattern: Stack + max-heap sharing ids, lazy deletion
link: https://leetcode.com/problems/max-stack/
lists: [Interview Extras]
followup_of: ["0155 Min Stack"]
related: ["0155 Min Stack", "0460 LFU Cache", "0895 Maximum Frequency Stack"]
---

# 0716. Max Stack

## ⚡ 30-Second Summary
**Pattern:** Two views of the same elements, with lazy deletion
**Key insight:** `popMax` removes an element from the **middle** of the stack, so the Min Stack trick (max-so-far per entry) can't do it fast. Give every pushed element a unique, increasing id and put `(value, id)` into both a stack and a max-heap. Removing through one view marks the id as deleted; the other view skips deleted ids when it reaches them. For equal values the larger id is nearer the top, so ordering the heap by (value, id) picks the top-most max.
**Go-to:** Stack + heap + deleted set, O(log n) amortized for push/pop/popMax, O(1) amortized top/peekMax

## Problem
(LeetCode Premium.) Design a stack that also supports `peekMax` (largest value) and `popMax` (remove and return the largest value; if several are tied, remove the one closest to the top), along with `push`, `pop` and `top`. Calls are only made on a non-empty stack. [LeetCode](https://leetcode.com/problems/max-stack/)

**Examples:**
```
Input:  ["MaxStack","push","push","push","top","popMax","top","peekMax","pop","top"]
        [[],[5],[1],[5],[],[],[],[],[],[]]
Output: [null,null,null,null,5,5,1,5,1,5]
Why:    popMax removes the top 5 (the later one), leaving [5, 1]. The max
        is still the bottom 5; after pop removes 1, the top is that 5.
```

**Constraints:**
- Values fit in 32-bit ints; at most 10⁵ calls; follow-up: O(1) top, O(log n) for the rest.

## Hints
<details><summary>Hint 1</summary>
Min Stack stored the max-so-far per entry. Why does that break when you remove the max from the middle?
</details>
<details><summary>Hint 2</summary>
You need the stack order and the value order at the same time. Keep two structures over the same elements. How do they agree on what was removed?
</details>
<details><summary>Hint 3</summary>
Tag each push with a counter id. Push (val, id) to a stack and a max-heap ordered by (val, id). On pop/popMax, mark the id removed; top/peekMax first discard entries whose id is marked.
</details>

## Clarifying Questions
- Ties in popMax? (Remove the one nearest the top.)
- Calls on an empty stack? (Never.)
- Target complexity? (O(log n) per op; top in O(1).)

## Example Walkthrough
Push 5 (id 0), 1 (id 1), 5 (id 2). Heap top is (5, 2) because the id breaks the tie → popMax removes id 2. The stack top is still (5, 2), but it's marked deleted, so top discards it and returns 1. peekMax: heap top (5, 0) → 5. pop removes (1, 1). top → 5.

## Approaches

### 1. Two Stacks (Value, Max-so-far): O(1) push/pop/top/peekMax, O(n) popMax, O(n) space
popMax pops into a buffer until it reaches the max, drops it, and pushes the buffer back.

### 2. Stack + Max-heap + Lazy Deletion ⭐ Go-to: O(log n) amortized, O(n) space
**Why it's the go-to:** codes the same way in C++ and Python, needs no custom linked list, and every element is cleaned from each view at most once.

(Alternative with the same bounds: a doubly linked list for stack order plus a sorted map value → list of nodes. Natural in C++/Java, but Python has no built-in sorted map.)

## Dry Run (Approach 2)
Ops: push 1, push 5, push 5, popMax, top, pop, peekMax.

| op | stack (val,id) | heap top | deleted | output |
|----|----------------|----------|---------|--------|
| push 1, 5, 5 | (1,0) (5,1) (5,2) | (5,2) | {} | null ×3 |
| popMax | same | (5,2) popped | {2} | 5 |
| top | discard (5,2) → top (5,1) | | {} | 5 |
| pop | (1,0) | | {1} | 5 |
| peekMax | | discard (5,1) → (1,0) | {} | 1 |

## Edge Case Check
- Equal maxima → the later push goes first (id tie-break). ✅
- popMax of the element that's also on top → the stack view skips it later. ✅
- Single element → every view agrees. ✅

## ⚠️ Pitfalls
- **Heap ordered by value only:** ties pop an arbitrary copy, not the top-most one.
- **Deleting by value instead of id:** removes the wrong duplicate.
- **Forgetting to clean before reading** top or peekMax returns a deleted element.
- **Python `heapq` is a min-heap:** push (−val, −id) so the largest value, then largest id, comes first.

## 🎯 What the Interviewer Wants
- Explaining why the Min Stack approach fails for popMax.
- Lazy deletion with unique ids, and the tie-break rule.
- Mentioning the linked list + sorted map alternative and the amortized analysis.

## Follow-ups
- **Without popMax:** [LC 0155 Min Stack](../../04-stack/07-0155-min-stack/)
- **Map + linked lists for O(1) bookkeeping:** [LC 0460 LFU Cache](../08-0460-lfu-cache/)
- **Pop the most frequent element:** [LC 0895 Maximum Frequency Stack](../06-0895-maximum-frequency-stack/)
