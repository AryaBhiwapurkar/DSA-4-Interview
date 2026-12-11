---
number: 725
title: Split Linked List in Parts
difficulty: Medium
topic: Linked List
pattern: Count length, then cut sizes n/k (+1 for the first n%k)
link: https://leetcode.com/problems/split-linked-list-in-parts/
lists: [Interview Extras]
followup_of: ["0061 Rotate List"]
related: ["0061 Rotate List", "0086 Partition List", "0328 Odd Even Linked List"]
---

# 0725. Split Linked List in Parts

## ⚡ 30-Second Summary
**Pattern:** Two passes: measure, then cut
**Key insight:** Sizes are fixed by arithmetic before you touch a pointer: every part gets `n / k` nodes and the first `n % k` parts get one extra. Then walk once, cutting after each part's last node (`tail.next = null`). Parts past the end are just empty (null).
**Go-to:** Count + cut in place, O(n + k) time, O(1) extra space (besides the output)

## Problem
Split a linked list into `k` consecutive parts whose sizes differ by at most one, with earlier parts never smaller than later ones. Return the `k` part heads (null for empty parts). [LeetCode](https://leetcode.com/problems/split-linked-list-in-parts/)

**Examples:**
```
Input:  head = [1,2,3], k = 5
Output: [[1],[2],[3],[],[]]
Why:    3 nodes over 5 parts: one node each, then two empty parts.

Input:  head = [1,2,3,4,5,6,7,8,9,10], k = 3
Output: [[1,2,3,4],[5,6,7],[8,9,10]]
Why:    10 = 3·3 + 1, so the first part gets the extra node.
```

**Constraints:**
- 0 ≤ n ≤ 1000; 1 ≤ k ≤ 50.

## Hints
<details><summary>Hint 1</summary>
Can you decide each part's size before splitting anything?
</details>
<details><summary>Hint 2</summary>
Base size n / k, and the remainder n % k goes one each to the first parts.
</details>
<details><summary>Hint 3</summary>
Count n. For part i, size = n/k + (i < n%k). Record the current node as the part head, advance size−1 nodes, save next, set next to null, continue from the saved node.
</details>

## Clarifying Questions
- Must I reuse the original nodes? (Yes, cutting in place is expected; copying also passes.)
- k > n? (Extra parts are null.)
- Empty list? (k nulls.)

## Example Walkthrough
n = 10, k = 3 → base 3, extra 1. Part 0: 4 nodes (1–4), cut after 4. Part 1: 3 nodes (5–7). Part 2: 3 nodes (8–10).

## Approaches

### 1. Copy Values, Build New Lists: O(n + k) time, O(n) space
Collect values into an array, then build each part from fresh nodes. Simple, but allocates new nodes.

### 2. Count + Cut in Place ⭐ Go-to: O(n + k) time, O(1) extra space
**Why it's the go-to:** no allocation, and the size arithmetic is the real content of the question.

## Dry Run (Approach 2)
head = [1,2,3,4], k = 3 → n = 4, base 1, extra 1.

| part | size | head | cut after | rest |
|------|------|------|-----------|------|
| 0 | 2 | 1 | 2 | 3→4 |
| 1 | 1 | 3 | 3 | 4 |
| 2 | 1 | 4 | 4 | null |

Result **[[1,2],[3],[4]]**.

## Edge Case Check
- k > n → trailing nulls. ✅
- n divisible by k → equal parts. ✅
- Empty list → all nulls. ✅

## ⚠️ Pitfalls
- **Giving the extra nodes to the last parts:** earlier parts must be the bigger ones.
- **Forgetting to cut:** without `tail.next = null`, each part still runs to the end of the list.
- **Advancing size steps instead of size − 1:** the cut lands one node too late.

## 🎯 What the Interviewer Wants
- The `n / k` and `n % k` split, decided up front.
- Clean in-place cutting with a saved next pointer.

## Follow-ups
- **Count first, then rewire:** [LC 0061 Rotate List](../19-0061-rotate-list/)
- **Split by a predicate instead of size:** [LC 0086 Partition List](../16-0086-partition-list/)
- **Split by position parity:** [LC 0328 Odd Even Linked List](../15-0328-odd-even-linked-list/)
