---
number: 116
title: Populating Next Right Pointers in Each Node
difficulty: Medium
topic: Trees
pattern: Use the level above's next pointers to wire the level below
link: https://leetcode.com/problems/populating-next-right-pointers-in-each-node/
lists: [Interview Extras]
followup_of: []
related: ["0117 Populating Next Right Pointers in Each Node II", "0102 Binary Tree Level Order Traversal", "0199 Binary Tree Right Side View"]
---

# 0116. Populating Next Right Pointers in Each Node

## ⚡ 30-Second Summary
**Pattern:** Walk a finished level as a linked list and link the level below
**Key insight:** In a perfect tree every node has two children or none. Once level L is linked by `next`, walk it from its leftmost node. For each node p: `p.left.next = p.right`, and if p has a next, `p.right.next = p.next.left`. Then drop to the leftmost node of the next level. No queue needed.
**Go-to:** Level walk with next pointers, O(n) time, O(1) space

## Problem
In a perfect binary tree (all leaves on the same level, every parent has two children), set each node's `next` pointer to the node on its right in the same level, or null for the last node of a level. [LeetCode](https://leetcode.com/problems/populating-next-right-pointers-in-each-node/)

**Examples:**
```
Input:  root = [1,2,3,4,5,6,7]
Output: [1,#,2,3,#,4,5,6,7,#]
Why:    Read along the next pointers level by level; # marks the end of each level.

Input:  root = []
Output: []
Why:    Empty tree.
```

**Constraints:**
- 0 ≤ n ≤ 2¹² − 1; the tree is perfect.
- Follow-up: constant extra space (recursion stack doesn't count).

## Hints
<details><summary>Hint 1</summary>
BFS with a queue links each level easily. What does that cost in space, and what does the follow-up ask for?
</details>
<details><summary>Hint 2</summary>
After a level is linked, you can walk it left to right with next, like a linked list. Which links in the level below can each node set?
</details>
<details><summary>Hint 3</summary>
For p on the current level: p.left.next = p.right; p.right.next = p.next ? p.next.left : null. Start each level at leftmost and go down via leftmost.left.
</details>

## Clarifying Questions
- Is the tree guaranteed perfect? (Yes; LC 117 drops that.)
- Do I return the root? (Yes, same root, modified in place.)
- Does recursion count as extra space? (Not for this follow-up, but the iterative version needs none.)

## Example Walkthrough
Level 1 = [1]: 2.next = 3. Level 2 = 2 → 3: 4.next = 5, 5.next = 2.next.left = 6, 6.next = 7, 7.next = null. Level 3 has no children → done.

## Approaches

### 1. BFS Level by Level: O(n) time, O(n) space
Queue each level; link each node to the next one popped in the same level. Works for any tree (LC 117).

### 2. Level Walk with Next Pointers ⭐ Go-to: O(n) time, O(1) space
Use the linked level above as a list to link the level below.
**Why it's the go-to:** it meets the follow-up, and the code is two nested loops with two assignments.

## Dry Run (Approach 2)
`[1,2,3,4,5,6,7]`

| leftmost | p | sets |
|----------|---|------|
| 1 | 1 | 2→3 (3 → null, no 1.next) |
| 2 | 2 | 4→5, 5→6 (via 2.next = 3) |
| 2 | 3 | 6→7, 7 → null |
| 4 | – | 4 has no left child: stop |

## Edge Case Check
- Empty tree → return null. ✅
- Single node → its next stays null. ✅
- The last node of each level → p.next is null, so its right child's next stays null. ✅

## ⚠️ Pitfalls
- **Forgetting the cross-parent link** `p.right.next = p.next.left`: you'd only link siblings.
- **Using this on a non-perfect tree:** `p.left` may be null. That's LC 117, which needs a dummy-node variant.
- **Loop condition:** move down while `leftmost.left` exists, not just while leftmost exists.

## 🎯 What the Interviewer Wants
- BFS first, then the O(1)-space idea of reusing next pointers.
- Both link types (sibling and cross-parent).
- Know how it changes for the non-perfect LC 117.

## Follow-ups
- **Any binary tree:** [LC 0117 Populating Next Right Pointers in Each Node II](../24-0117-populating-next-right-pointers-in-each-node-ii/)
- **Plain level order:** [LC 0102 Binary Tree Level Order Traversal](../18-0102-binary-tree-level-order-traversal/)
- **Last node of each level:** [LC 0199 Binary Tree Right Side View](../19-0199-binary-tree-right-side-view/)
