---
number: 1022
title: Sum of Root To Leaf Binary Numbers
difficulty: Easy
topic: Trees
pattern: Root-to-leaf DFS carrying a running number (shift and add)
link: https://leetcode.com/problems/sum-of-root-to-leaf-binary-numbers/
lists: [Interview Extras]
followup_of: []
related: ["0129 Sum Root to Leaf Numbers", "0257 Binary Tree Paths", "0112 Path Sum"]
---

# 1022. Sum of Root To Leaf Binary Numbers

## ⚡ 30-Second Summary
**Pattern:** LC 129 in base 2
**Key insight:** Reading one more digit moves the existing ones up a place: `cur = cur * 2 + bit` (or `cur << 1 | bit`). Pass `cur` down the DFS; at a leaf, add it to the total. Leaves contribute; inner nodes only pass the value on.
**Go-to:** DFS with a running value, O(n) time, O(h) space

## Problem
Each node holds 0 or 1. Every root-to-leaf path spells a binary number, most significant bit at the root. Return the sum of these numbers. [LeetCode](https://leetcode.com/problems/sum-of-root-to-leaf-binary-numbers/)

**Examples:**
```
Input:  root = [1,0,1,0,1,0,1]
Output: 22
Why:    Paths 100, 101, 110, 111 = 4 + 5 + 6 + 7.

Input:  root = [0]
Output: 0
Why:    A single path "0".
```

**Constraints:**
- 1 ≤ n ≤ 1000; values are 0 or 1; the answer fits in a 32-bit int.

## Hints
<details><summary>Hint 1</summary>
You read "1", then "0". How does the value change when a digit is appended on the right?
</details>
<details><summary>Hint 2</summary>
It doubles, then adds the new bit. So each node can compute its prefix value from its parent's.
</details>
<details><summary>Hint 3</summary>
dfs(node, cur): cur = cur * 2 + node.val; at a leaf return cur; otherwise return dfs(left, cur) + dfs(right, cur).
</details>

## Clarifying Questions
- Most significant bit at the root? (Yes.)
- Only root-to-leaf paths count? (Yes.)
- Fits in an int? (Yes, guaranteed.)

## Example Walkthrough
`[1,0,1,0,1,0,1]`: root cur = 1. Left 0 → 2; its leaves 0 → 4, 1 → 5. Right 1 → 3; its leaves 0 → 6, 1 → 7. Sum 22.

## Approaches

### 1. Iterative DFS with (node, value) Pairs: O(n) time, O(h) space
Stack of pairs; push children with `value * 2 + child.val`; add at leaves.

### 2. Recursive DFS ⭐ Go-to: O(n) time, O(h) space
Pass the running value down and return the sum of the leaves below.
**Why it's the go-to:** about four lines, and identical to LC 129 with base 2.

## Dry Run (Approach 2)
`[1,0,null,1]` (path 1 → 0 → 1).

| node | cur = cur·2 + bit | leaf? | contributes |
|------|-------------------|-------|-------------|
| 1 | 1 | no | |
| 0 | 2 | no | |
| 1 | 5 | yes | **5** |

## Edge Case Check
- Single node 0 → 0; single node 1 → 1. ✅
- A node with one child is not a leaf → the missing side contributes 0. ✅

## ⚠️ Pitfalls
- **Adding at null children:** a one-child node would count its path twice (or a partial path).
- **Building strings and parsing:** works but is slower; shift-and-add is cleaner.
- **Using `cur << 1 + bit`:** `+` binds tighter than `<<` in C-like languages; write `(cur << 1) | bit`.

## 🎯 What the Interviewer Wants
- Top-down state passing in a DFS.
- The doubling recurrence for building a number digit by digit.

## Follow-ups
- **Decimal digits:** [LC 0129 Sum Root to Leaf Numbers](../28-0129-sum-root-to-leaf-numbers/)
- **Collect the paths themselves:** [LC 0257 Binary Tree Paths](../10-0257-binary-tree-paths/)
- **Path sum yes/no:** [LC 0112 Path Sum](../08-0112-path-sum/)
