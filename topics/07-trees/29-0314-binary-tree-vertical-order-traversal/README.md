---
number: 314
title: Binary Tree Vertical Order Traversal
difficulty: Medium
topic: Trees
pattern: BFS carrying a column index, columns from min to max
link: https://leetcode.com/problems/binary-tree-vertical-order-traversal/
lists: [Interview Extras]
followup_of: []
related: ["0987 Vertical Order Traversal of a Binary Tree", "0102 Binary Tree Level Order Traversal", "0199 Binary Tree Right Side View"]
---

# 0314. Binary Tree Vertical Order Traversal

## ⚡ 30-Second Summary
**Pattern:** BFS with (node, column)
**Key insight:** Give the root column 0, a left child column − 1, a right child column + 1. BFS visits nodes top to bottom and, within a level, left to right, which is exactly the order required inside each column. So append each node to `cols[col]` as BFS pops it, track the min and max column, and output columns min..max. No sorting needed.
**Go-to:** BFS with column map, O(n) time, O(n) space

## Problem
(LeetCode Premium.) Return the tree's values column by column, from the leftmost column to the rightmost. Within a column, list values top to bottom; nodes in the same row and column are listed left to right. [LeetCode](https://leetcode.com/problems/binary-tree-vertical-order-traversal/)

**Examples:**
```
Input:  root = [3,9,20,null,null,15,7]
Output: [[9],[3,15],[20],[7]]
Why:    9 is at column −1; 3 and 15 share column 0 (3 is higher); 20 at +1; 7 at +2.

Input:  root = [3,9,8,4,0,1,7]
Output: [[4],[9],[3,0,1],[8],[7]]
Why:    0 (under 9) and 1 (under 8) are both at row 2, column 0; 0 is further left, so it comes first.

Input:  root = [3,9,8,4,0,1,7,null,null,null,2,5]
Output: [[4],[9,5],[3,0,1],[8,2],[7]]
Why:    5 (left child of 1) lands in column −1 under 9; 2 (right child of 0) lands in column +1 under 8.
```

**Constraints:**
- 0 ≤ n ≤ 100.

## Hints
<details><summary>Hint 1</summary>
Assign each node a column number. How does a child's column relate to its parent's?
</details>
<details><summary>Hint 2</summary>
Inside a column, the order is top to bottom, then left to right. Which traversal produces nodes in exactly that order?
</details>
<details><summary>Hint 3</summary>
BFS with (node, col). Append node.val to cols[col] when popped; push (left, col − 1) and (right, col + 1). Output cols from the min to the max column.
</details>

## Clarifying Questions
- Same row and column: order? (Left to right, i.e. BFS order. LC 987 sorts by value instead.)
- Empty tree? (Return [].)
- Return values or nodes? (Values.)

## Example Walkthrough
Example 2: BFS pops 3 (col 0), 9 (−1), 8 (+1), 4 (−2), 0 (0), 1 (0), 7 (+2). Columns: −2: [4], −1: [9], 0: [3,0,1], 1: [8], 2: [7].

## Approaches

### 1. DFS + Sort: O(n log n) time, O(n) space
DFS records (col, row, order-of-visit, val); sort by col, then row, then visit order (preorder visits same-row nodes left to right), then group by column.

### 2. BFS with Column Map ⭐ Go-to: O(n) time, O(n) space
BFS order already gives the required within-column order; only columns need arranging, and min/max tracking does that.
**Why it's the go-to:** no sort, and it reuses the plain level-order template.

## Dry Run (Approach 2)
`[3,9,20,null,null,15,7]`

| pop (node, col) | cols after | min..max |
|-----------------|------------|----------|
| (3, 0) | 0:[3] | 0..0 |
| (9, −1) | −1:[9] | −1..0 |
| (20, 1) | 1:[20] | −1..1 |
| (15, 0) | 0:[3,15] | −1..1 |
| (7, 2) | 2:[7] | −1..2 |

Output columns −1..2: **[[9],[3,15],[20],[7]]**.

## Edge Case Check
- Empty tree → []. ✅
- Single node → [[val]]. ✅
- A deep node landing in a column next to a shallow one → BFS keeps rows in order. ✅

## ⚠️ Pitfalls
- **Plain DFS without sorting by row:** a deep left-subtree node would appear above a shallower node in the same column.
- **Sorting by value inside a column:** that's LC 987, not this problem.
- **Iterating a hash map's keys directly:** unordered; use min..max or an ordered map.

## 🎯 What the Interviewer Wants
- Recognising that BFS order equals the required order.
- Column indexing and min/max bookkeeping instead of sorting.

## Follow-ups
- **Ties sorted by value:** [LC 0987 Vertical Order Traversal of a Binary Tree](../61-0987-vertical-order-traversal-of-a-binary-tree/)
- **Plain level order:** [LC 0102 Binary Tree Level Order Traversal](../20-0102-binary-tree-level-order-traversal/)
- **One node per level:** [LC 0199 Binary Tree Right Side View](../21-0199-binary-tree-right-side-view/)
