---
number: 622
title: Design Circular Queue
difficulty: Medium
topic: Design
pattern: Fixed array + head index + count (ring buffer)
link: https://leetcode.com/problems/design-circular-queue/
lists: [Interview Extras]
followup_of: []
related: ["0641 Design Circular Deque", "0362 Design Hit Counter", "0232 Implement Queue using Stacks"]
---

# 0622. Design Circular Queue

## ⚡ 30-Second Summary
**Pattern:** Ring buffer
**Key insight:** Keep a fixed array of size k, the index of the front (`head`) and the number of elements (`count`). The rear is computed as `(head + count − 1) % k`, so you never store it. Empty is `count == 0` and full is `count == k`. Storing `count` avoids the classic "head == tail means empty or full?" ambiguity.
**Go-to:** Array + head + count, O(1) per operation, O(k) space

## Problem
Implement a bounded FIFO queue of capacity k that reuses freed slots: `enQueue`, `deQueue` (both return success as a bool), `Front`, `Rear` (−1 if empty), `isEmpty`, `isFull`. [LeetCode](https://leetcode.com/problems/design-circular-queue/)

**Examples:**
```
Input:  ["MyCircularQueue","enQueue","enQueue","enQueue","enQueue","Rear","isFull","deQueue","enQueue","Rear"]
        [[3],[1],[2],[3],[4],[],[],[],[4],[]]
Output: [null,true,true,true,false,3,true,true,true,4]
Why:    The 4th enQueue fails because the queue is full. After one deQueue,
        4 fits into the freed slot and becomes the rear.
```

**Constraints:**
- 1 ≤ k ≤ 1000; values 0..1000; at most 3000 calls.

## Hints
<details><summary>Hint 1</summary>
A plain array where deQueue shifts everything is O(k). How can the front move without moving data?
</details>
<details><summary>Hint 2</summary>
Let indices wrap around with % k. If you track head and tail, how do you tell an empty queue from a full one?
</details>
<details><summary>Hint 3</summary>
Track head and count instead. enQueue writes at (head + count) % k; deQueue moves head = (head + 1) % k; Rear is at (head + count − 1) % k.
</details>

## Clarifying Questions
- What do Front/Rear return on an empty queue? (−1.)
- Can I use a built-in queue/deque? (No, the point is to build the ring.)
- Thread safety? (Not required; good to mention as a follow-up.)

## Example Walkthrough
k = 3: enQueue 1, 2, 3 fills slots 0..2 (head 0, count 3). enQueue 4 → full → false. Rear = slot (0+3−1)%3 = 2 → 3. deQueue → head 1, count 2. enQueue 4 writes slot (1+2)%3 = 0, count 3. Rear = slot (1+3−1)%3 = 0 → 4.

## Approaches

### 1. Linked List: O(1) per op, O(k) space
Singly linked list with head and tail pointers plus a size counter. Correct, but allocates a node per element and ignores the "circular array" intent.

### 2. Array + head + count ⭐ Go-to: O(1) per op, O(k) space
**Why it's the go-to:** no allocation after construction, no empty/full ambiguity, and every method is one or two lines.

## Dry Run (Approach 2)
k = 2. Wrap-around on purpose.

| op | slots | head | count | output |
|----|-------|------|-------|--------|
| enQueue 1 | [1, _] | 0 | 1 | true |
| enQueue 2 | [1, 2] | 0 | 2 | true |
| deQueue | [1, 2] | 1 | 1 | true |
| enQueue 3 | [3, 2] | 1 | 2 | true (wrote slot (1+1)%2 = 0) |
| Front | | | | 2 |
| Rear | | | | 3 (slot (1+2−1)%2 = 0) |

## Edge Case Check
- deQueue on empty → false; Front/Rear → −1. ✅
- k = 1: head and rear are the same slot. ✅
- Many wrap-arounds: indices always stay in [0, k). ✅

## ⚠️ Pitfalls
- **head == tail for both empty and full:** store count (or waste one slot).
- **Rear as `(tail − 1) % k` in C++:** −1 % k is negative; add k first, or use the head + count formula.
- **Forgetting Front/Rear on an empty queue** must return −1, not slot garbage.
- **Clearing slots on deQueue** is unnecessary; just move head.

## 🎯 What the Interviewer Wants
- The modulo wrap-around and a clean answer to "empty vs full".
- O(1) everything with a fixed array.
- Awareness of real uses (I/O buffers, producer/consumer queues) and the locking follow-up.

## Follow-ups
- **Both ends:** LC 0641 Design Circular Deque (not added yet)
- **Ring of time buckets:** [LC 0362 Design Hit Counter](../04-0362-design-hit-counter/)
- **Queue from two stacks:** [LC 0232 Implement Queue using Stacks](../../04-stack/02-0232-implement-queue-using-stacks/)
- **Thread-safe bounded queue:** a mutex plus two condition variables (not full / not empty).
