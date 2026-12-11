---
number: 897
title: Increasing Order Search Tree
difficulty: Easy
topic: Trees
pattern: Inorder traversal relinking nodes onto a tail pointer
link: https://leetcode.com/problems/increasing-order-search-tree/
lists: [Interview Extras]
followup_of: []
related: ["0114 Flatten Binary Tree to Linked List", "0094 Binary Tree Inorder Traversal", "0230 Kth Smallest Element in a BST"]
---

# 0897. Increasing Order Search Tree

## ⚡ 30-Second Summary
**Pattern:** Inorder + dummy + tail, like building a linked list
**Key insight:** Inorder visits a BST's nodes in increasing order. Keep a `tail` (starting at a dummy). When visiting a node: clear its left pointer, attach it as `tail.right`, and make it the new tail. The node's right subtree is still recursed afterwards, so nothing is lost.
**Go-to:** Inorder relinking, O(n) time, O(h) space

## Problem
Rearrange a BST so that the smallest node becomes the root and every node has no left child and only one right child: a right-leaning chain in increasing order. [LeetCode](https://leetcode.com/problems/increasing-order-search-tree/)

**Examples:**
```
Input:  root = [5,3,6,2,4,null,8,1,null,null,null,7,9]
Output: [1,null,2,null,3,null,4,null,5,null,6,null,7,null,8,null,9]
Why:    Inorder order 1..9 turned into a right-only chain.

Input:  root = [5,1,7]
Output: [1,null,5,null,7]
Why:    Inorder 1, 5, 7.
```

**Constraints:**
- 1 ≤ n ≤ 100; values in [0, 1000].

## Hints
<details><summary>Hint 1</summary>
In what order should the nodes appear in the result, and which traversal gives that order?
</details>
<details><summary>Hint 2</summary>
Inorder. Building a chain is like appending to a linked list. What pointer would you keep?
</details>
<details><summary>Hint 3</summary>
A tail starting at a dummy node. On each inorder visit: node.left = null; tail.right = node; tail = node. Return dummy.right.
</details>

## Clarifying Questions
- Reuse the existing nodes or create new ones? (Either is accepted; relinking is the nicer answer.)
- Must every left pointer be null? (Yes.)
- Is the input a valid BST? (Yes.)

## Example Walkthrough
`[5,1,7]`: visit 1 → dummy.right = 1, tail = 1. Visit 5 → 5.left = null, 1.right = 5, tail = 5. Visit 7 → 5.right = 7 (it already was), tail = 7. Result 1 → 5 → 7.

## Approaches

### 1. Collect Values, Build a New Chain: O(n) time, O(n) space
Inorder into a list, then create fresh nodes in a right chain. Simple, but it allocates new nodes.

### 2. Inorder Relinking ⭐ Go-to: O(n) time, O(h) space
Splice each visited node onto the tail.
**Why it's the go-to:** no extra nodes or arrays; the dummy-and-tail idiom carries over from linked lists.

## Dry Run (Approach 2)
`[2,1,3]`

| visit | left cleared | tail.right = node | tail |
|-------|--------------|-------------------|------|
| 1 | yes | dummy.right = 1 | 1 |
| 2 | yes (was 1) | 1.right = 2 | 2 |
| 3 | yes | 2.right = 3 | 3 → **[1,null,2,null,3]** |

## Edge Case Check
- Single node → itself. ✅
- Already a right chain → unchanged. ✅
- Left chain → fully reversed into a right chain. ✅

## ⚠️ Pitfalls
- **Not clearing `node.left`:** creates cycles (a node still points to its old left child, now earlier in the chain).
- **Clearing left before recursing left:** you lose the left subtree. Clear it after the left recursion returns.
- **Returning the old root** instead of `dummy.right`.

## 🎯 What the Interviewer Wants
- Inorder = sorted for BSTs.
- In-place relinking with a dummy and a tail.
- Correct order of operations (recurse left, then relink).

## Follow-ups
- **Flatten in preorder instead:** [LC 0114 Flatten Binary Tree to Linked List](../56-0114-flatten-binary-tree-to-linked-list/)
- **Plain inorder traversal:** [LC 0094 Binary Tree Inorder Traversal](../14-0094-binary-tree-inorder-traversal/)
- **Stop the inorder early at k:** [LC 0230 Kth Smallest Element in a BST](../36-0230-kth-smallest-element-in-a-bst/)
