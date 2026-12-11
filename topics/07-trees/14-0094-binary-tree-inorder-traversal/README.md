---
number: 94
title: Binary Tree Inorder Traversal
difficulty: Easy
topic: Trees
pattern: Inorder traversal: recursion, explicit stack, or Morris threading
link: https://leetcode.com/problems/binary-tree-inorder-traversal/
lists: [Interview Extras]
followup_of: []
related: ["0173 Binary Search Tree Iterator", "0230 Kth Smallest Element in a BST", "0098 Validate Binary Search Tree"]
---

# 0094. Binary Tree Inorder Traversal

## ⚡ 30-Second Summary
**Pattern:** Inorder traversal (left, node, right)
**Key insight:** The recursive version is three lines; interviewers ask for the **iterative** one. Push the whole left spine onto a stack, pop a node, visit it, then move to its right child and repeat. Morris traversal does it in O(1) extra space by temporarily threading each node's inorder predecessor back to it.
**Go-to:** Iterative stack, O(n) time, O(h) space

## Problem
Return the values of a binary tree in inorder (left subtree, node, right subtree). [LeetCode](https://leetcode.com/problems/binary-tree-inorder-traversal/)

**Examples:**
```
Input:  root = [1,null,2,3]
Output: [1,3,2]
Why:    1 has no left child, so it comes first; then 2's left child 3, then 2.

Input:  root = [1,2,3,4,5,null,8,null,null,6,7,9]
Output: [4,2,6,5,7,1,3,9,8]
Why:    The whole left subtree of 1 (4, 2, then 5's subtree 6 5 7) comes before 1, then the right side.

Input:  root = []
Output: []
Why:    Empty tree.

Input:  root = [1]
Output: [1]
Why:    A single node.
```

**Constraints:**
- 0 ≤ n ≤ 100; the follow-up asks for an iterative solution.

## Hints
<details><summary>Hint 1</summary>
Recursion is easy. What does the call stack hold at each moment, and can you hold the same thing yourself?
</details>
<details><summary>Hint 2</summary>
The call stack holds the ancestors whose left subtree you are still inside. Those are exactly the nodes you have walked left past.
</details>
<details><summary>Hint 3</summary>
cur = root. While cur or stack: push cur and go left until null; pop, record it, set cur = popped.right.
</details>

## Clarifying Questions
- Return a list of values? (Yes.)
- Is recursion allowed? (Usually asked to also do it iteratively.)
- Can the tree be empty? (Yes, return [].)

## Example Walkthrough
`[1,null,2,3]`: push 1, left is null → pop 1, record 1, go right to 2. Push 2, push its left 3, left null → pop 3, record. Pop 2, record. Result [1,3,2].

## Approaches

### 1. Recursive: O(n) time, O(h) space
`go(left); record(node); go(right)`.

### 2. Iterative Stack ⭐ Go-to: O(n) time, O(h) space
Walk the left spine pushing nodes; pop, record, then switch to the right child.
**Why it's the go-to:** it's the version interviewers ask for, and the same loop powers BST iterators (0173) and kth-smallest (0230).

### 3. Morris Traversal: O(n) time, O(1) space
For each node with a left child, find its inorder predecessor (rightmost node of the left subtree). If the predecessor's right pointer is null, point it at the current node and go left; if it already points here, undo the thread, record the node and go right.

## Dry Run (Approach 2)
`[1,2,3,4,5]`

| step | action | stack (bottom→top) | output |
|------|--------|--------------------|--------|
| 1 | push 1, 2, 4 (left spine) | 1 2 4 | |
| 2 | pop 4, record, go right (null) | 1 2 | 4 |
| 3 | pop 2, record, go right to 5; push 5 | 1 5 | 4 2 |
| 4 | pop 5, record, go right (null) | 1 | 4 2 5 |
| 5 | pop 1, record, go right to 3; push 3 | 3 | 4 2 5 1 |
| 6 | pop 3, record | – | **4 2 5 1 3** |

## Edge Case Check
- Empty tree → []. ✅
- Left-only chain → stack grows to n, output is reversed insertion order. ✅
- Right-only chain → stack never holds more than one node. ✅

## ⚠️ Pitfalls
- **Loop condition `while (!st.empty())` only:** you also need `|| cur`, or you stop before visiting right subtrees.
- **Morris without restoring threads** leaves the tree modified (and can loop forever).
- **Python recursion** is fine here (n ≤ 100), but deep skewed trees in other problems need the iterative form.

## 🎯 What the Interviewer Wants
- The iterative stack version, written cleanly.
- Knowing Morris exists for O(1) space, and that it temporarily mutates the tree.

## Follow-ups
- **Pause and resume the traversal:** [LC 0173 Binary Search Tree Iterator](../37-0173-binary-search-tree-iterator/)
- **Stop at the k-th node:** [LC 0230 Kth Smallest Element in a BST](../36-0230-kth-smallest-element-in-a-bst/)
- **Inorder must be increasing:** [LC 0098 Validate Binary Search Tree](../35-0098-validate-binary-search-tree/)
