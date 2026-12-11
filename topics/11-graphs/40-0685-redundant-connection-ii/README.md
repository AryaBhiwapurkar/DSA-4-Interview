---
number: 685
title: Redundant Connection II
difficulty: Hard
topic: Graphs
pattern: Rooted tree + 1 edge: two-parent candidates + Union-Find cycle check
link: https://leetcode.com/problems/redundant-connection-ii/
lists: [Interview Extras]
followup_of: ["0684 Redundant Connection"]
related: ["0684 Redundant Connection", "0261 Graph Valid Tree", "0207 Course Schedule"]
---

# 0685. Redundant Connection II

## ⚡ 30-Second Summary
**Pattern:** Case analysis + Union-Find
**Key insight:** A rooted tree plus one extra **directed** edge breaks the tree in one of three ways:
1. A node now has **two parents**, and there's no cycle.
2. A node has **two parents**, and one of those parent edges is on a cycle.
3. There's **no** two-parent node, but there is a cycle (the extra edge points back at the root).

First scan for a node with two incoming edges. Call the earlier one `cand1` and the later one `cand2`. Then union all edges except `cand2`:
- If a cycle still appears, the answer is `cand1` when it exists (case 2), otherwise the edge that closed the cycle (case 3).
- If no cycle appears, the answer is `cand2` (case 1).

**Go-to:** Candidates + Union-Find, O(n · α(n)) time, O(n) space

## Problem
A directed graph started as a rooted tree on nodes 1..n (every node has one parent, except the root), and then one extra directed edge was added. Return an edge whose removal turns the graph back into a rooted tree. If several work, return the one that appears last in the input. [LeetCode](https://leetcode.com/problems/redundant-connection-ii/)

**Examples:**
```
Input:  edges = [[1,2],[1,3],[2,3]]
Output: [2,3]
Why:    Node 3 has two parents (1 and 2); removing either works, and [2,3] comes last.

Input:  edges = [[1,2],[2,3],[3,4],[4,1],[1,5]]
Output: [4,1]
Why:    Nobody has two parents, but 1 → 2 → 3 → 4 → 1 is a cycle; [4,1] closes it.
```

**Constraints:**
- 3 ≤ n ≤ 1000; edges.length = n; nodes are 1..n; no repeated edges.

## Hints
<details><summary>Hint 1</summary>
In a rooted tree every node except the root has exactly one parent. What can the extra edge do to that rule?
</details>
<details><summary>Hint 2</summary>
Either some node gets a second parent, or the root gets a parent (creating a cycle with no two-parent node). When a node has two parents, one of its two incoming edges must go.
</details>
<details><summary>Hint 3</summary>
Record the two incoming edges of the two-parent node (cand1 earlier, cand2 later). Union-Find all edges except cand2. A cycle → return cand1 if it exists, else the edge closing the cycle. No cycle → return cand2.
</details>

## Clarifying Questions
- Directed edges [u, v] mean u is the parent of v? (Yes.)
- Several valid answers? (Return the last one in input order.)
- Is exactly one edge extra? (Yes, n nodes and n edges.)

## Example Walkthrough
Example 1: parent[2] = 1, parent[3] = 1, then [2,3] gives node 3 a second parent → cand1 = [1,3], cand2 = [2,3]. Union everything except [2,3]: [1,2], [1,3] → no cycle → return cand2 = [2,3].

Example 2: no node has two parents. Union [1,2], [2,3], [3,4], then [4,1] finds 4 and 1 already connected → cycle, no candidate → return [4,1].

## Approaches

### 1. Try Removing Each Edge (Last First): O(n²) time, O(n) space
For each edge from the end, remove it and check whether the rest is a rooted tree: every node has at most one parent, exactly one node has none (the root), and a BFS from the root reaches all n nodes. Return the first edge that works.

### 2. Candidates + Union-Find ⭐ Go-to: O(n · α(n)) time, O(n) space
**Why it's the go-to:** linear, and it shows you can reason about the three cases cleanly instead of brute-forcing.

## Dry Run (Approach 2)
edges = [[2,1],[3,1],[4,2],[1,4]] (two parents **and** a cycle).

| step | edge | action | result |
|------|------|--------|--------|
| scan | [3,1] | node 1 already has parent 2 | cand1 = [2,1], cand2 = [3,1] |
| union | [2,1] | join 2, 1 | ok |
| union | [3,1] | skipped (cand2) | – |
| union | [4,2] | join 4, 2 | ok |
| union | [1,4] | 1 and 4 already joined | cycle, cand1 exists → **[2,1]** |

Check: removing [2,1] leaves 3 → 1 → 4 → 2, a valid tree rooted at 3.

## Edge Case Check
- Two parents, no cycle → cand2 (the later one). ✅
- Two parents, cycle through cand1 → cand1. ✅
- No two-parent node (extra edge into the root) → the cycle-closing edge. ✅

## ⚠️ Pitfalls
- **Treating it like 0684 (undirected):** the first cycle edge can be wrong when a node has two parents.
- **Overwriting the first parent** when you find the second: keep parent[v] from the first edge so cand1 is right.
- **Returning cand1 when there's no cycle:** the rule is "later edge wins" when both removals are valid, so return cand2.
- **Union-Find over directed edges:** that's fine here; it only detects the undirected cycle, while the parent scan handles direction.

## 🎯 What the Interviewer Wants
- The three-case analysis, stated before coding.
- Clean reuse of Union-Find from 0684, with the two-parent twist.

## Follow-ups
- **Undirected version:** [LC 0684 Redundant Connection](../26-0684-redundant-connection/)
- **Is this graph a tree?** [LC 0261 Graph Valid Tree](../27-0261-graph-valid-tree/)
- **Cycle detection in a directed graph:** [LC 0207 Course Schedule](../20-0207-course-schedule/)
