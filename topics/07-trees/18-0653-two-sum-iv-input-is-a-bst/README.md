---
number: 653
title: Two Sum IV - Input is a BST
difficulty: Easy
topic: Trees
pattern: Traverse once with a hash set of seen values (or inorder + two pointers)
link: https://leetcode.com/problems/two-sum-iv-input-is-a-bst/
lists: [Interview Extras]
followup_of: ["0001 Two Sum"]
related: ["0001 Two Sum", "0167 Two Sum II - Input Array Is Sorted", "0173 Binary Search Tree Iterator"]
---

# 0653. Two Sum IV - Input is a BST

## ⚡ 30-Second Summary
**Pattern:** Two Sum on a tree
**Key insight:** It's Two Sum: walk every node and check whether `k − val` was already seen. The BST property is optional. Inorder gives a sorted list, so the two-pointer version of 0167 also works, and two BST iterators (forward and backward) make that O(h) space.
**Go-to:** DFS + hash set, O(n) time, O(n) space

## Problem
Return true if two different nodes of the BST have values summing to `k`. [LeetCode](https://leetcode.com/problems/two-sum-iv-input-is-a-bst/)

**Examples:**
```
Input:  root = [5,3,6,2,4,null,7], k = 9
Output: true
Why:    3 + 6 = 9 (also 2 + 7, 4 + 5).

Input:  root = [5,3,6,2,4,null,7], k = 28
Output: false
Why:    The two largest values only reach 6 + 7 = 13.
```

**Constraints:**
- 1 ≤ n ≤ 10⁴; values unique; −10⁴ ≤ val ≤ 10⁴; −10⁵ ≤ k ≤ 10⁵.

## Hints
<details><summary>Hint 1</summary>
Forget the tree for a second: how do you solve Two Sum on a plain list?
</details>
<details><summary>Hint 2</summary>
Any traversal visits every value once. What do you store as you go?
</details>
<details><summary>Hint 3</summary>
DFS; at each node, if k − val is in the set return true, else add val. Alternatively inorder → sorted array → two pointers from both ends.
</details>

## Clarifying Questions
- Must the two nodes be different? (Yes; one node can't pair with itself.)
- Values unique? (Yes.)
- Is O(h) space wanted? (Follow-up: two iterators.)

## Example Walkthrough
Example 1, preorder 5, 3, 2, 4, 6: seen {5}, {5,3}, {5,3,2}, {5,3,2,4} (9−4 = 5 is seen → true).

## Approaches

### 1. Search the BST for the Complement: O(n·h) time, O(h) space
For each node, binary-search the tree for `k − val`, making sure the hit is a different node.

### 2. Inorder + Two Pointers: O(n) time, O(n) space
Inorder gives sorted values; move `lo`/`hi` inwards like 0167.

### 3. DFS + Hash Set ⭐ Go-to: O(n) time, O(n) space
**Why it's the go-to:** two lines on top of any traversal, and it works for any binary tree.

## Dry Run (Approach 3)
`[5,3,6,2,4,null,7]`, k = 9, preorder.

| node | need k − val | in set? | set after |
|------|--------------|---------|-----------|
| 5 | 4 | no | {5} |
| 3 | 6 | no | {5,3} |
| 2 | 7 | no | {5,3,2} |
| 4 | 5 | **yes** | → true |

## Edge Case Check
- Single node → false (no pair). ✅
- k = 2·val for some val → the set check happens before inserting, so no self-pair. ✅
- Negative values → plain arithmetic, fine. ✅

## ⚠️ Pitfalls
- **Self-pairing:** insert after checking, and in approach 1 compare node identity, not just value.
- **Two pointers with `lo <= hi`:** must be `lo < hi`.
- **Ignoring the follow-up:** mention BST iterators (0173) for O(h) space.

## 🎯 What the Interviewer Wants
- Recognising Two Sum and choosing a traversal.
- Using the BST order for the two-pointer / iterator variant.

## Follow-ups
- **Original:** [LC 0001 Two Sum](../../01-arrays-hashing/04-0001-two-sum/)
- **Sorted array, two pointers:** [LC 0167 Two Sum II - Input Array Is Sorted](../../02-two-pointers/09-0167-two-sum-ii-input-array-is-sorted/)
- **Iterators for O(h) space:** [LC 0173 Binary Search Tree Iterator](../37-0173-binary-search-tree-iterator/)
