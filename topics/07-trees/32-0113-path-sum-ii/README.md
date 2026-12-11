---
number: 113
title: Path Sum II
difficulty: Medium
topic: Trees
pattern: Root-to-leaf DFS with a backtracking path
link: https://leetcode.com/problems/path-sum-ii/
lists: [Interview Extras]
followup_of: ["0112 Path Sum"]
related: ["0112 Path Sum", "0437 Path Sum III", "0257 Binary Tree Paths", "0129 Sum Root to Leaf Numbers"]
---

# 0113. Path Sum II

## ⚡ 30-Second Summary
**Pattern:** DFS that keeps one shared path: push on the way down, pop on the way back up
**Key insight:** LC 112 only asks whether a path exists. Here you must return every path, so carry the current path. Instead of copying it at every node, keep one list: append the node, recurse, pop. Copy it only when a leaf hits the target sum.
**Go-to:** Backtracking DFS, O(n · h) time (copying answers), O(h) extra space

## Problem
Return every root-to-leaf path whose node values add up to targetSum. Each path is a list of values from the root down to the leaf. [LeetCode](https://leetcode.com/problems/path-sum-ii/)

**Examples:**
```
Input:  root = [5,4,8,11,null,13,4,7,2,null,null,5,1], targetSum = 22
Output: [[5,4,11,2],[5,8,4,5]]
Why:    5+4+11+2 = 22 and 5+8+4+5 = 22; no other leaf path sums to 22.

Input:  root = [1,2,3], targetSum = 5
Output: []
Why:    The two paths sum to 3 and 4.

Input:  root = [1,2], targetSum = 0
Output: []
Why:    The only root-to-leaf path is 1 → 2 = 3. A path must end at a leaf.
```

**Constraints:**
- 0 ≤ n ≤ 5000; values in [−1000, 1000]; targetSum in [−1000, 1000].

## Hints
<details><summary>Hint 1</summary>
How did LC 112 check one path? What extra information do you need to report the path itself?
</details>
<details><summary>Hint 2</summary>
Carry the list of values from the root to the current node. Copying it at every step is wasteful. Can one list be shared by the whole search?
</details>
<details><summary>Hint 3</summary>
Append the node's value, subtract it from the remaining sum, record a copy at a leaf with remaining 0, recurse into both children, then pop the value before returning.
</details>

## Clarifying Questions
- Must paths end at a leaf? (Yes, root to leaf.)
- Can values be negative? (Yes, so you can't stop early when the sum passes the target.)
- Empty tree? (Return [].)

## Example Walkthrough
Going down 5 → 4 → 11, the remaining sum is 22 − 20 = 2. Leaf 7 leaves −5 (no). Leaf 2 leaves 0 → record [5,4,11,2]. Pop back up to 5 and go right: 8 → 4 → 5 leaves 0 → record [5,8,4,5]. Leaf 1 leaves −1.

## Approaches

### 1. Iterative DFS with Path Copies: O(n · h) time, O(n · h) space
A stack of (node, path, sum). Each push copies the parent's path plus the child. Simple, but every stack entry owns its own copy.

### 2. Backtracking DFS ⭐ Go-to: O(n · h) time, O(h) extra space
One shared path: push, recurse, pop. Copy only on a match.
**Why it's the go-to:** this is the standard backtracking template; extra memory is just the recursion depth and the path.

## Dry Run (Approach 2)
`[1,2,3,null,4]`, target 7 (tree: 1 → 2 → 4 on the left, 3 on the right).

| visit | path | remaining | leaf? | action |
|-------|------|-----------|-------|--------|
| 1 | [1] | 6 | no | go left |
| 2 | [1,2] | 4 | no | left is null; go right |
| 4 | [1,2,4] | 0 | yes | record **[1,2,4]**, pop |
| back at 2 | [1,2] | | | pop |
| 3 | [1,3] | 3 | yes | no match, pop |

## Edge Case Check
- Empty tree → []. ✅
- Single node equal to the target → [[val]]. ✅
- Negative values (`[-2,null,-3]`, target −5) → [[−2,−3]]; there's no early cutoff to break. ✅

## ⚠️ Pitfalls
- **Storing the shared path itself** (not a copy): later pops empty every stored answer.
- **Recording at null children** instead of at leaves: a node with one child would count its missing side as a "leaf".
- **Forgetting to pop** before returning: the path grows with nodes from other branches.
- **Pruning when the sum exceeds the target:** wrong with negative values.

## 🎯 What the Interviewer Wants
- Backtracking with push/pop and copy-on-record.
- A correct leaf check.
- Complexity: O(n · h) worst case to copy the answers.

## Follow-ups
- **Just yes/no:** [LC 0112 Path Sum](../08-0112-path-sum/)
- **Paths can start and end anywhere going down:** [LC 0437 Path Sum III](../34-0437-path-sum-iii/)
- **Print every root-to-leaf path:** [LC 0257 Binary Tree Paths](../10-0257-binary-tree-paths/)
- **Paths as numbers:** [LC 0129 Sum Root to Leaf Numbers](../31-0129-sum-root-to-leaf-numbers/)
