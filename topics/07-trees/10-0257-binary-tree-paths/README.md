---
number: 257
title: Binary Tree Paths
difficulty: Easy
topic: Trees
pattern: Root-to-leaf DFS with a backtracking path
link: https://leetcode.com/problems/binary-tree-paths/
lists: [Interview Extras]
followup_of: []
related: ["0113 Path Sum II", "0129 Sum Root to Leaf Numbers", "0112 Path Sum"]
---

# 0257. Binary Tree Paths

## ⚡ 30-Second Summary
**Pattern:** DFS that carries the current path and records it at leaves
**Key insight:** Same skeleton as Path Sum II without the sum: push the node's value, and if it's a leaf, join the path with "->" and record it; otherwise recurse; then pop. Joining only at leaves keeps string building out of the inner nodes.
**Go-to:** Backtracking DFS, O(n · h) time (building the strings), O(h) extra space

## Problem
Return every root-to-leaf path as a string of values joined by "->", in any order. [LeetCode](https://leetcode.com/problems/binary-tree-paths/)

**Examples:**
```
Input:  root = [1,2,3,null,5]
Output: ["1->2->5","1->3"]
Why:    The leaves are 5 (via 2) and 3.

Input:  root = [1]
Output: ["1"]
Why:    The root is the only leaf.
```

**Constraints:**
- 1 ≤ n ≤ 100; values in [−100, 100] (negative values print with a minus sign: "-1->-2").

## Hints
<details><summary>Hint 1</summary>
Which nodes end a path? What do you need to know when you reach one?
</details>
<details><summary>Hint 2</summary>
At a leaf you need every value from the root down. Carry them in a list as you go down.
</details>
<details><summary>Hint 3</summary>
Append the value; at a leaf, join the list with "->" and save it; otherwise recurse left and right; pop the value before returning.
</details>

## Clarifying Questions
- Any output order? (Yes.)
- Format is values joined by "->"? (Yes, no spaces.)
- Can the tree be empty? (No, n ≥ 1.)

## Example Walkthrough
Path [1] → [1,2] → 2 has only a right child → [1,2,5] is a leaf → "1->2->5". Pop back to [1], go right to [1,3], a leaf → "1->3".

## Approaches

### 1. Iterative DFS with Path Strings: O(n · h) time, O(n · h) space
A stack of (node, string so far); push children with `s + "->" + val`. Every stack entry holds its own string.

### 2. Backtracking DFS ⭐ Go-to: O(n · h) time, O(h) extra space
One shared list of values, joined only at leaves.
**Why it's the go-to:** the standard root-to-leaf template; the same code with a sum becomes LC 113.

## Dry Run (Approach 2)
`[1,2,3,null,5]`

| visit | path | leaf? | result |
|-------|------|-------|--------|
| 1 | [1] | no | |
| 2 | [1,2] | no (has 5) | |
| 5 | [1,2,5] | yes | ["1->2->5"] |
| 3 | [1,3] | yes | ["1->2->5", **"1->3"**] |

## Edge Case Check
- Single node → ["1"] (no arrow). ✅
- Negative values → "-1->-2"; the minus sign is just part of the number. ✅
- A chain → one path. ✅

## ⚠️ Pitfalls
- **Adding "->" after every value** and forgetting to trim the last one; joining at the leaf avoids it.
- **Treating a one-child node as a leaf:** check both children are null.
- **Python: appending the shared list** instead of a joined string (or copy).

## 🎯 What the Interviewer Wants
- A clean root-to-leaf DFS with correct leaf detection.
- Awareness that string copies make it O(n · h), not O(n).

## Follow-ups
- **Only paths with a given sum:** [LC 0113 Path Sum II](../29-0113-path-sum-ii/)
- **Paths read as numbers:** [LC 0129 Sum Root to Leaf Numbers](../28-0129-sum-root-to-leaf-numbers/)
- **Paths read as binary numbers:** [LC 1022 Sum of Root To Leaf Binary Numbers](../09-1022-sum-of-root-to-leaf-binary-numbers/)
