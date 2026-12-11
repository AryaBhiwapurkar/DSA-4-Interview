---
number: 1721
title: Swapping Nodes in a Linked List
difficulty: Medium
topic: Linked List
pattern: Gap pointers find the k-th node from the end in one pass
link: https://leetcode.com/problems/swapping-nodes-in-a-linked-list/
lists: [Interview Extras]
followup_of: ["0019 Remove Nth Node From End of List"]
related: ["0019 Remove Nth Node From End of List", "0024 Swap Nodes in Pairs", "0876 Middle of the Linked List"]
---

# 1721. Swapping Nodes in a Linked List

## ⚡ 30-Second Summary
**Pattern:** Gap pointers (same trick as 0019)
**Key insight:** The k-th node from the start is k − 1 steps from the head. To reach the k-th from the **end** in the same pass, start a second pointer at the head once the first one stands on node k, and move both until the first reaches the last node. Then swap the two **values**, which the problem allows.
**Go-to:** One pass with a gap pointer, O(n) time, O(1) space

## Problem
Given a linked list and `k`, swap the values of the k-th node from the beginning and the k-th node from the end (1-indexed). Return the head. [LeetCode](https://leetcode.com/problems/swapping-nodes-in-a-linked-list/)

**Examples:**
```
Input:  head = [1,2,3,4,5], k = 2
Output: [1,4,3,2,5]
Why:    2nd from the start is 2 and 2nd from the end is 4; they trade places.

Input:  head = [7,9,6,6,7,8,3,0,9,5], k = 5
Output: [7,9,6,6,8,7,3,0,9,5]
Why:    5th from the start (7) and 5th from the end (8) are neighbours here.
```

**Constraints:**
- 1 ≤ k ≤ n ≤ 10⁵; values in [0, 100].

## Hints
<details><summary>Hint 1</summary>
Finding the k-th node from the end usually needs the length. Can you avoid the second pass?
</details>
<details><summary>Hint 2</summary>
Keep two pointers k − 1 nodes apart. When the front one is on the last node, where is the back one?
</details>
<details><summary>Hint 3</summary>
Walk first to node k (save it). Start second at head; move first and second together until first.next is null. second is now k-th from the end. Swap first-saved.val and second.val.
</details>

## Clarifying Questions
- Swap values or relink nodes? (Values are accepted; relinking is a follow-up with prev pointers and adjacency cases.)
- Can both positions be the same node (odd n, middle)? (Yes; swapping a value with itself is fine.)
- 1-indexed k? (Yes.)

## Example Walkthrough
[1,2,3,4,5], k = 2: first walks to node 2 (saved). second = 1. Move both: first 3/second 2, first 4/second 3, first 5/second 4 → first.next is null. Swap 2 and 4.

## Approaches

### 1. Count Length, Then Walk Twice: O(n) time, O(1) space
Get n, then the k-th from the end is the (n − k + 1)-th from the start. Walk to both and swap. Two passes.

### 2. One Pass with a Gap Pointer ⭐ Go-to: O(n) time, O(1) space
**Why it's the go-to:** single pass, and it's the same move as 0019, which interviewers like to connect.

## Dry Run (Approach 2)
head = [1,2,3], k = 1.

| step | front | back | note |
|------|-------|------|------|
| start | 1 | – | front is node k = 1, saved |
| init | 1 | 1 | back starts at head |
| move | 2 | 2 | |
| move | 3 | 3 | front.next null → stop |

Swap 1 and 3 → **[3,2,1]**.

## Edge Case Check
- n = 1 → swap with itself. ✅
- k = 1 or k = n → swaps head and tail. ✅
- Same node in the middle → unchanged. ✅

## ⚠️ Pitfalls
- **Off by one in the gap:** walk k − 1 steps from head to reach node k, not k steps.
- **Losing the first node:** save it before you keep moving the front pointer.
- **Relinking instead of swapping values:** much harder (adjacent nodes, head changes); only do it if asked.

## 🎯 What the Interviewer Wants
- The gap-pointer trick for "k-th from the end", and its link to 0019.
- Awareness that a node swap (not values) needs predecessors and the adjacent case.

## Follow-ups
- **Same gap trick, delete instead of swap:** [LC 0019 Remove Nth Node From End of List](../09-0019-remove-nth-node-from-end-of-list/)
- **Swap by relinking:** [LC 0024 Swap Nodes in Pairs](../17-0024-swap-nodes-in-pairs/)
- **Another pointer-speed trick:** [LC 0876 Middle of the Linked List](../05-0876-middle-of-the-linked-list/)
