---
number: 111
title: Minimum Depth of Binary Tree
difficulty: Easy
topic: Trees
pattern: BFS that stops at the first leaf
link: https://leetcode.com/problems/minimum-depth-of-binary-tree/
lists: [Interview Extras]
followup_of: ["0104 Maximum Depth of Binary Tree"]
related: ["0104 Maximum Depth of Binary Tree", "0102 Binary Tree Level Order Traversal", "0110 Balanced Binary Tree"]
---

# 0111. Minimum Depth of Binary Tree

## ⚡ 30-Second Summary
**Pattern:** Level-order BFS; the first leaf you meet is the shallowest
**Key insight:** The minimum depth is the number of nodes on the shortest root-to-**leaf** path. A null child is not a leaf, so `1 + min(left, right)` is wrong when a node has only one child. BFS avoids the trap and can stop early: the first node with no children ends the search.
**Go-to:** BFS with early exit, O(n) time worst, O(w) space

## Problem
Return the number of nodes on the shortest path from the root down to a leaf (a node with no children). An empty tree has depth 0. [LeetCode](https://leetcode.com/problems/minimum-depth-of-binary-tree/)

**Examples:**
```
Input:  root = [3,9,20,null,null,15,7]
Output: 2
Why:    9 is a leaf right under the root.

Input:  root = [2,null,3,null,4,null,5,null,6]
Output: 5
Why:    The tree is a chain; the only leaf is 6, five nodes down.
```

**Constraints:**
- 0 ≤ n ≤ 10⁵ (a chain that deep can overflow a recursive solution's stack in some languages).

## Hints
<details><summary>Hint 1</summary>
Max depth is 1 + max(left, right). Why doesn't 1 + min(left, right) work for min depth?
</details>
<details><summary>Hint 2</summary>
For a node with only a right child, min(0, right) picks the missing side, which isn't a path to a leaf. What should happen instead?
</details>
<details><summary>Hint 3</summary>
Either recurse only into children that exist, or BFS level by level and return the level number of the first node with no children.
</details>

## Clarifying Questions
- Depth counts nodes, not edges? (Nodes: a single node has depth 1.)
- Empty tree? (0.)
- Is a node with one child a leaf? (No.)

## Example Walkthrough
`[3,9,20,null,null,15,7]`: level 1 is {3}, which has children. Level 2 is {9, 20}; 9 has no children → return 2. BFS never looks at 15 or 7.

## Approaches

### 1. Recursive DFS: O(n) time, O(h) space
If one child is missing, return 1 + the depth of the other; if both exist, 1 + the min. It visits every node even when a leaf sits right under the root.

### 2. BFS with Early Exit ⭐ Go-to: O(n) worst, O(w) space
Process level by level and return at the first leaf.
**Why it's the go-to:** stops as soon as the answer is known, and avoids both the one-child trap and deep recursion.

## Dry Run (Approach 2)
`[1,2,3,4,null,null,5,6]`: 2 has only child 4, 3 has only child 5, and 4 has child 6.

| depth | node | children? | action |
|-------|------|-----------|--------|
| 1 | 1 | 2, 3 | enqueue both |
| 2 | 2 | 4 | enqueue 4 |
| 2 | 3 | 5 | enqueue 5 |
| 3 | 4 | 6 | enqueue 6 |
| 3 | 5 | none | leaf → **return 3** (6 is never visited) |

## Edge Case Check
- Empty tree → 0. ✅
- Single node → 1. ✅
- A chain (all right children) → n; the DFS version must not treat the missing left child as depth 0. ✅

## ⚠️ Pitfalls
- **`1 + min(minDepth(left), minDepth(right))`:** returns 1 for a root with one child.
- **Counting edges instead of nodes.**
- **Deep recursion:** a 10⁵-node chain can blow the stack in Python with plain recursion. BFS avoids it.

## 🎯 What the Interviewer Wants
- Spot the one-child trap that separates this from max depth.
- Choose BFS for the early exit.
- Explain why BFS finds the shallowest leaf first.

## Follow-ups
- **Max depth:** [LC 0104 Maximum Depth of Binary Tree](../01-0104-maximum-depth-of-binary-tree/)
- **Level-by-level BFS:** [LC 0102 Binary Tree Level Order Traversal](../18-0102-binary-tree-level-order-traversal/)
- **Compare subtree heights:** [LC 0110 Balanced Binary Tree](../11-0110-balanced-binary-tree/)
