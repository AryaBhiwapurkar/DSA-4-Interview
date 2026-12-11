---
number: 1382
title: Balance a Binary Search Tree
difficulty: Medium
topic: Trees
pattern: Inorder to sorted list, then rebuild from the middle
link: https://leetcode.com/problems/balance-a-binary-search-tree/
lists: [Interview Extras]
followup_of: ["0108 Convert Sorted Array to Binary Search Tree"]
related: ["0108 Convert Sorted Array to Binary Search Tree", "0109 Convert Sorted List to Binary Search Tree", "0110 Balanced Binary Tree"]
---

# 1382. Balance a Binary Search Tree

## ⚡ 30-Second Summary
**Pattern:** Inorder (sorted) + LC 108 (build from the middle)
**Key insight:** An inorder traversal flattens the BST into sorted order. Picking the middle as the root and recursing on each half gives subtree sizes that differ by at most 1, so the result is height-balanced. You can reuse the original nodes by collecting pointers instead of values.
**Go-to:** Inorder nodes, then relink from the middle: O(n) time, O(n) space

## Problem
Given a BST, return a height-balanced BST with the same values (the depths of each node's two subtrees differ by at most 1). Any valid answer is accepted. [LeetCode](https://leetcode.com/problems/balance-a-binary-search-tree/)

**Examples:**
```
Input:  root = [1,null,2,null,3,null,4]
Output: [2,1,3,null,null,null,4]
Why:    Sorted 1,2,3,4; take a middle as the root and recurse on each side (other answers like [3,1,4,null,2] are also valid).

Input:  root = [2,1,3]
Output: [2,1,3]
Why:    Already balanced.
```

**Constraints:**
- 1 ≤ n ≤ 10⁴ (a chain this long makes recursion depth matter); values in [1, 10⁵].

## Hints
<details><summary>Hint 1</summary>
Which traversal turns a BST into a sorted sequence?
</details>
<details><summary>Hint 2</summary>
Given a sorted array, how do you build a balanced BST? (LC 108.)
</details>
<details><summary>Hint 3</summary>
Inorder into a list of nodes; build(l, r): mid = (l + r) / 2, node = list[mid], node.left = build(l, mid − 1), node.right = build(mid + 1, r).
</details>

## Clarifying Questions
- Reuse the nodes or allocate new ones? (Either; reusing is nicer.)
- Which middle on even sizes? (Either; LeetCode accepts any balanced BST.)
- Duplicates? (No.)

## Example Walkthrough
`[1,null,2,null,3,null,4]` → inorder [1,2,3,4]. mid = (0+3)/2 = 1 → root 2. Left [1] → 1. Right [3,4]: mid = (2+3)/2 = 2 → 3, with 4 as its right child.

## Approaches

### 1. Inorder Values + New Nodes: O(n) time, O(n) space
Collect values, build fresh nodes from the middle. Simple; allocates n new nodes.

### 2. Inorder Nodes + Relink ⭐ Go-to: O(n) time, O(n) space
Collect node pointers, then reassign `left`/`right` as you build from the middle.
**Why it's the go-to:** same code as LC 108 but reuses the nodes; easy to write.

(Interview bonus: the Day–Stout–Warren algorithm balances in O(1) extra space with rotations, by first making a "vine" and then compressing it. Mention it; rarely asked to code.)

## Dry Run (Approach 2)
nodes = [1,2,3,4]

| build(l, r) | mid | node | left | right |
|-------------|-----|------|------|-------|
| (0, 3) | 1 | 2 | build(0, 0) | build(2, 3) |
| (0, 0) | 0 | 1 | null | null |
| (2, 3) | 2 | 3 | null | build(3, 3) |
| (3, 3) | 3 | 4 | null | null |

Result **[2,1,3,null,null,null,4]**.

## Edge Case Check
- Single node → itself. ✅
- Already balanced → a balanced tree (maybe a different shape, still valid). ✅
- Long chain (10⁴) → the inorder recursion is 10⁴ deep; use an iterative inorder if the stack is a concern (Python's default limit is 1000). ✅

## ⚠️ Pitfalls
- **Forgetting to overwrite both children** when relinking: old pointers create cycles. Assign `left` and `right` every time, including null.
- **Recursive inorder on a 10⁴ chain in Python:** exceeds the default recursion limit. Use an iterative inorder.
- **Trying rotations (AVL) on the fly:** much harder; the rebuild is the expected answer.

## 🎯 What the Interviewer Wants
- Recognising "inorder + LC 108".
- Reusing nodes, and awareness of recursion depth.
- Bonus: DSW for O(1) extra space.

## Follow-ups
- **Build from a sorted array:** [LC 0108 Convert Sorted Array to Binary Search Tree](../13-0108-convert-sorted-array-to-binary-search-tree/)
- **Build from a sorted list:** [LC 0109 Convert Sorted List to Binary Search Tree](../55-0109-convert-sorted-list-to-binary-search-tree/)
- **Check balance:** [LC 0110 Balanced Binary Tree](../11-0110-balanced-binary-tree/)
