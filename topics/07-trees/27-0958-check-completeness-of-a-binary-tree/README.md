---
number: 958
title: Check Completeness of a Binary Tree
difficulty: Medium
topic: Trees
pattern: BFS including nulls: no node may appear after the first null
link: https://leetcode.com/problems/check-completeness-of-a-binary-tree/
lists: [Interview Extras]
followup_of: []
related: ["0222 Count Complete Tree Nodes", "0662 Maximum Width of Binary Tree", "0102 Binary Tree Level Order Traversal"]
---

# 0958. Check Completeness of a Binary Tree

## ⚡ 30-Second Summary
**Pattern:** Level-order scan where nulls are part of the sequence
**Key insight:** A tree is complete exactly when its level-order sequence, nulls included, is "all nodes, then all nulls". Push children even when they're null. Once you pop a null, every later item must also be null. A real node after a null means a gap.
**Go-to:** BFS with a "seen null" flag, O(n) time, O(w) space

## Problem
Return whether a binary tree is complete: every level except possibly the last is completely filled, and the last level's nodes are as far left as possible. [LeetCode](https://leetcode.com/problems/check-completeness-of-a-binary-tree/)

**Examples:**
```
Input:  root = [1,2,3,4,5,6]
Output: true
Why:    The first two levels are full; the last level fills from the left (4, 5, 6).

Input:  root = [1,2,3,4,5,null,7]
Output: false
Why:    7 sits to the right of an empty spot (3's left child).
```

**Constraints:**
- 1 ≤ n ≤ 100.

## Hints
<details><summary>Hint 1</summary>
Write the tree in level order including null positions. What does that sequence look like for a complete tree?
</details>
<details><summary>Hint 2</summary>
Nodes, nodes, nodes, then only nulls. Any node after a null breaks completeness. How do you produce that sequence?
</details>
<details><summary>Hint 3</summary>
BFS that also enqueues null children. Keep a flag "seen a null"; if you pop a real node after the flag is set, return false.
</details>

## Clarifying Questions
- Is a single node complete? (Yes.)
- Can the last level be partly filled? (Yes, as long as it's filled from the left.)
- Is a perfect tree complete? (Yes.)

## Example Walkthrough
`[1,2,3,4,5,null,7]` in level order with nulls: 1, 2, 3, 4, 5, null, 7, … The node 7 comes after the null → false.

## Approaches

### 1. Index Check: O(n) time, O(h) space
Number nodes heap-style (root 0, children 2i + 1 and 2i + 2) and count them. The tree is complete exactly when every index is < n. Stop descending as soon as an index reaches n, so indices never overflow.

### 2. BFS with a Seen-null Flag ⭐ Go-to: O(n) time, O(w) space
Level-order scan over nodes and nulls; a node after a null fails.
**Why it's the go-to:** it matches the definition directly and is very short.

## Dry Run (Approach 2)
`[1,2,3,4,5,6]`

| pop | seen null? | push |
|-----|------------|------|
| 1 | no | 2, 3 |
| 2 | no | 4, 5 |
| 3 | no | 6, null |
| 4, 5, 6 | no | nulls |
| null | → set flag | |
| null, null, … | yes | only nulls remain → **true** |

## Edge Case Check
- Single node → true. ✅
- Root with only a right child `[1,null,2]` → null then 2 → false. ✅
- Last level missing its last nodes `[1,2,3,4]` → true. ✅

## ⚠️ Pitfalls
- **Checking only per level** ("is each level full?"): misses gaps in the middle of the last level.
- **Not enqueuing null children:** then you can't see the gap at all.
- **Index approach without a bound:** indices grow as 2^depth on a skewed tree; stop at index ≥ n.

## 🎯 What the Interviewer Wants
- A crisp property: level order with nulls is nodes-then-nulls.
- A short BFS implementation.
- Optional: the index characterisation (also used by LC 222 and 662).

## Follow-ups
- **Count nodes of a complete tree in O(log² n):** [LC 0222 Count Complete Tree Nodes](../19-0222-count-complete-tree-nodes/)
- **Heap-style indices for widths:** [LC 0662 Maximum Width of Binary Tree](../28-0662-maximum-width-of-binary-tree/)
- **Plain level order:** [LC 0102 Binary Tree Level Order Traversal](../20-0102-binary-tree-level-order-traversal/)
