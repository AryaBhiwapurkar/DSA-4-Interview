---
number: 232
title: Implement Queue using Stacks
difficulty: Easy
topic: Stack
pattern: Two stacks (inbox / outbox), amortized O(1)
link: https://leetcode.com/problems/implement-queue-using-stacks/
lists: [Interview Extras]
followup_of: ["0155 Min Stack"]
related: ["0155 Min Stack", "0225 Implement Stack using Queues", "0622 Design Circular Queue"]
---

# 0232. Implement Queue using Stacks

## ⚡ 30-Second Summary
**Pattern:** Two stacks: an inbox for pushes, an outbox for pops
**Key insight:** Pouring one stack into another reverses it, so the oldest element ends up on top of the outbox. Only pour when the outbox is empty: each element then moves at most once, so every operation is amortized O(1).
**Go-to:** Inbox/outbox stacks, amortized O(1) per op, O(n) space

## Problem
Build a FIFO queue (`push`, `pop`, `peek`, `empty`) using only stack operations (push to top, peek/pop from top, size, is-empty). `pop` and `peek` are only called on a non-empty queue. [LeetCode](https://leetcode.com/problems/implement-queue-using-stacks/)

**Examples:**
```
Input:  ["MyQueue","push","push","peek","pop","empty"]
        [[],[1],[2],[],[],[]]
Output: [null,null,null,1,1,false]
Why:    1 went in first, so it is both the front (peek) and the first one out;
        2 is still inside, so the queue isn't empty.
```

**Constraints:**
- Values 1..9, at most 100 calls.
- `pop` / `peek` are always valid.
- Follow-up: every operation amortized O(1).

## Hints
<details><summary>Hint 1</summary>
What happens to the order of elements if you pop everything from one stack and push it onto another?
</details>
<details><summary>Hint 2</summary>
After pouring, the oldest element is on top. Do you need to pour back after each pop?
</details>
<details><summary>Hint 3</summary>
Keep two stacks. Push always goes to the inbox. For pop/peek, if the outbox is empty, pour the whole inbox into it; then use the outbox top.
</details>

## Clarifying Questions
- Can pop/peek be called on an empty queue? (No, guaranteed.)
- Is amortized O(1) acceptable, or must each op be worst-case O(1)? (Amortized.)
- Which stack operations are allowed? (Only top push/pop/peek, size, empty.)

## Example Walkthrough
push 1, push 2 → inbox [1, 2], outbox [].
peek: outbox empty, so pour: outbox [2, 1] (top is 1) → returns 1.
pop: outbox top is 1 → returns 1, outbox [2].
empty: inbox and outbox are not both empty → false.

## Approaches

### 1. Keep One Stack in Queue Order: O(n) push, O(1) pop/peek, O(n) space
On every push, move everything to a helper stack, push the new value, move everything back. The main stack's top is always the front.

### 2. Inbox / Outbox Stacks ⭐ Go-to: amortized O(1) per op, O(n) space
Push to the inbox; pop/peek from the outbox, refilling it from the inbox only when it is empty.
**Why it's the go-to:** each element is pushed and popped at most twice in total, which gives amortized O(1), and the code is a few lines.

## Dry Run (Approach 2)
Ops: push 1, push 2, pop, push 3, pop, pop, empty (a push arrives between pops).

| op | inbox (bottom→top) | outbox (bottom→top) | output |
|----|--------------------|---------------------|--------|
| push 1 | [1] | [] | null |
| push 2 | [1, 2] | [] | null |
| pop | [] | [2, 1] → pop 1 → [2] | 1 |
| push 3 | [3] | [2] | null |
| pop | [3] | [] (2 popped, no pour needed) | 2 |
| pop | [] | [3] → pop 3 → [] | 3 |
| empty | [] | [] | true |

## Edge Case Check
- Push after a partial drain (3 above): goes to the inbox and waits behind 2. ✅
- Only pushes, then one peek: one O(n) pour, then O(1). ✅
- Single element: push, pop, empty → true. ✅

## ⚠️ Pitfalls
- **Pouring when the outbox isn't empty:** puts newer elements on top of older ones and breaks FIFO order.
- **`empty` checking only one stack:** it must check both.
- **C++ `stack::pop()` returns void:** read `top()` before popping.

## 🎯 What the Interviewer Wants
- The reversal insight and the "pour only when empty" rule.
- A clear amortized argument: each element moves inbox → outbox once.
- Awareness that a single op can still be O(n) (worst case vs amortized).

## Follow-ups
- **The reverse: stack from queues:** LC 0225 Implement Stack using Queues (not added yet)
- **Bounded queue in an array:** [LC 0622 Design Circular Queue](../../19-design/03-0622-design-circular-queue/)
- **Queue with O(1) min:** make both stacks min-stacks, as in [LC 0155 Min Stack](../07-0155-min-stack/)
