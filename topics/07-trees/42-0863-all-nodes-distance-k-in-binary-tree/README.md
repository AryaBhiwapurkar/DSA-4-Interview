---
number: 863
title: All Nodes Distance K in Binary Tree
difficulty: Medium
topic: Trees
pattern: Treat the tree as a graph (parent pointers) + BFS from the target
link: https://leetcode.com/problems/all-nodes-distance-k-in-binary-tree/
lists: [Interview Extras]
followup_of: []
related: ["0236 Lowest Common Ancestor of a Binary Tree", "0102 Binary Tree Level Order Traversal", "1650 Lowest Common Ancestor of a Binary Tree III"]
---

# 0863. All Nodes Distance K in Binary Tree

## ⚡ 30-Second Summary
**Pattern:** Turn the tree into an undirected graph, then BFS
**Key insight:** Distance k can go up through ancestors, not just down. Record each node's parent in one traversal. Then every node has up to three neighbours (left, right, parent), and a BFS from the target with a visited set stops after k levels. The nodes in that last level are the answer.
**Go-to:** Parent map + BFS, O(n) time, O(n) space

## Problem
Given a binary tree, a target node in it, and an integer k, return the values of all nodes exactly k edges away from the target, in any order. [LeetCode](https://leetcode.com/problems/all-nodes-distance-k-in-binary-tree/)

**Examples:**
```
Input:  root = [3,5,1,6,2,0,8,null,null,7,4], target = 5, k = 2
Output: [7,4,1]
Why:    7 and 4 are two steps down from 5; 1 is up to 3, then down to 1.

Input:  root = [1], target = 1, k = 3
Output: []
Why:    The tree has no node three steps away.
```

**Constraints:**
- 1 ≤ n ≤ 500; values are unique; 0 ≤ k ≤ 1000; target is in the tree.

## Hints
<details><summary>Hint 1</summary>
Going down from the target is easy. What stops you from going up?
</details>
<details><summary>Hint 2</summary>
Nodes don't know their parent. If they did, the tree would just be an undirected graph. How do you find "everything at distance k" in a graph?
</details>
<details><summary>Hint 3</summary>
One DFS fills a parent map. Then BFS from the target over left, right and parent, with a visited set, for exactly k levels. Return the values in the final level.
</details>

## Clarifying Questions
- Are values unique? (Yes, but compare nodes anyway.)
- Is the target given as a node? (Yes, a node in the tree.)
- k = 0? (Return just the target's value.)

## Example Walkthrough
Target 5, k = 2. Level 0: {5}. Level 1: its children 6, 2 and its parent 3. Level 2: 6 adds nothing new; 2 adds 7, 4; 3 adds 1 (5 is already visited). Answer {7, 4, 1}.

## Approaches

### 1. Parent Map + BFS ⭐ Go-to: O(n) time, O(n) space
Map every node to its parent, then BFS k levels from the target, never revisiting a node.
**Why it's the go-to:** it reduces the problem to plain graph BFS, which is easy to get right and to explain.

### 2. One-pass DFS Returning the Distance: O(n) time, O(h) space
`dfs(node)` returns how far the target is below node (−1 if it isn't). When the target is found at distance d in the left subtree: the node itself counts if d + 1 == k, and right-subtree nodes count at depth k − d − 2. The right side is symmetric. No map, but more cases to get right.

## Dry Run (Approach 1)
Same tree, target 7, k = 3 (the path has to go up twice).

| level | frontier | new nodes (left, right, parent) |
|-------|----------|---------------------------------|
| 0 | {7} | parent 2 |
| 1 | {2} | 4, parent 5 (7 visited) |
| 2 | {4, 5} | 4: parent 2 visited; 5: 6, parent 3 |
| 3 | {6, 3} | stop: **[6, 3]** |

## Edge Case Check
- k = 0 → [target]. ✅
- k bigger than any distance → the frontier empties → []. ✅
- Target is the root → no parent; only goes down. ✅

## ⚠️ Pitfalls
- **No visited set:** BFS walks back to the parent's child and counts it again.
- **Treating it as a down-only search:** misses nodes reached through ancestors (1 in the example).
- **Looking the target up by value** when duplicates are possible; use the node.

## 🎯 What the Interviewer Wants
- See that the tree must be treated as an undirected graph.
- Parent map + BFS with a visited set.
- Optional: the one-pass DFS, which avoids the map.

## Follow-ups
- **Parent pointers already given:** [LC 1650 Lowest Common Ancestor of a Binary Tree III](../39-1650-lowest-common-ancestor-of-a-binary-tree-iii/)
- **Level-by-level BFS on a tree:** [LC 0102 Binary Tree Level Order Traversal](../18-0102-binary-tree-level-order-traversal/)
- **Bottom-up "is it in my subtree?" recursion:** [LC 0236 Lowest Common Ancestor of a Binary Tree](../38-0236-lowest-common-ancestor-of-a-binary-tree/)
