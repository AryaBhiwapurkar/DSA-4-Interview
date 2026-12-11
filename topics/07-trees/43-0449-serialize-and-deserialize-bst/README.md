---
number: 449
title: Serialize and Deserialize BST
difficulty: Medium
topic: Trees
pattern: Preorder without null markers + rebuild with value bounds
link: https://leetcode.com/problems/serialize-and-deserialize-bst/
lists: [Interview Extras]
followup_of: ["0297 Serialize and Deserialize Binary Tree"]
related: ["0297 Serialize and Deserialize Binary Tree", "1008 Construct Binary Search Tree from Preorder Traversal", "0098 Validate Binary Search Tree"]
---

# 0449. Serialize and Deserialize BST

## ⚡ 30-Second Summary
**Pattern:** A BST is fully determined by its preorder sequence
**Key insight:** A general tree needs null markers to record its shape (LC 297). A BST doesn't: in preorder, the first value is the root, and the BST ordering decides which of the following values belong to the left subtree (< root) and the right (> root). Rebuild with `build(lo, hi)`: take the next value if it lies in (lo, hi), otherwise return null. That makes the encoding as compact as possible.
**Go-to:** Preorder values only + bounded rebuild, O(n) both ways, O(n) space

## Problem
Design `serialize` (BST → string) and `deserialize` (string → BST) so that a round trip gives back the same tree. Make the string as compact as possible. [LeetCode](https://leetcode.com/problems/serialize-and-deserialize-bst/)

**Examples:**
```
Input:  root = [2,1,3]
Output: [2,1,3]
Why:    The round trip gives back the same tree; the encoding can be just "2,1,3".

Input:  root = []
Output: []
Why:    An empty tree encodes as an empty string.
```

**Constraints:**
- 0 ≤ n ≤ 10⁴; values in [0, 10⁴], unique; the input is a valid BST.

## Hints
<details><summary>Hint 1</summary>
LC 297's encoding works here too. What does the BST property let you drop from it?
</details>
<details><summary>Hint 2</summary>
In preorder, the root comes first, then all left-subtree values (smaller), then all right-subtree values (larger). Do you still need null markers?
</details>
<details><summary>Hint 3</summary>
Encode preorder values only. Decode with a pointer i and build(lo, hi): if i is past the end or vals[i] isn't in (lo, hi), return null; otherwise make the node, advance i, and build its left with (lo, val) and its right with (val, hi).
</details>

## Clarifying Questions
- Is the input always a valid BST with unique values? (Yes.)
- Any string format allowed? (Yes; compactness is the goal.)
- Must it be stateless (no globals between calls)? (Yes.)

## Example Walkthrough
`[5,3,6,2,4,null,7]` → preorder "5,3,2,4,6,7". Decode: 5 is the root. 3 fits (−∞, 5) → left; 2 fits (−∞, 3) → left of 3; 4 doesn't fit (−∞, 2), so 2 has no left child; 4 doesn't fit (2, 3) either, so 2 has no right child either. 4 fits (3, 5) → right of 3; 6 fits (5, ∞) → right of 5; 7 → right of 6.

## Approaches

### 1. Preorder with Null Markers (generic, LC 297): O(n) time, O(n) space
Write "#" for every null. Works for any binary tree, but uses about n + 1 extra tokens.

### 2. Preorder Values + Bounded Rebuild ⭐ Go-to: O(n) time, O(n) space
No markers: the (lo, hi) bounds rebuild the shape.
**Why it's the go-to:** the most compact encoding, a linear decode, and it shows you understand what the BST property gives you.

## Dry Run (Approach 2, decode)
"2,1,3", i = 0.

| call build(lo, hi) | vals[i] | in range? | result |
|--------------------|---------|-----------|--------|
| (−∞, ∞) | 2 | yes | node 2, i = 1 |
| (−∞, 2) | 1 | yes | node 1, i = 2 |
| (−∞, 1) | 3 | no | null |
| (1, 2) | 3 | no | null |
| (2, ∞) | 3 | yes | node 3, i = 3 |
| (2, 3), (3, ∞) | end | – | null, null → **[2,1,3]** |

## Edge Case Check
- Empty tree → "" → null. ✅
- A chain (`1 → 2 → 3`) → "1,2,3"; each value only fits as a right child. ✅
- Single node → "v". ✅

## ⚠️ Pitfalls
- **Re-sorting values to rebuild:** inorder alone can't recover the shape; preorder + bounds can.
- **O(n²) decoding** by scanning for the split point each time; the bounds version is linear.
- **Inclusive bounds** would matter with duplicates; values are unique here, so strict (lo, hi) is right.

## 🎯 What the Interviewer Wants
- Explain why a BST needs no null markers.
- A linear-time decode with bounds and a shared index.
- Compare with the generic LC 297 encoding.

## Follow-ups
- **Any binary tree:** [LC 0297 Serialize and Deserialize Binary Tree](../60-0297-serialize-and-deserialize-binary-tree/)
- **Just the decode step:** [LC 1008 Construct Binary Search Tree from Preorder Traversal](../40-1008-construct-binary-search-tree-from-preorder-traversal/)
- **The same (lo, hi) bounds idea:** [LC 0098 Validate Binary Search Tree](../35-0098-validate-binary-search-tree/)
