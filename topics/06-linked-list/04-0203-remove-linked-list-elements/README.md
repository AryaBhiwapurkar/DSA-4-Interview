---
number: 203
title: Remove Linked List Elements
difficulty: Easy
topic: Linked List
pattern: Dummy head + predecessor pointer
link: https://leetcode.com/problems/remove-linked-list-elements/
lists: [Interview Extras]
followup_of: ["0083 Remove Duplicates from Sorted List"]
related: ["0083 Remove Duplicates from Sorted List", "0019 Remove Nth Node From End of List", "0082 Remove Duplicates from Sorted List II"]
---

# 0203. Remove Linked List Elements

## ⚡ 30-Second Summary
**Pattern:** Dummy head
**Key insight:** Deleting a node means rewiring its **predecessor**, and the head has none. A dummy node in front of the head gives every real node a predecessor, so "remove the head" stops being a special case. Walk with `prev`: if `prev.next` matches, skip it; otherwise advance.
**Go-to:** Dummy head + iterative scan, O(n) time, O(1) space

## Problem
Given the head of a linked list and a value `val`, remove every node whose value equals `val` and return the new head. [LeetCode](https://leetcode.com/problems/remove-linked-list-elements/)

**Examples:**
```
Input:  head = [1,2,6,3,4,5,6], val = 6
Output: [1,2,3,4,5]
Why:    Both 6s disappear, including the last node.

Input:  head = [], val = 1
Output: []
Why:    Nothing to remove.

Input:  head = [7,7,7,7], val = 7
Output: []
Why:    Every node matches, so the head keeps moving until the list is empty.
```

**Constraints:**
- 0 ≤ n ≤ 10⁴; node values and val in [0, 50].

## Hints
<details><summary>Hint 1</summary>
To delete a node, which node's pointer do you have to change?
</details>
<details><summary>Hint 2</summary>
The head has no predecessor. How can you give it one so all deletions look the same?
</details>
<details><summary>Hint 3</summary>
Put a dummy node before the head. Keep prev at the last kept node: if prev.next matches, set prev.next = prev.next.next (don't move prev); else move prev forward. Return dummy.next.
</details>

## Clarifying Questions
- Can the head itself (or every node) match? (Yes, see example 3.)
- Should I free removed nodes in C++? (Mention it; LeetCode doesn't require it.)
- Empty list possible? (Yes.)

## Example Walkthrough
[1,2,6,3], val = 6: dummy→1→2→6→3. prev = dummy: 1 kept, prev = 1; 2 kept, prev = 2; next is 6 → skip, prev stays on 2, now next is 3 → kept. Result 1→2→3.

## Approaches

### 1. Recursion: O(n) time, O(n) space
`head.next = remove(head.next)`, then return `head.next` if head matches, else head. Clean, but uses the call stack (10⁴ frames).

### 2. Dummy Head + Iterative Scan ⭐ Go-to: O(n) time, O(1) space
**Why it's the go-to:** constant space, and the dummy-head trick is reused in half the linked-list problems.

## Dry Run (Approach 2)
head = [7,7,1], val = 7.

| prev | prev.next | action | list after |
|------|-----------|--------|------------|
| dummy | 7 | skip | dummy→7→1 |
| dummy | 7 | skip | dummy→1 |
| dummy | 1 | keep, prev = 1 | dummy→1 |
| 1 | null | stop | **[1]** |

## Edge Case Check
- Empty list → []. ✅
- All nodes match → []. ✅
- Consecutive matches → prev doesn't advance after a skip, so both go. ✅

## ⚠️ Pitfalls
- **Advancing prev after a deletion:** skips checking the new `prev.next`, so consecutive matches survive.
- **Returning `head` instead of `dummy.next`:** wrong when the old head was removed.
- **C++ stack dummy:** `ListNode dummy(0, head)` is fine; don't return `&dummy`.

## 🎯 What the Interviewer Wants
- The dummy-head trick, explained in one sentence.
- Correct handling of consecutive and head deletions.

## Follow-ups
- **Delete duplicates in a sorted list:** [LC 0083 Remove Duplicates from Sorted List](../02-0083-remove-duplicates-from-sorted-list/)
- **Delete all copies of duplicated values:** [LC 0082 Remove Duplicates from Sorted List II](../11-0082-remove-duplicates-from-sorted-list-ii/)
- **Delete by position from the end:** [LC 0019 Remove Nth Node From End of List](../09-0019-remove-nth-node-from-end-of-list/)
