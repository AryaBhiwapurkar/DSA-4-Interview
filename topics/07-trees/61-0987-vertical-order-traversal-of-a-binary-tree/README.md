---
number: 987
title: Vertical Order Traversal of a Binary Tree
difficulty: Hard
topic: Trees
pattern: Collect (column, row, value) for every node, sort, group by column
link: https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/
lists: [Interview Extras]
followup_of: []
related: ["0314 Binary Tree Vertical Order Traversal", "0102 Binary Tree Level Order Traversal", "0662 Maximum Width of Binary Tree"]
---

# 0987. Vertical Order Traversal of a Binary Tree

## ⚡ 30-Second Summary
**Pattern:** Coordinates + one sort
**Key insight:** Give the root (row 0, column 0); a left child is (row + 1, col − 1), a right child (row + 1, col + 1). The required order is: column, then row (top to bottom), then value for nodes sharing a cell. That's just sorting the triples (col, row, val). After sorting, split the list wherever the column changes.
**Go-to:** DFS collecting triples + one sort, O(n log n) time, O(n) space

## Problem
Return the tree's columns from left to right. Within a column, list nodes top to bottom. When two nodes share the same row and column, put the smaller value first. [LeetCode](https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/)

**Examples:**
```
Input:  root = [3,9,20,null,null,15,7]
Output: [[9],[3,15],[20],[7]]
Why:    Columns -1..2; 3 (row 0) comes before 15 (row 2) in column 0.

Input:  root = [1,2,3,4,5,6,7]
Output: [[4],[2],[1,5,6],[3],[7]]
Why:    5 and 6 share row 2, column 0, so they're sorted by value after 1.

Input:  root = [1,2,3,4,6,5,7]
Output: [[4],[2],[1,5,6],[3],[7]]
Why:    Same cells as before with 5 and 6 swapped; the value tie-break gives the same answer.
```

**Constraints:**
- 1 ≤ n ≤ 1000; values in [0, 1000].

## Hints
<details><summary>Hint 1</summary>
Give every node a (row, column). How do the children's coordinates relate to their parent's?
</details>
<details><summary>Hint 2</summary>
Write down the ordering rule as keys: column first, then row, then value. Which single operation produces exactly that order?
</details>
<details><summary>Hint 3</summary>
Collect (col, row, val) for every node, sort the list, then walk it and start a new group whenever col changes.
</details>

## Clarifying Questions
- Same row and column: order by value? (Yes, that's the difference from LC 314, which orders those left to right.)
- Return the columns from leftmost to rightmost? (Yes.)
- Duplicate values allowed? (Yes; they simply sit next to each other.)

## Example Walkthrough
`[1,2,3,4,5,6,7]`: the triples are (0,0,1), (−1,1,2), (1,1,3), (−2,2,4), (0,2,5), (0,2,6), (2,2,7). Sorted: (−2,2,4) (−1,1,2) (0,0,1) (0,2,5) (0,2,6) (1,1,3) (2,2,7). Grouped by column: [4] [2] [1,5,6] [3] [7].

## Approaches

### 1. DFS + Global Sort ⭐ Go-to: O(n log n) time, O(n) space
One traversal to collect triples, one sort, one grouping pass.
**Why it's the go-to:** the ordering rule maps straight onto a tuple sort, so there's no custom comparator logic to get wrong.

### 2. BFS into Columns, Sort Each Column: O(n log n) time, O(n) space
BFS records (row, val) per column in an ordered map (or track the min/max column). Then sort each column by (row, val). Same complexity; useful if you already have a BFS.

## Dry Run (Approach 1)
`[3,9,20,null,null,15,7]`

| node | (col, row) | sorted position |
|------|------------|-----------------|
| 3 | (0, 0) | 2nd |
| 9 | (−1, 1) | 1st |
| 20 | (1, 1) | 4th |
| 15 | (0, 2) | 3rd |
| 7 | (2, 2) | 5th |

Groups: col −1 → [9], col 0 → [3, 15], col 1 → [20], col 2 → [7] = **[[9],[3,15],[20],[7]]**.

## Edge Case Check
- Single node → [[val]]. ✅
- Duplicate values in one cell (`[3,1,4,0,2,2]`) → both kept: column 0 is [3,2,2]. ✅
- A long left chain → n columns of one node each. ✅

## ⚠️ Pitfalls
- **Using BFS order for ties** (that's LC 314). This problem breaks same-cell ties by value.
- **Sorting by (row, col)** instead of (col, row).
- **Assuming columns start at 0:** they go negative; sort, or offset by the min column.

## 🎯 What the Interviewer Wants
- Clear coordinates and the exact sort key.
- Clean grouping after the sort.
- Know the LC 314 difference (BFS order vs value order for ties).

## Follow-ups
- **Ties broken by left-to-right BFS order:** [LC 0314 Binary Tree Vertical Order Traversal](../29-0314-binary-tree-vertical-order-traversal/)
- **Plain level order:** [LC 0102 Binary Tree Level Order Traversal](../20-0102-binary-tree-level-order-traversal/)
- **Horizontal positions per level:** [LC 0662 Maximum Width of Binary Tree](../28-0662-maximum-width-of-binary-tree/)
