---
number: 865
title: Smallest Subtree with all the Deepest Nodes
difficulty: Medium
topic: Trees
pattern: Postorder returning (depth, answer); equal depths → this node
link: https://leetcode.com/problems/smallest-subtree-with-all-the-deepest-nodes/
lists: [Interview Extras]
followup_of: ["0236 Lowest Common Ancestor of a Binary Tree"]
related: ["1123 Lowest Common Ancestor of Deepest Leaves", "0236 Lowest Common Ancestor of a Binary Tree", "0104 Maximum Depth of Binary Tree"]
---

# 0865. Smallest Subtree with all the Deepest Nodes

## ⚡ 30-Second Summary
**Pattern:** One postorder that returns a pair
**Key insight:** The answer is the LCA of all deepest nodes. Each call returns `(height, candidate)`. If the left and right heights are equal, both sides contain deepest nodes, so the current node is the candidate; otherwise pass up the deeper side's candidate. This is exactly the same problem as 1123.
**Go-to:** Postorder returning (height, node), O(n) time, O(h) space

## Problem
Return the root of the smallest subtree that contains every node at the maximum depth of the tree. [LeetCode](https://leetcode.com/problems/smallest-subtree-with-all-the-deepest-nodes/)

**Examples:**
```
Input:  root = [3,5,1,6,2,0,8,null,null,7,4]
Output: [2,7,4]
Why:    The deepest nodes are 7 and 4; their lowest common ancestor is 2.

Input:  root = [1]
Output: [1]
Why:    The root is the only (and deepest) node.

Input:  root = [0,1,3,null,2]
Output: [2]
Why:    2 is the single deepest node, so it's its own smallest subtree.
```

**Constraints:**
- 1 ≤ n ≤ 500; values unique.

## Hints
<details><summary>Hint 1</summary>
Rephrase "smallest subtree containing all deepest nodes" in terms of ancestors.
</details>
<details><summary>Hint 2</summary>
It's the LCA of the deepest nodes. A subtree's height tells you whether it contains a deepest node. What should a recursive call return?
</details>
<details><summary>Hint 3</summary>
Return (height, candidate). Null → (0, null). If left height == right height → (h + 1, node); else (deeper height + 1, deeper candidate).
</details>

## Clarifying Questions
- Return the node or a copy? (The node; the subtree hangs off it.)
- Single deepest node? (Then it's the answer itself.)
- Same as LCA of deepest leaves (1123)? (Yes, identical.)

## Example Walkthrough
Example 1: at 2, children 7 and 4 both have height 1 → candidate 2, height 2. At 5: left 6 has height 1, right 2 has height 2 → pass 2 up. At 1: height 2 with candidate 1. At root 3: left height 3 > right 2 → answer 2.

## Approaches

### 1. Two Passes (Depth Map + LCA): O(n) time, O(n) space
First record every node's depth and the maximum depth. Then a recursive LCA: a node at max depth returns itself; if both sides return non-null, the current node is the answer; otherwise pass up the non-null side.

### 2. Postorder Returning (Height, Node) ⭐ Go-to: O(n) time, O(h) space
**Why it's the go-to:** one pass, no map, and the equal-heights rule is easy to explain.

## Dry Run (Approach 2)
`[0,1,3,null,2]`: 0 has children 1 (left) and 3 (right); 1 has right child 2.

| node | left (h, cand) | right (h, cand) | returns |
|------|----------------|-----------------|---------|
| 2 | (0, –) | (0, –) | (1, 2) |
| 1 | (0, –) | (1, 2) | (2, 2) |
| 3 | (0, –) | (0, –) | (1, 3) |
| 0 | (2, 2) | (1, 3) | (3, **2**) |

## Edge Case Check
- Single node → itself. ✅
- Perfect tree → root (all leaves deepest). ✅
- One deepest leaf → the leaf. ✅

## ⚠️ Pitfalls
- **Returning only the node:** without the height you can't tell which side is deeper.
- **Comparing depths from the root instead of subtree heights:** works but needs extra passes.
- **Recomputing height inside the recursion:** O(n²) on skewed trees.

## 🎯 What the Interviewer Wants
- Reducing to LCA of the deepest nodes.
- The single-pass pair return.

## Follow-ups
- **Identical problem:** [LC 1123 Lowest Common Ancestor of Deepest Leaves](../46-1123-lowest-common-ancestor-of-deepest-leaves/)
- **General LCA:** [LC 0236 Lowest Common Ancestor of a Binary Tree](../44-0236-lowest-common-ancestor-of-a-binary-tree/)
- **Height basics:** [LC 0104 Maximum Depth of Binary Tree](../01-0104-maximum-depth-of-binary-tree/)
