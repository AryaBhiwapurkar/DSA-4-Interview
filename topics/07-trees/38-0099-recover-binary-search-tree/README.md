---
number: 99
title: Recover Binary Search Tree
difficulty: Medium
topic: Trees
pattern: Inorder walk with a prev pointer, find the two out-of-order nodes
link: https://leetcode.com/problems/recover-binary-search-tree/
lists: [Interview Extras]
followup_of: ["0098 Validate Binary Search Tree"]
related: ["0098 Validate Binary Search Tree", "0094 Binary Tree Inorder Traversal", "0530 Minimum Absolute Difference in BST"]
---

# 0099. Recover Binary Search Tree

## ⚡ 30-Second Summary
**Pattern:** Inorder traversal comparing each node with the previous one
**Key insight:** A BST's inorder is sorted. Swapping two values creates either **one** descent (the two are neighbours in inorder) or **two** descents. The first wrong node is the `prev` of the first descent; the second wrong node is the current node of the **last** descent. Swap their values back.
**Go-to:** Inorder with prev, O(n) time, O(h) space

## Problem
Exactly two nodes of a BST had their values swapped by mistake. Fix the tree in place without changing its structure. [LeetCode](https://leetcode.com/problems/recover-binary-search-tree/)

**Examples:**
```
Input:  root = [1,3,null,null,2]
Output: [3,1,null,null,2]
Why:    Inorder reads 3,2,1; swapping 1 and 3 makes it 1,2,3.

Input:  root = [3,1,4,null,null,2]
Output: [2,1,4,null,null,3]
Why:    Inorder reads 1,3,2,4; the only descent is 3 > 2, so those two swap back.
```

**Constraints:**
- 2 ≤ n ≤ 1000; exactly two values are swapped; values are distinct. Follow-up: O(1) extra space.

## Hints
<details><summary>Hint 1</summary>
What does the inorder sequence of a valid BST look like, and what does one swap do to it?
</details>
<details><summary>Hint 2</summary>
In a sorted list with two values swapped, look at the places where a value is smaller than the one before it. How many can there be?
</details>
<details><summary>Hint 3</summary>
Walk inorder with prev. On a descent (prev.val > cur.val): if first is unset, first = prev; always set second = cur. At the end swap first.val and second.val.
</details>

## Clarifying Questions
- Swap values or relink nodes? (Swapping values is allowed and simplest.)
- Always exactly two nodes? (Yes.)
- Is O(1) space required? (It's the follow-up: Morris traversal.)

## Example Walkthrough
Example 2: inorder 1, 3, 2, 4. Descent at (3, 2): first = 3, second = 2. No other descent. Swap → 1, 2, 3, 4.

## Approaches

### 1. Inorder to Array, Sort, Write Back: O(n log n) time, O(n) space
Collect nodes and values in inorder, sort the values, and assign them back to the nodes in order.

### 2. Inorder with Prev ⭐ Go-to: O(n) time, O(h) space
Track `prev`, `first` and `second` during one inorder walk; swap at the end.
**Why it's the go-to:** linear, no extra arrays, and the descent reasoning is easy to explain.

(Follow-up: the same logic inside Morris traversal gives O(1) space.)

## Dry Run (Approach 2)
`[1,3,null,null,2]`, inorder 3, 2, 1.

| visit | prev | descent? | first | second |
|-------|------|----------|-------|--------|
| 3 | – | – | – | – |
| 2 | 3 | yes | 3 | 2 |
| 1 | 2 | yes | 3 | **1** |

Swap 3 and 1 → inorder 1, 2, 3.

## Edge Case Check
- Swapped nodes adjacent in inorder → one descent; second = its current node. ✅
- Root is one of the swapped nodes → works, values are swapped not nodes. ✅
- Two-node tree → one descent. ✅

## ⚠️ Pitfalls
- **Setting first on every descent:** first must be the prev of the **first** descent only.
- **Setting second only once:** it must be updated on the **last** descent (or the adjacent case breaks).
- **Swapping node pointers** instead of values: unnecessary and error-prone.

## 🎯 What the Interviewer Wants
- The sorted-inorder argument and the one-vs-two-descent cases.
- O(h) solution, with Morris mentioned for O(1) space.

## Follow-ups
- **Just detect whether it's valid:** [LC 0098 Validate Binary Search Tree](../35-0098-validate-binary-search-tree/)
- **Iterative / Morris inorder:** [LC 0094 Binary Tree Inorder Traversal](../14-0094-binary-tree-inorder-traversal/)
- **Compare neighbours in inorder:** [LC 0530 Minimum Absolute Difference in BST](../15-0530-minimum-absolute-difference-in-bst/)
