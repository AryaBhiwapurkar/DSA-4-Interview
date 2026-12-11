---
number: 783
title: Minimum Distance Between BST Nodes
difficulty: Easy
topic: Trees
pattern: Inorder traversal of a BST = sorted order; compare neighbours
link: https://leetcode.com/problems/minimum-distance-between-bst-nodes/
lists: [Interview Extras]
followup_of: []
related: ["0530 Minimum Absolute Difference in BST", "0230 Kth Smallest Element in a BST", "0098 Validate Binary Search Tree"]
---

# 0783. Minimum Distance Between BST Nodes

## ⚡ 30-Second Summary
**Pattern:** Inorder + "previous value" pointer
**Key insight:** In a sorted list, the smallest gap is always between two neighbours. An inorder traversal of a BST produces the values in sorted order, so track the previously visited value and take the min of `cur − prev`. No array and no sort.
**Go-to:** Inorder with prev, O(n) time, O(h) space

## Problem
Given a BST, return the minimum difference between the values of any two different nodes. (Identical to LC 530.) [LeetCode](https://leetcode.com/problems/minimum-distance-between-bst-nodes/)

**Examples:**
```
Input:  root = [4,2,6,1,3]
Output: 1
Why:    Sorted values 1,2,3,4,6: neighbours 1-2, 2-3 and 3-4 all differ by 1.

Input:  root = [1,0,48,null,null,12,49]
Output: 1
Why:    48 and 49 differ by 1.
```

**Constraints:**
- 2 ≤ n ≤ 100; values in [0, 10⁵].

## Hints
<details><summary>Hint 1</summary>
If the values were in a sorted array, where would the minimum difference be?
</details>
<details><summary>Hint 2</summary>
Between neighbours. Which traversal of a BST gives the values in sorted order?
</details>
<details><summary>Hint 3</summary>
Inorder. Keep the previous value; at each node, update best with node.val − prev, then set prev = node.val.
</details>

## Clarifying Questions
- Is it a valid BST? (Yes; otherwise you'd need to sort.)
- At least two nodes? (Yes.)
- Values unique? (Yes in practice; with duplicates the answer would be 0, which the same code handles.)

## Example Walkthrough
Inorder of [4,2,6,1,3]: 1, 2, 3, 4, 6. Gaps are 1, 1, 1, 2 → the minimum is 1.

## Approaches

### 1. Collect, Sort, Compare Neighbours: O(n log n) time, O(n) space
Works for any binary tree; it ignores the BST property.

### 2. Inorder with Prev ⭐ Go-to: O(n) time, O(h) space
Sorted order for free; one pass, one variable.
**Why it's the go-to:** uses the BST property directly, and the code is tiny.

## Dry Run (Approach 2)
`[1,0,48,null,null,12,49]` → inorder 0, 1, 12, 48, 49.

| visit | prev | gap | best |
|-------|------|-----|------|
| 0 | – | – | ∞ |
| 1 | 0 | 1 | 1 |
| 12 | 1 | 11 | 1 |
| 48 | 12 | 36 | 1 |
| 49 | 48 | 1 | **1** |

## Edge Case Check
- Two nodes → their difference. ✅
- The closest pair is root and child (`[10,5,15]` → 5). ✅
- The closest pair is far apart in the tree but adjacent in sorted order (e.g. the root and the max of its left subtree) → inorder still makes them neighbours. ✅

## ⚠️ Pitfalls
- **Only comparing parent and child:** the closest values can be far apart in the tree (the root vs its predecessor deep in the left subtree).
- **Sentinel prev = 0** would create a fake gap; use "none yet" (−∞ or a flag).
- **Absolute value:** unnecessary in inorder (cur ≥ prev), harmless otherwise.

## 🎯 What the Interviewer Wants
- Inorder = sorted for BSTs.
- One-pass solution with O(h) space.

## Follow-ups
- **Same problem:** [LC 0530 Minimum Absolute Difference in BST](../15-0530-minimum-absolute-difference-in-bst/)
- **k-th value via inorder:** [LC 0230 Kth Smallest Element in a BST](../36-0230-kth-smallest-element-in-a-bst/)
- **Inorder must be strictly increasing:** [LC 0098 Validate Binary Search Tree](../35-0098-validate-binary-search-tree/)
