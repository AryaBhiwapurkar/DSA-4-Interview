---
number: 1008
title: Construct Binary Search Tree from Preorder Traversal
difficulty: Medium
topic: Trees
pattern: Preorder recursion with an upper bound; one shared index
link: https://leetcode.com/problems/construct-binary-search-tree-from-preorder-traversal/
lists: [Interview Extras]
followup_of: ["0105 Construct Binary Tree from Preorder and Inorder Traversal"]
related: ["0105 Construct Binary Tree from Preorder and Inorder Traversal", "0449 Serialize and Deserialize BST", "0701 Insert into a Binary Search Tree"]
---

# 1008. Construct Binary Search Tree from Preorder Traversal

## ⚡ 30-Second Summary
**Pattern:** Build in preorder, consuming values while they fit a bound
**Key insight:** In a BST's preorder, the next value belongs to the current subtree only if it's below the subtree's upper bound. Recurse `build(bound)`: if the next value is above the bound, return null; otherwise make a node, build its left with bound `val`, its right with the parent's bound. One pass, each value consumed once.
**Go-to:** Upper-bound recursion, O(n) time, O(h) space

## Problem
Given the preorder traversal of a BST with distinct values, rebuild the tree and return its root. [LeetCode](https://leetcode.com/problems/construct-binary-search-tree-from-preorder-traversal/)

**Examples:**
```
Input:  preorder = [8,5,1,7,10,12]
Output: [8,5,10,1,7,null,12]
Why:    8 is the root; 5,1,7 are smaller (left subtree), 10,12 larger (right).

Input:  preorder = [1,3]
Output: [1,null,3]
Why:    3 > 1, so it's the right child.
```

**Constraints:**
- 1 ≤ n ≤ 100; values distinct; a valid BST preorder is guaranteed.

## Hints
<details><summary>Hint 1</summary>
The first value is the root. Which of the following values form its left subtree?
</details>
<details><summary>Hint 2</summary>
The run of values smaller than the root. Can you avoid searching for where that run ends?
</details>
<details><summary>Hint 3</summary>
Keep a global index. build(bound): if index is at the end or preorder[index] > bound, return null. Otherwise take the value, left = build(val), right = build(bound). Start with bound = +∞.
</details>

## Clarifying Questions
- Values distinct? (Yes.)
- Always a valid preorder? (Yes.)
- Any valid tree, or the unique one? (A BST preorder determines the tree uniquely.)

## Example Walkthrough
Example 1: build(∞) takes 8 → left = build(8) takes 5 → left = build(5) takes 1 (its left sees 7 > 1, its right sees 7 > 5 → both null) → 5's right = build(8) takes 7 → next 10 > 8 → back up; 8's right = build(∞) takes 10 → 12 → right of 10.

## Approaches

### 1. Insert One by One: O(n·h) time (O(n²) worst), O(h) space
Insert each value into a growing BST exactly as in 0701.

### 2. Upper-Bound Recursion ⭐ Go-to: O(n) time, O(h) space
Shared index plus the bound check above.
**Why it's the go-to:** linear and short; it's the standard answer.

(Alternative: sorting gives the inorder, then run 0105 in O(n log n).)

## Dry Run (Approach 2)
`[8,5,1,7,10,12]`, i = index of the next value.

| call (bound) | next value | action |
|--------------|-----------|--------|
| build(∞) | 8 | node 8 |
| build(8) | 5 | node 5 (left of 8) |
| build(5) | 1 | node 1 (left of 5); children: 7 > 1 and 7 > 5 → null |
| build(8) | 7 | node 7 (right of 5); children: 10 > 7 and 10 > 8 → null |
| build(∞) | 10 | node 10 (right of 8); left sees 12 > 10 → null |
| build(∞) | 12 | node 12 (right of 10) |

## Edge Case Check
- Single value → one node. ✅
- Strictly increasing preorder → right-skewed chain. ✅
- Strictly decreasing → left-skewed chain. ✅

## ⚠️ Pitfalls
- **Passing the index by value:** every call must advance the same index (C++ reference, Python nonlocal).
- **Wrong bound for the right child:** it inherits the parent's bound, not +∞.
- **Recursion depth on skewed input:** fine at n ≤ 100, mention an explicit stack for large n.

## 🎯 What the Interviewer Wants
- The O(n) bound trick rather than repeated insertion.
- Explaining why the BST property makes inorder unnecessary.

## Follow-ups
- **General tree needs two traversals:** [LC 0105 Construct Binary Tree from Preorder and Inorder Traversal](../51-0105-construct-binary-tree-from-preorder-and-inorder-traversal/)
- **Serialize a BST compactly with preorder:** [LC 0449 Serialize and Deserialize BST](../43-0449-serialize-and-deserialize-bst/)
- **Single insertion:** [LC 0701 Insert into a Binary Search Tree](../39-0701-insert-into-a-binary-search-tree/)
