---
number: 889
title: Construct Binary Tree from Preorder and Postorder Traversal
difficulty: Medium
topic: Trees
pattern: Divide by the left child's position in postorder (index map)
link: https://leetcode.com/problems/construct-binary-tree-from-preorder-and-postorder-traversal/
lists: [Interview Extras]
followup_of: ["0105 Construct Binary Tree from Preorder and Inorder Traversal"]
related: ["0105 Construct Binary Tree from Preorder and Inorder Traversal", "0106 Construct Binary Tree from Inorder and Postorder Traversal", "0449 Serialize and Deserialize BST"]
---

# 0889. Construct Binary Tree from Preorder and Postorder Traversal

## ⚡ 30-Second Summary
**Pattern:** Like LC 105, but the left child splits the arrays instead of inorder
**Key insight:** `pre[0]` is the root, and `pre[1]` is the root of the left subtree. In postorder, a subtree's root comes **last** among its nodes. So the position of `pre[1]` in post tells you where the left subtree ends: its size is `idx − postStart + 1`. Recurse on both parts. A value → index map makes each lookup O(1).
**Go-to:** Recursion with a postorder index map, O(n) time, O(n) space

## Problem
Given the preorder and postorder traversals of a binary tree with distinct values, rebuild and return the tree. If several trees match, return any of them. [LeetCode](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-postorder-traversal/)

**Examples:**
```
Input:  preorder = [1,2,4,5,3,6,7], postorder = [4,5,2,6,7,3,1]
Output: [1,2,3,4,5,6,7]
Why:    1 is the root; 2 ends at position 2 in postorder, so the left subtree is {2,4,5} and the right is {3,6,7}.

Input:  preorder = [1], postorder = [1]
Output: [1]
Why:    A single node.
```

**Constraints:**
- 1 ≤ n ≤ 30; values distinct, in [1, n]; the input comes from a real tree.

## Hints
<details><summary>Hint 1</summary>
In LC 105, inorder told you where the left subtree ended. Here you have postorder instead. What do you know about pre[1]?
</details>
<details><summary>Hint 2</summary>
pre[1] is the left child's value (if there is a left subtree). Where does that child appear in postorder, relative to the rest of its subtree?
</details>
<details><summary>Hint 3</summary>
Last. If it sits at index idx in post, the left subtree has idx − postStart + 1 nodes. Recurse on those ranges; a value → index map gives idx in O(1).
</details>

## Clarifying Questions
- Values distinct? (Yes, so the index map works.)
- Is the answer unique? (No: a node with one child could have it on either side. Any valid tree is accepted.)
- Which side does this approach choose? (Always the left.)

## Example Walkthrough
pre = [1,2,4,5,3,6,7], post = [4,5,2,6,7,3,1]. Root 1; its left child is 2, at post index 2 → left size 3 (pre[1..3] = 2,4,5). The right subtree is pre[4..6] = 3,6,7. Recurse the same way: 2's left child is 4 (post index 0, size 1); then 5 is the right child.

## Approaches

### 1. Recursion with a Linear Search: O(n²) time, O(n) space
Same split, but find pre[1] in post by scanning. Fine for n ≤ 30.

### 2. Recursion with an Index Map ⭐ Go-to: O(n) time, O(n) space
Precompute value → postorder index; each node is created once.
**Why it's the go-to:** same structure as LC 105 / 106, so it's quick to reproduce; the map makes it linear.

## Dry Run (Approach 2)
pre = [1,2,3], post = [3,2,1] (ambiguous: 2 and 3 could be on either side).

| call (preL, preR, postL) | root | pre[preL+1] | post idx | left size | result |
|--------------------------|------|-------------|----------|-----------|--------|
| (0, 2, 0) | 1 | 2 | 1 | 2 | left = (1, 2, 0), right = empty |
| (1, 2, 0) | 2 | 3 | 0 | 1 | left = (2, 2, 0), right = empty |
| (2, 2, 0) | 3 | – | – | – | leaf |

Result **[1,2,null,3]**: every single child goes left.

## Edge Case Check
- Single node → preL == preR, return the leaf without looking at pre[preL + 1]. ✅
- Chain → each node's only child goes left (a valid answer). ✅
- Full tree → unique answer. ✅

## ⚠️ Pitfalls
- **Reading pre[preL + 1] when preL == preR:** out of range for a leaf; return early.
- **Off-by-one in the right range:** the right subtree's postorder starts at idx + 1.
- **Expecting a unique tree:** with one-child nodes, several answers are valid.

## 🎯 What the Interviewer Wants
- The left-child split idea and the size arithmetic.
- An explanation of why the answer isn't unique.
- An O(n) solution with an index map.

## Follow-ups
- **Preorder + inorder (unique):** [LC 0105 Construct Binary Tree from Preorder and Inorder Traversal](../43-0105-construct-binary-tree-from-preorder-and-inorder-traversal/)
- **Inorder + postorder:** [LC 0106 Construct Binary Tree from Inorder and Postorder Traversal](../44-0106-construct-binary-tree-from-inorder-and-postorder-traversal/)
- **Preorder alone suffices for a BST:** [LC 0449 Serialize and Deserialize BST](../37-0449-serialize-and-deserialize-bst/)
