---
number: 1123
title: Lowest Common Ancestor of Deepest Leaves
difficulty: Medium
topic: Trees
pattern: Postorder returning (depth, answer) pairs
link: https://leetcode.com/problems/lowest-common-ancestor-of-deepest-leaves/
lists: [Interview Extras]
followup_of: ["0236 Lowest Common Ancestor of a Binary Tree"]
related: ["0236 Lowest Common Ancestor of a Binary Tree", "0104 Maximum Depth of Binary Tree", "0543 Diameter of Binary Tree"]
---

# 1123. Lowest Common Ancestor of Deepest Leaves

## ⚡ 30-Second Summary
**Pattern:** Postorder, where each call returns (height, LCA of the deepest leaves in this subtree)
**Key insight:** Compare the heights of the two subtrees. If one side is deeper, all the deepest leaves are there, so pass that side's answer up. If both sides are equally deep, deepest leaves exist on both sides, and this node is their LCA.
**Go-to:** Postorder pair, O(n) time, O(h) space

## Problem
Return the lowest common ancestor of all the deepest leaves of a binary tree. A single deepest leaf is its own LCA. (Same as LC 865.) [LeetCode](https://leetcode.com/problems/lowest-common-ancestor-of-deepest-leaves/)

**Examples:**
```
Input:  root = [3,5,1,6,2,0,8,null,null,7,4]
Output: [2,7,4]
Why:    The deepest leaves are 7 and 4; their lowest shared ancestor is 2.

Input:  root = [1]
Output: [1]
Why:    The root is the only, and therefore deepest, leaf.

Input:  root = [0,1,3,null,2]
Output: [2]
Why:    2 is the only deepest leaf, so it is its own LCA.
```

**Constraints:**
- 1 ≤ n ≤ 1000; values unique.

## Hints
<details><summary>Hint 1</summary>
At a node, how can you tell whether the deepest leaves are all on one side or split across both?
</details>
<details><summary>Hint 2</summary>
Compare the heights of the left and right subtrees. Equal heights mean the deepest leaves are on both sides.
</details>
<details><summary>Hint 3</summary>
Return (height, lca) from each call. Deeper side wins and its lca passes up with height + 1; on a tie, the current node becomes the lca.
</details>

## Clarifying Questions
- One deepest leaf? (Then it is the answer itself.)
- Return the node or its subtree? (The node; LeetCode prints its subtree.)
- Values unique? (Yes, but it doesn't matter here.)

## Example Walkthrough
In `[3,5,1,6,2,0,8,null,null,7,4]`, the left subtree of 3 has height 3 and the right has height 2, so go left. At 5: the left (6) has height 1 and the right (2) has height 2, so go right. At 2: both sides have height 1 → the answer is 2.

## Approaches

### 1. Walk Down, Recomputing Heights: O(n·h) time (O(n²) worst), O(h) space
At each node, compute both heights; if equal, return the node, otherwise step to the deeper child.

### 2. Postorder (height, lca) ⭐ Go-to: O(n) time, O(h) space
Each node is processed once and combines its children's pairs.
**Why it's the go-to:** linear, and the tie rule is a single comparison.

## Dry Run (Approach 2)
`[3,5,1,6,2,0,8,null,null,7,4]`

| node | left (h, lca) | right (h, lca) | returns |
|------|---------------|----------------|---------|
| 6 | (0, –) | (0, –) | (1, 6) |
| 7, 4 | (0, –) | (0, –) | (1, 7), (1, 4) |
| 2 | (1, 7) | (1, 4) | tie → (2, 2) |
| 5 | (1, 6) | (2, 2) | right deeper → (3, 2) |
| 0, 8 | – | – | (1, 0), (1, 8) |
| 1 | (1, 0) | (1, 8) | tie → (2, 1) |
| 3 | (3, 2) | (2, 1) | left deeper → (4, **2**) |

## Edge Case Check
- Single node → itself. ✅
- A unique deepest leaf → the leaf itself (`[0,1,3,null,2]` → 2). ✅
- A perfect tree → the root (heights always tie). ✅

## ⚠️ Pitfalls
- **Returning the LCA of all leaves** instead of only the deepest ones.
- **Recomputing heights** at every node turns it into O(n²) on a chain.
- **C++ structured bindings** on a pair returned by value are fine; don't bind references to a temporary returned by the recursion.

## 🎯 What the Interviewer Wants
- The tie rule (equal heights → this node).
- Returning two values from a postorder call instead of a second pass.

## Follow-ups
- **LCA of two given nodes:** [LC 0236 Lowest Common Ancestor of a Binary Tree](../44-0236-lowest-common-ancestor-of-a-binary-tree/)
- **Same problem, other name:** [LC 0865 Smallest Subtree with all the Deepest Nodes](../47-0865-smallest-subtree-with-all-the-deepest-nodes/)
- **Height recursion basics:** [LC 0104 Maximum Depth of Binary Tree](../01-0104-maximum-depth-of-binary-tree/)
