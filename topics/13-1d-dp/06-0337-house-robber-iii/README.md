---
number: 337
title: House Robber III
difficulty: Medium
topic: 1-D DP
pattern: Tree DP: each node returns (rob it, skip it)
link: https://leetcode.com/problems/house-robber-iii/
lists: [Interview Extras]
followup_of: ["0198 House Robber", "0213 House Robber II"]
related: ["0198 House Robber", "0213 House Robber II", "0124 Binary Tree Maximum Path Sum"]
---

# 0337. House Robber III

## ⚡ 30-Second Summary
**Pattern:** DP on a tree, post-order
**Key insight:** Houses form a binary tree and you can't rob a parent and child together. Let every node return a pair: `rob` = best if this node is robbed (`val + skip(left) + skip(right)`), and `skip` = best if not (`max(left pair) + max(right pair)`). One post-order pass, answer = `max(root pair)`.
**Go-to:** Post-order returning (rob, skip), O(n) time, O(h) space

## Problem
Houses are the nodes of a binary tree, each holding some money. Robbing two directly linked houses (parent and child) triggers the alarm. Return the most money you can take. [LeetCode](https://leetcode.com/problems/house-robber-iii/)

**Examples:**
```
Input:  root = [3,2,3,null,3,null,1]
Output: 7
Why:    Rob the root (3) and the two grandchildren (3 + 1).

Input:  root = [3,4,5,1,3,null,1]
Output: 9
Why:    Rob both children 4 + 5; the root and grandchildren are worth less.
```

**Constraints:**
- 1 ≤ nodes ≤ 10⁴; 0 ≤ val ≤ 10⁴.

## Hints
<details><summary>Hint 1</summary>
For a node, the choice is "rob it" or "don't". What does each choice allow for its children?
</details>
<details><summary>Hint 2</summary>
Robbing it forces both children to be skipped. Skipping it lets each child choose freely. Recomputing that naively repeats work; what can a node return to avoid it?
</details>
<details><summary>Hint 3</summary>
Return two numbers per node: best with the node robbed, best with it skipped. rob = val + left.skip + right.skip; skip = max(left) + max(right).
</details>

## Clarifying Questions
- Values non-negative? (Yes.)
- Only parent–child links matter, not siblings? (Yes, siblings can both be robbed.)
- Empty tree? (Not per constraints; would be 0.)

## Example Walkthrough
Example 2: leaves 1, 3, 1 return (1,0), (3,0), (1,0). Node 4: rob = 4 + 0 + 0 = 4, skip = 1 + 3 = 4 → (4,4). Node 5: rob = 5, skip = 1 → (5,1). Root: rob = 3 + 4 + 1 = 8, skip = 4 + 5 = 9 → 9.

## Approaches

### 1. Memoised Recursion over Nodes: O(n) time, O(n) space
`best(node) = max(val + best(grandchildren), best(left) + best(right))`, with a node → value memo. Without the memo it's exponential.

### 2. Post-order Returning (rob, skip) ⭐ Go-to: O(n) time, O(h) space
**Why it's the go-to:** no hash map, each node visited once, and the pair makes the parent/child rule explicit.

## Dry Run (Approach 2)
Example 1: [3,2,3,null,3,null,1].

| node | left pair | right pair | rob | skip |
|------|-----------|------------|-----|------|
| 3 (leaf under 2) | (0,0) | (0,0) | 3 | 0 |
| 2 | (0,0) | (3,0) | 2 + 0 + 0 = 2 | 0 + 3 = 3 |
| 1 (leaf) | (0,0) | (0,0) | 1 | 0 |
| 3 (right child) | (0,0) | (1,0) | 3 | 1 |
| root 3 | (2,3) | (3,1) | 3 + 3 + 1 = 7 | 3 + 3 = 6 |

max(7, 6) = **7**.

## Edge Case Check
- Single node → its value. ✅
- A path-shaped tree → same as House Robber on a line. ✅
- All zeros → 0. ✅

## ⚠️ Pitfalls
- **Greedy by levels** (sum alternate levels): fails when the best picks mix levels in different subtrees.
- **Plain recursion without memo:** grandchildren get recomputed, exponential time.
- **Python memo keyed by node:** works (nodes hash by identity), but the pair-return version avoids it entirely.
- **Deep skewed trees in Python:** 10⁴ depth needs `sys.setrecursionlimit`.

## 🎯 What the Interviewer Wants
- Lifting the line DP (rob/skip) onto a tree.
- Returning multiple values from a DFS instead of global state or memo tables.

## Follow-ups
- **Line version:** [LC 0198 House Robber](../03-0198-house-robber/)
- **Circle version:** [LC 0213 House Robber II](../04-0213-house-robber-ii/)
- **Another "return per-node info up the tree" DP:** [LC 0124 Binary Tree Maximum Path Sum](../../07-trees/59-0124-binary-tree-maximum-path-sum/)
