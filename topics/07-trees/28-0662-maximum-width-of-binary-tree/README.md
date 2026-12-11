---
number: 662
title: Maximum Width of Binary Tree
difficulty: Medium
topic: Trees
pattern: BFS with heap-style position indices (normalised per level)
link: https://leetcode.com/problems/maximum-width-of-binary-tree/
lists: [Interview Extras]
followup_of: []
related: ["0102 Binary Tree Level Order Traversal", "0958 Check Completeness of a Binary Tree", "0987 Vertical Order Traversal of a Binary Tree"]
---

# 0662. Maximum Width of Binary Tree

## ⚡ 30-Second Summary
**Pattern:** Number nodes like an array-backed heap: children of i are 2i and 2i + 1
**Key insight:** The width of a level counts the gaps between its leftmost and rightmost nodes, so you need positions, not node counts. With heap numbering, width = last index − first index + 1. Indices double every level and overflow quickly. Subtract the level's first index before numbering the children: this keeps the numbers small and doesn't change any differences.
**Go-to:** BFS with per-level normalised indices, O(n) time, O(w) space

## Problem
The width of a level is the number of positions between its leftmost and rightmost non-null nodes, including the null positions in between (as if the level were full). Return the maximum width over all levels. [LeetCode](https://leetcode.com/problems/maximum-width-of-binary-tree/)

**Examples:**
```
Input:  root = [1,3,2,5,3,null,9]
Output: 4
Why:    The last level spans 5, 3, (null), 9: four positions.

Input:  root = [1,3,2,5,null,null,9,6,null,7]
Output: 7
Why:    The last level spans 6 to 7 with five null positions between them.

Input:  root = [1,3,2,5]
Output: 2
Why:    Level 2 (3, 2) has width 2; level 3 holds only 5.
```

**Constraints:**
- 1 ≤ n ≤ 3000; the answer fits in a 32-bit signed int (but raw indices do not).

## Hints
<details><summary>Hint 1</summary>
Counting nodes per level isn't enough, because nulls between nodes count. How could you give every possible position a number?
</details>
<details><summary>Hint 2</summary>
Heap numbering: root = 0, left child = 2i, right child = 2i + 1. Then width = last − first + 1 on each level. What goes wrong on a deep, skinny tree?
</details>
<details><summary>Hint 3</summary>
Indices double per level and overflow after ~63 levels. Before pushing a level's children, subtract that level's first index from each index. Differences stay the same and the numbers stay small.
</details>

## Clarifying Questions
- Do null positions between nodes count? (Yes; nulls outside the ends don't.)
- Can the tree be very deep (3000 nodes in a chain)? (Yes: raw indices overflow.)
- Is the answer guaranteed to fit in an int? (Yes.)

## Example Walkthrough
`[1,3,2,5,3,null,9]`: level 1 index {0}. Level 2: 3 → 0, 2 → 1. Level 3: 5 → 0, 3 → 1 (children of 0), 9 → 3 (right child of 1). Width = 3 − 0 + 1 = 4.

## Approaches

### 1. DFS Recording the First Index per Depth: O(n) time, O(h) space
Preorder DFS with (depth, index); the first index seen at a depth is the leftmost. width = index − first[depth] + 1. Without normalisation the indices reach 2^depth, so use unsigned 64-bit arithmetic: wrapped differences are still correct because the true width fits.

### 2. BFS with Normalised Indices ⭐ Go-to: O(n) time, O(w) space
Process level by level; subtract the level's first index before computing the children's indices.
**Why it's the go-to:** widths are a per-level idea, and normalising inside BFS keeps every number small in any language.

## Dry Run (Approach 2)
`[1,3,2,5,null,null,9,6,null,7]`

| level | (node, normalised index) | width |
|-------|--------------------------|-------|
| 1 | (1, 0) | 1 |
| 2 | (3, 0), (2, 1) | 2 |
| 3 | (5, 0), (9, 3) | 4 |
| 4 | (6, 0) from 5's left; (7, 6) from 9's left (2·3) | **7** |

## Edge Case Check
- Single node → 1. ✅
- A right chain 70 levels deep → raw indices pass 2⁶⁴; normalised ones stay at 0 or 1. ✅
- Single node per level (a zig-zag) → width 1 at each level. ✅

## ⚠️ Pitfalls
- **Raw indices in int/long:** overflow after about 31/63 levels on deep trees.
- **Counting nodes instead of positions:** misses the nulls in between.
- **Normalising by the wrong value:** subtract the level's first index (the front of the queue at level start), not the parent's index.

## 🎯 What the Interviewer Wants
- Heap-style numbering to account for gaps.
- The overflow problem and the normalisation fix.
- Clean level-by-level BFS.

## Follow-ups
- **Plain level order:** [LC 0102 Binary Tree Level Order Traversal](../20-0102-binary-tree-level-order-traversal/)
- **The same indices decide completeness:** [LC 0958 Check Completeness of a Binary Tree](../27-0958-check-completeness-of-a-binary-tree/)
- **Columns instead of heap positions:** [LC 0987 Vertical Order Traversal of a Binary Tree](../61-0987-vertical-order-traversal-of-a-binary-tree/)
