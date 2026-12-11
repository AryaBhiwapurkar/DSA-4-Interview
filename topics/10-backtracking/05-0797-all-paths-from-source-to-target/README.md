---
number: 797
title: All Paths From Source to Target
difficulty: Medium
topic: Backtracking
pattern: DFS over a DAG with one shared path (push, recurse, pop)
link: https://leetcode.com/problems/all-paths-from-source-to-target/
lists: [Interview Extras]
followup_of: []
related: ["0046 Permutations", "0207 Course Schedule", "2328 Number of Increasing Paths in a Grid"]
---

# 0797. All Paths From Source to Target

## ⚡ 30-Second Summary
**Pattern:** Backtracking on a graph: one path list, push / recurse / pop
**Key insight:** The graph is a **DAG**, so a DFS from node 0 can never loop and needs **no visited set**: every walk that reaches n − 1 is a distinct answer. Keep one shared path, append a neighbour, recurse, then pop it. Copy the path only when you reach the target.
**Go-to:** DFS backtracking, O(2ⁿ · n) time (output size), O(n) extra space

## Problem
Given a directed acyclic graph of n nodes as an adjacency list, return every path from node 0 to node n − 1, in any order. [LeetCode](https://leetcode.com/problems/all-paths-from-source-to-target/)

**Examples:**
```
Input:  graph = [[1,2],[3],[3],[]]
Output: [[0,1,3],[0,2,3]]
Why:    Node 0 can go through 1 or through 2, and both lead straight to 3.

Input:  graph = [[4,3,1],[3,2,4],[3],[4],[]]
Output: [[0,4],[0,3,4],[0,1,3,4],[0,1,2,3,4],[0,1,4]]
Why:    Every route from 0 that ends at 4, including the direct edge.
```

**Constraints:**
- 2 ≤ n ≤ 15; the graph is a DAG with no self-loops; edges are distinct.

## Hints
<details><summary>Hint 1</summary>
The graph has no cycles. Do you need to remember which nodes you've visited?
</details>
<details><summary>Hint 2</summary>
Walk from node 0 depth-first, carrying the path so far. What do you do when you reach n − 1?
</details>
<details><summary>Hint 3</summary>
Append the neighbour to one shared path, recurse, then pop it. At the target, save a copy of the path.
</details>

## Clarifying Questions
- Is the graph guaranteed acyclic? (Yes; with cycles you'd need an on-path set.)
- Any output order? (Yes; the code sorts before printing so both languages match.)
- Can node 0 be the target? (No, n ≥ 2.)

## Example Walkthrough
Example 1: path [0] → push 1 → [0,1] → push 3 → target, save [0,1,3] → pop back to [0] → push 2 → [0,2] → push 3 → save [0,2,3].

## Approaches

### 1. BFS of Partial Paths: O(2ⁿ · n) time, O(2ⁿ · n) space
Queue whole paths; pop one, extend it by each neighbour of its last node; save the ones ending at n − 1. Simple, but every partial path is a full copy held in memory.

### 2. DFS Backtracking ⭐ Go-to: O(2ⁿ · n) time, O(n) extra space
One path list, copied only at the target.
**Why it's the go-to:** the classic backtracking template, and memory beyond the output is just the recursion depth.

## Dry Run (Approach 2)
graph = [[4,3,1],[3,2,4],[3],[4],[]].

| path | action | saved |
|------|--------|-------|
| [0,4] | target | [0,4] |
| [0,3,4] | target | [0,3,4] |
| [0,1,3,4] | target | [0,1,3,4] |
| [0,1,2,3,4] | target | [0,1,2,3,4] |
| [0,1,4] | target | [0,1,4] |

The number of paths can grow like 2ⁿ⁻² (a DAG where every node links to every later node), which is why the bound is exponential.

## Edge Case Check
- Direct edge 0 → n − 1 only → [[0, n−1]]. ✅
- Target unreachable → []. ✅
- Maximum fan-out DAG → 2ⁿ⁻² paths, all produced. ✅

## ⚠️ Pitfalls
- **Saving the shared path itself:** later pops mutate it; append a copy (`path[:]` / `res.push_back(path)` copies in C++).
- **Adding a visited set:** unnecessary for a DAG, and wrong if it isn't undone, since a node can sit on many different paths.
- **Forgetting to pop** after the recursive call corrupts every later path.

## 🎯 What the Interviewer Wants
- Using acyclicity to drop the visited set, and the push / recurse / pop template.
- Explaining why the output itself can be exponential.

## Follow-ups
- **Count paths instead of listing them (memo on node):** [LC 2328 Number of Increasing Paths in a Grid](../../14-2d-dp/31-2328-number-of-increasing-paths-in-a-grid/)
- **Detect whether a directed graph has a cycle at all:** [LC 0207 Course Schedule](../../11-graphs/20-0207-course-schedule/)
- **Same push / recurse / pop template on choices:** [LC 0046 Permutations](../03-0046-permutations/)
