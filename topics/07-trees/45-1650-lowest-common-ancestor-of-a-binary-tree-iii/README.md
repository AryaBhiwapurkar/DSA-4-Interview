---
number: 1650
title: Lowest Common Ancestor of a Binary Tree III
difficulty: Medium
topic: Trees
pattern: Parent pointers make it a linked-list intersection (two-pointer switch)
link: https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree-iii/
lists: [Interview Extras]
followup_of: ["0236 Lowest Common Ancestor of a Binary Tree"]
related: ["0236 Lowest Common Ancestor of a Binary Tree", "0160 Intersection of Two Linked Lists", "0235 Lowest Common Ancestor of a Binary Search Tree"]
---

# 1650. Lowest Common Ancestor of a Binary Tree III

## ⚡ 30-Second Summary
**Pattern:** LC 160 in disguise
**Key insight:** Following `parent` pointers from p and from q gives two linked lists that merge at the LCA and share the path to the root from there. Walk two pointers; when one falls off the top (null), restart it at the **other** start node. Both then walk depth(p) + depth(q) + 2 steps and meet at the LCA.
**Go-to:** Two-pointer switch, O(h) time, O(1) space

## Problem
(LeetCode Premium.) Each node has `left`, `right` and `parent` pointers. You get only two nodes, p and q (no root). Return their lowest common ancestor. [LeetCode](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree-iii/)

**Examples:**
```
Input:  root = [3,5,1,6,2,0,8,null,null,7,4], p = 5, q = 1
Output: 3
Why:    5 and 1 are in different subtrees of 3.

Input:  root = [3,5,1,6,2,0,8,null,null,7,4], p = 5, q = 4
Output: 5
Why:    4 is below 5, so 5 is its own LCA with 4.

Input:  root = [1,2], p = 1, q = 2
Output: 1
Why:    The root is an ancestor of 2.
```

**Constraints:**
- 2 ≤ n ≤ 10⁵; values unique; p ≠ q, and both exist.

## Hints
<details><summary>Hint 1</summary>
With parent pointers, what does the path from p up to the root look like?
</details>
<details><summary>Hint 2</summary>
A linked list. The paths from p and q merge at some node and are shared from there up. Which classic problem is that?
</details>
<details><summary>Hint 3</summary>
LC 160: a = p, b = q; step each upward; when one becomes null, restart it at the other node. They meet at the LCA after at most depth(p) + depth(q) + 2 steps.
</details>

## Clarifying Questions
- Is the root given? (No, only p and q.)
- Can p be an ancestor of q? (Yes: then p is the answer.)
- Both guaranteed in the same tree? (Yes.)

## Example Walkthrough
p = 6, q = 4 in the big tree. a: 6 → 5 → 3 → null → 4 → 2 → **5**. b: 4 → 2 → 5 → 3 → null → 6 → **5**. Both reach 5 on the sixth step.

## Approaches

### 1. Ancestor Set: O(h) time, O(h) space
Put every ancestor of p (including p) into a set; walk up from q until you hit one.

### 2. Two-Pointer Switch ⭐ Go-to: O(h) time, O(1) space
Same as LC 160; equal total walk lengths force a meeting at the merge point.
**Why it's the go-to:** O(1) space and four lines; it shows you recognised the linked-list structure.

(Equivalent alternative: compute both depths, lift the deeper node by the difference, then step both together until they meet.)

## Dry Run (Approach 2)
p = 5, q = 1 (depths 1 and 1).

| step | a | b |
|------|---|---|
| 0 | 5 | 1 |
| 1 | 3 | 3 → equal, **3** |

## Edge Case Check
- p is an ancestor of q → they meet at p. ✅
- p and q are siblings → their parent. ✅
- One is the root → the root. ✅

## ⚠️ Pitfalls
- **Switching to your own start** instead of the other node: the lengths never equalise and the loop can spin forever.
- **Switching on `a.parent == null`** instead of `a == null`: skips the null step, which breaks the length balance when p or q is an ancestor of the other.
- **Comparing values instead of node identity:** fine here (unique values), but compare pointers by habit.

## 🎯 What the Interviewer Wants
- Spotting the linked-list intersection.
- An O(1)-space solution and an explanation of why the pointers meet.

## Follow-ups
- **No parent pointers, root given:** [LC 0236 Lowest Common Ancestor of a Binary Tree](../44-0236-lowest-common-ancestor-of-a-binary-tree/)
- **Same trick on lists:** [LC 0160 Intersection of Two Linked Lists](../../06-linked-list/07-0160-intersection-of-two-linked-lists/)
- **BST version:** [LC 0235 Lowest Common Ancestor of a Binary Search Tree](../41-0235-lowest-common-ancestor-of-a-binary-search-tree/)
