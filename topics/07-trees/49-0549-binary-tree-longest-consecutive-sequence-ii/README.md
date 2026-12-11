---
number: 549
title: Binary Tree Longest Consecutive Sequence II
difficulty: Medium
topic: Trees
pattern: Postorder returning (inc, dec) run lengths; join through the node
link: https://leetcode.com/problems/binary-tree-longest-consecutive-sequence-ii/
lists: [Interview Extras]
followup_of: ["0298 Binary Tree Longest Consecutive Sequence"]
related: ["0298 Binary Tree Longest Consecutive Sequence", "0124 Binary Tree Maximum Path Sum", "0543 Diameter of Binary Tree"]
---

# 0549. Binary Tree Longest Consecutive Sequence II

## ⚡ 30-Second Summary
**Pattern:** "Diameter"-style postorder with two values per node
**Key insight:** A consecutive path bends at most once, at its top node. For each node, compute `inc` (longest downward run where values go +1 each step) and `dec` (−1 each step). A path through the node is a decreasing run on one side glued to an increasing run on the other: `inc + dec − 1`. One child can't feed both (it can't be both val+1 and val−1).
**Go-to:** Postorder returning (inc, dec), O(n) time, O(h) space

## Problem
(LeetCode Premium.) Find the longest path in a binary tree whose values are consecutive (differ by exactly 1 per step), either increasing or decreasing. The path may go child → parent → child. [LeetCode](https://leetcode.com/problems/binary-tree-longest-consecutive-sequence-ii/)

**Examples:**
```
Input:  root = [1,2,3]
Output: 2
Why:    2-1 is consecutive, but 3 can't join it (1 to 3 jumps by 2).

Input:  root = [2,1,3]
Output: 3
Why:    1 → 2 → 3 runs through the root, left child to right child.
```

**Constraints:**
- 1 ≤ n ≤ 3·10⁴; −3·10⁴ ≤ val ≤ 3·10⁴.

## Hints
<details><summary>Hint 1</summary>
Compare with 0298, where the path only goes downwards. What changes when it can bend at one node?
</details>
<details><summary>Hint 2</summary>
At the bend, one side goes down and decreases, the other goes down and increases. What should each recursive call return?
</details>
<details><summary>Hint 3</summary>
Return (inc, dec), both starting at 1. For a child with val+1, inc = max(inc, child.inc + 1); for val−1, dec = max(dec, child.dec + 1). Update the global best with inc + dec − 1.
</details>

## Clarifying Questions
- Does the path have to go downward? (No, it can pass through a parent once.)
- Does decreasing count? (Yes, both directions.)
- Must values differ by exactly 1? (Yes.)

## Example Walkthrough
Example 2: leaves 1 and 3 return (1, 1). At 2: right child 3 = 2 + 1 → inc = 2; left child 1 = 2 − 1 → dec = 2. Best = 2 + 2 − 1 = 3.

## Approaches

### 1. Recompute Runs per Node: O(n·h) time (O(n²) worst), O(h) space
For every node, run fresh DFS calls for its downward increasing and decreasing runs, then take inc + dec − 1.

### 2. Postorder Returning (Inc, Dec) ⭐ Go-to: O(n) time, O(h) space
Each node is processed once using its children's results.
**Why it's the go-to:** the same shape as diameter (0543) and max path sum (0124).

## Dry Run (Approach 2)
`[1,2,0,3]`: 1 has children 2 and 0; 2 has left child 3.

| node | children (val: inc, dec) | inc | dec | through = inc + dec − 1 |
|------|--------------------------|-----|-----|--------------------------|
| 3 | – | 1 | 1 | 1 |
| 2 | 3: (1, 1), 3 = 2 + 1 | 2 | 1 | 2 |
| 0 | – | 1 | 1 | 1 |
| 1 | 2: (2, 1) is +1; 0: (1, 1) is −1 | 3 | 2 | **4** (3-2-1-0) |

## Edge Case Check
- Single node → 1. ✅
- Equal parent/child values → neither run extends. ✅
- Long chain going down then up through the root → counted once at the root. ✅

## ⚠️ Pitfalls
- **Tracking only increasing runs:** a downward-decreasing side is half of every bent path.
- **inc + dec without −1:** the node is counted twice.
- **Comparing against the parent instead of the child:** runs are defined from the node downward.

## 🎯 What the Interviewer Wants
- Seeing the bend-at-one-node structure (like diameter).
- Returning two values instead of one and combining them at the node.

## Follow-ups
- **Downward-only version:** [LC 0298 Binary Tree Longest Consecutive Sequence](../33-0298-binary-tree-longest-consecutive-sequence/)
- **Same combine-at-node shape with sums:** [LC 0124 Binary Tree Maximum Path Sum](../59-0124-binary-tree-maximum-path-sum/)
- **Plain lengths:** [LC 0543 Diameter of Binary Tree](../12-0543-diameter-of-binary-tree/)
