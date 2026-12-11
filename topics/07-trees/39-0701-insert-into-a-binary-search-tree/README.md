---
number: 701
title: Insert into a Binary Search Tree
difficulty: Medium
topic: Trees
pattern: Walk down the BST by comparison, attach at the first empty child
link: https://leetcode.com/problems/insert-into-a-binary-search-tree/
lists: [Interview Extras]
followup_of: []
related: ["0450 Delete Node in a BST", "0098 Validate Binary Search Tree", "1008 Construct Binary Search Tree from Preorder Traversal"]
---

# 0701. Insert into a Binary Search Tree

## ⚡ 30-Second Summary
**Pattern:** BST descent
**Key insight:** You never need to restructure: walk left if `val < node.val`, else right, and hang the new node on the first null child you reach. It's always a valid answer (one of several valid trees).
**Go-to:** Iterative descent, O(h) time, O(1) space

## Problem
Insert a value that isn't already in the BST and return the root. Any valid BST is accepted. [LeetCode](https://leetcode.com/problems/insert-into-a-binary-search-tree/)

**Examples:**
```
Input:  root = [4,2,7,1,3], val = 5
Output: [4,2,7,1,3,5]
Why:    5 > 4 goes right to 7, 5 < 7 goes left: empty, attach there.

Input:  root = [40,20,60,10,30,50,70], val = 25
Output: [40,20,60,10,30,50,70,null,null,25]
Why:    25 goes left of 40, right of 20, left of 30.

Input:  root = [4,2,7,1,3,null,null,null,null,null,null], val = 5
Output: [4,2,7,1,3,5]
Why:    Same tree as example 1 written with explicit nulls.
```

**Constraints:**
- 0 ≤ n ≤ 10⁴; values unique; val is not in the tree.

## Hints
<details><summary>Hint 1</summary>
Where would a search for val end if it isn't in the tree?
</details>
<details><summary>Hint 2</summary>
At a null child. Is putting the new node there always valid?
</details>
<details><summary>Hint 3</summary>
Yes. Loop: go left or right by comparison until the chosen child is null, then attach. Empty tree → the new node is the root.
</details>

## Clarifying Questions
- Can the tree be empty? (Yes, return the new node.)
- Must the result be balanced? (No, any valid BST.)
- Duplicates? (Guaranteed not to exist.)

## Example Walkthrough
Example 2: 25 < 40 → left (20); 25 > 20 → right (30); 25 < 30 → left is null → attach.

## Approaches

### 1. Recursive: O(h) time, O(h) space
`insert(node)`: null → new node; otherwise recurse into the correct side and reassign that child.

### 2. Iterative Descent ⭐ Go-to: O(h) time, O(1) space
Walk with a pointer until the chosen child is null, then attach.
**Why it's the go-to:** no recursion stack, and it is just as short.

## Dry Run (Approach 2)
`[4,2,7,1,3]`, val = 5.

| cur | compare | chosen child | action |
|-----|---------|--------------|--------|
| 4 | 5 > 4 | right = 7 | move |
| 7 | 5 < 7 | left = null | **attach 5** |

## Edge Case Check
- Empty tree → returns the new node. ✅
- val smaller than everything → becomes the leftmost leaf. ✅
- Skewed tree → O(n) walk, still correct. ✅

## ⚠️ Pitfalls
- **Forgetting the empty-tree case:** the loop dereferences null.
- **Recursive version not reassigning the child:** `insert(node.left)` alone drops the new node.
- **Trying to rebalance:** not asked; it only adds bugs.

## 🎯 What the Interviewer Wants
- The BST search path reasoning and O(h) cost.
- Iterative O(1)-space version, and awareness of skewed-tree worst case.

## Follow-ups
- **The harder sibling, deletion:** [LC 0450 Delete Node in a BST](../42-0450-delete-node-in-a-bst/)
- **Check the property afterwards:** [LC 0098 Validate Binary Search Tree](../35-0098-validate-binary-search-tree/)
- **Build a whole BST from preorder:** [LC 1008 Construct Binary Search Tree from Preorder Traversal](../40-1008-construct-binary-search-tree-from-preorder-traversal/)
