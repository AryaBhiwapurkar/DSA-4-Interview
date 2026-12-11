---
number: 109
title: Convert Sorted List to Binary Search Tree
difficulty: Medium
topic: Trees
pattern: Inorder simulation: build left subtree, consume the list node, build right
link: https://leetcode.com/problems/convert-sorted-list-to-binary-search-tree/
lists: [Interview Extras]
followup_of: ["0108 Convert Sorted Array to Binary Search Tree"]
related: ["0108 Convert Sorted Array to Binary Search Tree", "0876 Middle of the Linked List", "1382 Balance a Binary Search Tree"]
---

# 0109. Convert Sorted List to Binary Search Tree

## ⚡ 30-Second Summary
**Pattern:** Build the tree in inorder, which matches the list order
**Key insight:** An inorder walk of a BST visits values in sorted order, the same order as the list. So count the list's length n, then recursively build a range [l, r] like this: build the left half first; the list's current node becomes the root; advance the pointer; build the right half. Each list node is read once, with no array and no repeated middle-finding.
**Go-to:** Inorder simulation, O(n) time, O(log n) space

## Problem
Given a singly linked list sorted in ascending order, build a height-balanced BST from its values (the depths of the two subtrees of every node differ by at most 1). [LeetCode](https://leetcode.com/problems/convert-sorted-list-to-binary-search-tree/)

**Examples:**
```
Input:  head = [-10,-3,0,5,9]
Output: [0,-3,9,-10,null,5]
Why:    0 (the middle) is the root; each half is built the same way. Other balanced shapes are also accepted.

Input:  head = []
Output: []
Why:    Empty list, empty tree.
```

**Constraints:**
- 0 ≤ n ≤ 2 · 10⁴; values in [−10⁵, 10⁵], sorted.

## Hints
<details><summary>Hint 1</summary>
With an array (LC 108) you'd pick the middle as the root and recurse. What makes that expensive on a linked list?
</details>
<details><summary>Hint 2</summary>
Finding the middle costs O(length) every time, which adds up to O(n log n) overall. In what order would the tree's nodes be created if you followed the list from its head?
</details>
<details><summary>Hint 3</summary>
In inorder. Count n; build(l, r): mid = (l + r + 1) / 2; left = build(l, mid − 1); root = current list value; advance; root.right = build(mid + 1, r).
</details>

## Clarifying Questions
- Any height-balanced BST accepted? (Yes; this repo picks the upper middle to match LeetCode's sample.)
- Can I copy the list into an array? (Yes, but the follow-up is to avoid the O(n) array.)
- Are values unique? (Not guaranteed; the sorted order still works.)

## Example Walkthrough
n = 5, range [0, 4]: mid = 2. Building the left half [0, 1] (mid = 1) first consumes −10 as the left child of −3, then −3. The root takes 0. The right half [3, 4] (mid = 4) consumes 5 as the left child of 9, then 9. Result: [0,−3,9,−10,null,5].

## Approaches

### 1. Copy to an Array, then LC 108: O(n) time, O(n) space
Simplest: copy the values into an array and build from the middles. Uses O(n) extra memory.

### 2. Find the Middle with Fast/Slow Each Call: O(n log n) time, O(log n) space
Recurse on [head, tail): fast/slow finds the middle, which becomes the root. No array, but each level of recursion rescans the list.

### 3. Inorder Simulation ⭐ Go-to: O(n) time, O(log n) space
Build left, take the current node, build right: the list is consumed in order exactly once.
**Why it's the go-to:** optimal in both time and space. Inorder order = sorted order is the insight the interviewer is looking for.

## Dry Run (Approach 3)
`[-10,-3,0,5,9]`, n = 5; the pointer starts at −10.

| call build(l, r) | mid | takes | pointer after |
|------------------|-----|-------|---------------|
| (0, 4) | 2 | (after left) 0 | 5 |
| (0, 1) | 1 | (after left) −3 | 0 |
| (0, 0) | 0 | −10 | −3 |
| (3, 4) | 4 | (after left) 9 | end |
| (3, 3) | 3 | 5 | 9 |

## Edge Case Check
- Empty list → null. ✅
- One node → a single-node tree. ✅
- Two nodes [1,2] → upper middle 2 is the root, 1 is its left child. ✅

## ⚠️ Pitfalls
- **Lower vs upper middle:** both are balanced, but mixing them between approaches gives different (still valid) trees. Pick one.
- **Forgetting to advance the shared pointer** (or not sharing it across calls) in the inorder version.
- **Splitting the list by cutting `next` links:** works, but destroys the input.

## 🎯 What the Interviewer Wants
- Start from the LC 108 idea and see the cost of finding middles on a list.
- The inorder-simulation trick for O(n).
- Balance argument: the sizes of the two halves differ by at most 1.

## Follow-ups
- **Array input:** [LC 0108 Convert Sorted Array to Binary Search Tree](../13-0108-convert-sorted-array-to-binary-search-tree/)
- **Finding a list's middle:** [LC 0876 Middle of the Linked List](../../06-linked-list/05-0876-middle-of-the-linked-list/)
- **Rebalance an existing BST:** [LC 1382 Balance a Binary Search Tree](../54-1382-balance-a-binary-search-tree/)
