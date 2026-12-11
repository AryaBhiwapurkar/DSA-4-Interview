---
number: 515
title: Find Largest Value in Each Tree Row
difficulty: Medium
topic: Trees
pattern: Level-order BFS with a per-level aggregate
link: https://leetcode.com/problems/find-largest-value-in-each-tree-row/
lists: [Interview Extras]
followup_of: ["0102 Binary Tree Level Order Traversal"]
related: ["0102 Binary Tree Level Order Traversal", "0637 Average of Levels in Binary Tree", "0199 Binary Tree Right Side View"]
---

# 0515. Find Largest Value in Each Tree Row

## ⚡ 30-Second Summary
**Pattern:** LC 102 skeleton; reduce each level to one number
**Key insight:** Same level-by-level BFS, but instead of storing the level, keep a running max. Start each level's max at its first node's value, not 0: values can be negative.
**Go-to:** BFS with a per-level max, O(n) time, O(w) space

## Problem
Return a list containing the largest value in each row (level) of the tree, top to bottom. [LeetCode](https://leetcode.com/problems/find-largest-value-in-each-tree-row/)

**Examples:**
```
Input:  root = [1,3,2,5,3,null,9]
Output: [1,3,9]
Why:    Row maxima: {1} → 1, {3,2} → 3, {5,3,9} → 9.

Input:  root = [1,2,3]
Output: [1,3]
Why:    {1} → 1, {2,3} → 3.
```

**Constraints:**
- 0 ≤ n ≤ 10⁴; values span the full 32-bit range (−2³¹ to 2³¹ − 1).

## Hints
<details><summary>Hint 1</summary>
Which traversal naturally groups nodes by row?
</details>
<details><summary>Hint 2</summary>
BFS, one level at a time. What do you keep per level instead of the whole list?
</details>
<details><summary>Hint 3</summary>
A running max initialised from the level's first node (or −∞). Append it after the level finishes.
</details>

## Clarifying Questions
- Empty tree → []? (Yes.)
- Can values be negative, even INT_MIN? (Yes: don't start the max at 0.)

## Example Walkthrough
`[1,3,2,5,3,null,9]`: level {1} → 1; level {3,2} → 3; level {5,3,9} → 9. Answer [1,3,9].

## Approaches

### 1. DFS with Depth: O(n) time, O(h) space
Preorder; at depth d, either append (first visit to d) or take max with `res[d]`.

### 2. BFS with a Per-level Max ⭐ Go-to: O(n) time, O(w) space
Fix the level size, take the max of those nodes, then append it.
**Why it's the go-to:** "per row" means level order; the BFS template makes the grouping explicit.

## Dry Run (Approach 2)
`[1,3,2,5,3,null,9]`

| level | nodes | max |
|-------|-------|-----|
| 0 | 1 | 1 |
| 1 | 3, 2 | 3 |
| 2 | 5, 3, 9 | 9 → **[1,3,9]** |

## Edge Case Check
- Empty tree → []. ✅
- All negative `[-1,-5,-3]` → [−1, −3]; a max starting at 0 would wrongly give [0, 0]. ✅
- INT_MIN values → start the max with the first node's value, or INT_MIN / −∞. ✅

## ⚠️ Pitfalls
- **Initialising the max to 0.**
- **Mixing levels** by not fixing the queue size before the inner loop.
- **DFS: `res[d] = max(...)` before the slot exists:** append on the first visit to a depth.

## 🎯 What the Interviewer Wants
- Recognise the per-level aggregate pattern.
- Correct initialisation for negative values.

## Follow-ups
- **Store every level:** [LC 0102 Binary Tree Level Order Traversal](../20-0102-binary-tree-level-order-traversal/)
- **Average instead of max:** [LC 0637 Average of Levels in Binary Tree](../07-0637-average-of-levels-in-binary-tree/)
- **Last node instead of max:** [LC 0199 Binary Tree Right Side View](../21-0199-binary-tree-right-side-view/)
