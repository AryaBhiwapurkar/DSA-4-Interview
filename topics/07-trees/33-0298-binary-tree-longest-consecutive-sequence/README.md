---
number: 298
title: Binary Tree Longest Consecutive Sequence
difficulty: Medium
topic: Trees
pattern: Top-down DFS carrying the current run length
link: https://leetcode.com/problems/binary-tree-longest-consecutive-sequence/
lists: [Interview Extras]
followup_of: []
related: ["0128 Longest Consecutive Sequence", "0687 Longest Univalue Path", "1022 Sum of Root To Leaf Binary Numbers"]
---

# 0298. Binary Tree Longest Consecutive Sequence

## ⚡ 30-Second Summary
**Pattern:** DFS that passes the run length down
**Key insight:** A run continues only if `child.val == parent.val + 1`; otherwise it restarts at 1. Pass `(parentVal, runLength)` down and track a global max. Paths go downward only, so there is no combining of two sides.
**Go-to:** Top-down DFS, O(n) time, O(h) space

## Problem
(LeetCode Premium.) Return the length (in nodes) of the longest downward path, parent to child, whose values increase by exactly 1 at each step. The path can start at any node. [LeetCode](https://leetcode.com/problems/binary-tree-longest-consecutive-sequence/)

**Examples:**
```
Input:  root = [1,null,3,2,4,null,null,null,5]
Output: 3
Why:    3 → 4 → 5 is the longest +1 chain going downward.

Input:  root = [2,null,3,2,null,1]
Output: 2
Why:    2 → 3 works; 3 → 2 → 1 decreases, so it doesn't count.
```

**Constraints:**
- 1 ≤ n ≤ 3·10⁴; values in [−3·10⁴, 3·10⁴].

## Hints
<details><summary>Hint 1</summary>
When you step from a parent to a child, what decides whether the current run continues?
</details>
<details><summary>Hint 2</summary>
child.val == parent.val + 1. Otherwise the run restarts at length 1 at the child.
</details>
<details><summary>Hint 3</summary>
dfs(node, expected, len): len = (node.val == expected) ? len + 1 : 1; update the best; recurse on both children with expected = node.val + 1.
</details>

## Clarifying Questions
- Downward only? (Yes, parent to child; no going up.)
- Increasing only? (Yes, by exactly +1. LC 549 allows both directions and turning paths.)
- Count nodes or edges? (Nodes; a single node is length 1.)

## Example Walkthrough
`[1,null,3,2,4,null,null,null,5]`: 1 → run 1. 3 ≠ 2 → restart, run 1. 2 ≠ 4 → run 1. 4 = 3 + 1 → run 2. 5 = 4 + 1 → run 3. Best 3.

## Approaches

### 1. Top-down DFS ⭐ Go-to: O(n) time, O(h) space
Pass the run length to the children; update a global max.
**Why it's the go-to:** the state is just one number, and runs only extend downward.

### 2. Bottom-up DFS: O(n) time, O(h) space
Return the longest run **starting** at each node: `1 + child's run` if the child is val + 1, else 1; take the max over both children. Same complexity; this form generalises to LC 549.

## Dry Run (Approach 1)
`[2,null,3,2,null,1]`

| node | parent val | continues? | run | best |
|------|-----------|------------|-----|------|
| 2 (root) | – | – | 1 | 1 |
| 3 | 2 | yes | 2 | 2 |
| 2 | 3 | no | 1 | 2 |
| 1 | 2 | no (decrease) | 1 | **2** |

## Edge Case Check
- Single node → 1. ✅
- Values decrease along a path → never extend. ✅
- Negative values (−1 → 0 → 1) → still +1 steps. ✅

## ⚠️ Pitfalls
- **Treating the root's parent as value 0:** a root of 1 would wrongly extend a run. Start with "no parent" (run restarts).
- **Allowing decreases** (|diff| = 1): that's LC 549, not this problem.
- **Returning the max run at the root** instead of the global max: the best run can start deep in the tree.

## 🎯 What the Interviewer Wants
- Top-down state passing, and knowing when to restart it.
- Clear separation from the both-directions follow-up.

## Follow-ups
- **Increasing or decreasing, path can turn:** [LC 0549 Binary Tree Longest Consecutive Sequence II](../49-0549-binary-tree-longest-consecutive-sequence-ii/)
- **Consecutive values in an array:** [LC 0128 Longest Consecutive Sequence](../../01-arrays-hashing/25-0128-longest-consecutive-sequence/)
- **Turning paths with equal values:** [LC 0687 Longest Univalue Path](../48-0687-longest-univalue-path/)
