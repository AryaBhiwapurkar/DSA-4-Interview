---
number: 450
title: Delete Node in a BST
difficulty: Medium
topic: Trees
pattern: BST search + three deletion cases (leaf, one child, two children)
link: https://leetcode.com/problems/delete-node-in-a-bst/
lists: [Interview Extras]
followup_of: []
related: ["0701 Insert into a Binary Search Tree", "0098 Validate Binary Search Tree", "0230 Kth Smallest Element in a BST"]
---

# 0450. Delete Node in a BST

## ⚡ 30-Second Summary
**Pattern:** Recursive search that returns the new subtree root
**Key insight:** Find the node by BST ordering, then:
- **No left child:** return the right child.
- **No right child:** return the left child.
- **Two children:** copy in the value of the inorder successor (the leftmost node of the right subtree), then delete that successor from the right subtree. The successor has no left child, so that second deletion is an easy case.
Each call returns the subtree's new root, so the parent relinks itself.
**Go-to:** Recursive delete with successor replacement, O(h) time, O(h) space

## Problem
Given the root of a BST and a key, delete the node with that key (if it exists) and return the root of the still-valid BST. [LeetCode](https://leetcode.com/problems/delete-node-in-a-bst/)

**Examples:**
```
Input:  root = [5,3,6,2,4,null,7], key = 3
Output: [5,4,6,2,null,null,7]
Why:    3 has two children; its successor 4 takes its place. [5,2,6,null,4,null,7] is also accepted.

Input:  root = [5,3,6,2,4,null,7], key = 0
Output: [5,3,6,2,4,null,7]
Why:    0 isn't in the tree; nothing changes.

Input:  root = [], key = 0
Output: []
Why:    Empty tree.
```

**Constraints:**
- 0 ≤ n ≤ 10⁴; values unique; root is a valid BST.
- Follow-up: O(h) time.

## Hints
<details><summary>Hint 1</summary>
Finding the node is a normal BST search. Once found, which cases are easy to delete?
</details>
<details><summary>Hint 2</summary>
A node with at most one child can be replaced by that child. With two children, which value could take its place and keep the ordering?
</details>
<details><summary>Hint 3</summary>
The inorder successor: the smallest value in the right subtree. Copy it into the node, then recursively delete it from the right subtree. Return the (possibly new) subtree root from every call.
</details>

## Clarifying Questions
- Is the key guaranteed to exist? (No: return the tree unchanged if it doesn't.)
- Any valid result accepted, or a specific shape? (Any valid BST.)
- May I copy values between nodes, or must I move nodes? (Copying is accepted; moving nodes is a fine variant.)

## Example Walkthrough
Delete 3 from [5,3,6,2,4,null,7]: 3 < 5 → go left; found 3 with children 2 and 4. Successor = leftmost of the right subtree = 4. Write 4 into the node, then delete 4 from the right subtree (a leaf → null). Result: 5 with left 4 (left child 2), right 6 → 7.

## Approaches

### 1. Splice the Left Subtree under the Successor: O(h) time, O(h) space
For a two-child node, hang its left subtree as the left child of the leftmost node in its right subtree, and return the right subtree. No values are copied, but the tree can get taller each time.

### 2. Successor Replacement ⭐ Go-to: O(h) time, O(h) space
Copy the successor's value into the node, then delete the successor from the right subtree.
**Why it's the go-to:** the textbook deletion; it never increases the height, and the three cases are easy to state.

## Dry Run (Approach 2)
Delete 5 (the root) from [5,3,6,2,4,null,7].

| call | node | case | action |
|------|------|------|--------|
| delete(5, 5) | 5 | two children | successor = leftmost of right = 6; 5.val = 6 |
| delete(6, 6) | 6 | no left child | return its right child 7 |
| back at root | 6 | | root.right = 7 → **[6,3,7,2,4]** |

## Edge Case Check
- Key not present → the search hits null and returns it; nothing changes. ✅
- Deleting a leaf → its parent's link becomes null. ✅
- Deleting the root with one child → that child becomes the new root. ✅

## ⚠️ Pitfalls
- **Not reassigning the child link** (`root.left = delete(root.left, key)`): the removal never reaches the parent.
- **Using the predecessor/successor's value but deleting the wrong node:** delete by the copied value inside the right subtree only.
- **C++ memory:** the removed node leaks unless you `delete` it (fine to mention, rarely required).

## 🎯 What the Interviewer Wants
- All three cases, stated before coding.
- The "return the new subtree root" recursion style.
- O(h): log n if balanced, n if skewed.

## Follow-ups
- **The opposite operation:** [LC 0701 Insert into a Binary Search Tree](../39-0701-insert-into-a-binary-search-tree/)
- **Check the result is still a BST:** [LC 0098 Validate Binary Search Tree](../35-0098-validate-binary-search-tree/)
- **Inorder order in a BST:** [LC 0230 Kth Smallest Element in a BST](../36-0230-kth-smallest-element-in-a-bst/)
