---
number: 107
title: Binary Tree Level Order Traversal II
difficulty: Medium
topic: Trees
pattern: Level-order BFS, then reverse the list of levels
link: https://leetcode.com/problems/binary-tree-level-order-traversal-ii/
lists: [Interview Extras]
followup_of: ["0102 Binary Tree Level Order Traversal"]
related: ["0102 Binary Tree Level Order Traversal", "0103 Binary Tree Zigzag Level Order Traversal", "0637 Average of Levels in Binary Tree"]
---

# 0107. Binary Tree Level Order Traversal II

## ⚡ 30-Second Summary
**Pattern:** LC 102, then reverse the outer list
**Key insight:** The levels are the same as top-down level order; only their order flips. Collect them with the usual BFS and reverse the list of levels once at the end. Don't insert each level at the front, which is O(levels²) with arrays, and don't reverse the values inside a level.
**Go-to:** BFS + one reverse, O(n) time, O(w) extra space

## Problem
Return the node values level by level from the bottom level up to the root, each level read left to right. [LeetCode](https://leetcode.com/problems/binary-tree-level-order-traversal-ii/)

**Examples:**
```
Input:  root = [3,9,20,null,null,15,7]
Output: [[15,7],[9,20],[3]]
Why:    The deepest level comes first; values inside a level stay left to right.

Input:  root = [1]
Output: [[1]]
Why:    One level.

Input:  root = []
Output: []
Why:    No levels.
```

**Constraints:**
- 0 ≤ n ≤ 2000.

## Hints
<details><summary>Hint 1</summary>
How would you produce the levels top-down (LC 102)?
</details>
<details><summary>Hint 2</summary>
The bottom-up answer has the same levels, just in the opposite order. What's the cheapest way to get that order?
</details>
<details><summary>Hint 3</summary>
Run the normal level-order BFS, collecting one list per level, then reverse the outer list once.
</details>

## Clarifying Questions
- Within a level, still left to right? (Yes; only the level order flips.)
- Empty tree → []? (Yes.)
- Is reversing at the end acceptable? (Yes, it's O(levels).)

## Example Walkthrough
BFS gives [[3], [9,20], [15,7]]. Reversing the outer list gives [[15,7], [9,20], [3]].

## Approaches

### 1. DFS by Depth, then Reverse: O(n) time, O(h) space
Preorder DFS appends each value to `levels[depth]` (creating the list on first visit), then reverse. Left-before-right recursion keeps each level in order.

### 2. BFS, then Reverse ⭐ Go-to: O(n) time, O(w) extra space
Standard level-by-level BFS, one reverse at the end.
**Why it's the go-to:** it's LC 102 plus one line, which is exactly what the interviewer wants to see.

## Dry Run (Approach 2)
`[3,9,20,null,null,15,7]`

| level | queue at start | values |
|-------|----------------|--------|
| 0 | [3] | [3] |
| 1 | [9, 20] | [9, 20] |
| 2 | [15, 7] | [15, 7] |
| reverse | | **[[15,7],[9,20],[3]]** |

## Edge Case Check
- Empty tree → []. ✅
- Chain → one value per level, reversed. ✅

## ⚠️ Pitfalls
- **Inserting each level at index 0** of a vector/list: O(levels²). Collect, then reverse (or use a deque).
- **Reversing the values inside each level** as well: only the outer order changes.
- **Not fixing the level size** before the inner loop: levels bleed into each other.

## 🎯 What the Interviewer Wants
- Reuse LC 102 cleanly.
- A cheap reversal rather than front insertion.

## Follow-ups
- **Top-down:** [LC 0102 Binary Tree Level Order Traversal](../20-0102-binary-tree-level-order-traversal/)
- **Alternate direction per level:** [LC 0103 Binary Tree Zigzag Level Order Traversal](../24-0103-binary-tree-zigzag-level-order-traversal/)
- **One number per level:** [LC 0637 Average of Levels in Binary Tree](../07-0637-average-of-levels-in-binary-tree/)
