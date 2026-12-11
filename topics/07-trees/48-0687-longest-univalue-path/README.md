---
number: 687
title: Longest Univalue Path
difficulty: Medium
topic: Trees
pattern: Postorder "arm length" + combine two arms at each node (diameter style)
link: https://leetcode.com/problems/longest-univalue-path/
lists: [Interview Extras]
followup_of: ["0543 Diameter of Binary Tree"]
related: ["0543 Diameter of Binary Tree", "0124 Binary Tree Maximum Path Sum", "0298 Binary Tree Longest Consecutive Sequence"]
---

# 0687. Longest Univalue Path

## ⚡ 30-Second Summary
**Pattern:** Diameter of a tree, but edges only count between equal values
**Key insight:** For each node, let `arm` = the longest downward chain of edges whose nodes all equal this node's value. A child extends the arm only if its value matches: `left = arm(child) + 1` if the values match, else 0. The best path *through* a node is `left + right`. Return `max(left, right)` to the parent, because a path can only bend once.
**Go-to:** Postorder arm lengths, O(n) time, O(h) space

## Problem
Return the number of edges in the longest path where every node has the same value. The path may or may not go through the root. [LeetCode](https://leetcode.com/problems/longest-univalue-path/)

**Examples:**
```
Input:  root = [5,4,5,1,1,null,5]
Output: 2
Why:    5 → 5 → 5 down the right side: two edges.

Input:  root = [1,4,5,4,4,null,5]
Output: 2
Why:    4 – 4 – 4 through the left 4: its two children are also 4.
```

**Constraints:**
- 0 ≤ n ≤ 10⁴; tree depth ≤ 1000.

## Hints
<details><summary>Hint 1</summary>
This looks like LC 543 (diameter). What changes when edges only count between equal values?
</details>
<details><summary>Hint 2</summary>
Each node needs the longest same-value chain going down from it. When does a child's chain extend the parent's, and when does it reset to 0?
</details>
<details><summary>Hint 3</summary>
Postorder: get the arms from both children; left = childArm + 1 if child.val == node.val else 0, same for right. Update best with left + right. Return max(left, right).
</details>

## Clarifying Questions
- Count edges, not nodes? (Edges: a single node gives 0.)
- Can the path bend at a node (go up then down)? (Yes, once.)
- Empty tree? (0.)

## Example Walkthrough
`[1,4,5,4,4,null,5]`: the leaf 4s return arm 0. Node 4 (left child of the root) has two matching children → left = 1, right = 1 → path through it = 2; it returns 1. Root 1 doesn't match 4 or 5 → both arms 0. The right 5 → 5 gives 1. Best = 2.

## Approaches

### 1. Recompute Arms at Every Node: O(n²) worst, O(h) space
For each node, call a separate `arm` recursion for both children and combine them. It repeats the same downward work from every ancestor.

### 2. Postorder Arm Lengths ⭐ Go-to: O(n) time, O(h) space
One postorder pass: each node computes its arms from its children's returned values and updates a global best.
**Why it's the go-to:** it's the diameter template; one pass, one global.

## Dry Run (Approach 2)
`[1,1,1,1,1]` (the root 1 has children A, B; A has children C, D).

| node | child arms (matching) | left, right | through = l + r | returns |
|------|-----------------------|-------------|-----------------|---------|
| C, D (leaves) | – | 0, 0 | 0 | 0 |
| A | C: 0, D: 0 | 1, 1 | 2 | 1 |
| B (leaf) | – | 0, 0 | 0 | 0 |
| root | A: 1, B: 0 | 2, 1 | **3** | 2 |

The best path is C – A – root – B: 3 edges.

## Edge Case Check
- Empty tree or single node → 0. ✅
- All values different → 0. ✅
- A matching child under a non-matching parent → the arm resets to 0 at that parent. ✅

## ⚠️ Pitfalls
- **Returning left + right to the parent:** a path can't fork, so return max(left, right).
- **Counting nodes instead of edges:** off by one.
- **Adding the child's arm when values differ:** reset to 0 instead.

## 🎯 What the Interviewer Wants
- Recognise the diameter pattern (return one arm, record two arms).
- The value-match condition placed correctly.
- O(n) with a global best.

## Follow-ups
- **No value condition:** [LC 0543 Diameter of Binary Tree](../12-0543-diameter-of-binary-tree/)
- **Sum of values instead of length:** [LC 0124 Binary Tree Maximum Path Sum](../59-0124-binary-tree-maximum-path-sum/)
- **Consecutive values, downward only:** [LC 0298 Binary Tree Longest Consecutive Sequence](../33-0298-binary-tree-longest-consecutive-sequence/)
