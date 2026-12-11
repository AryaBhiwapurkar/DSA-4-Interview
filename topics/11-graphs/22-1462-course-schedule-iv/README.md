---
number: 1462
title: Course Schedule IV
difficulty: Medium
topic: Graphs
pattern: Transitive closure (Floyd–Warshall on booleans) for many reachability queries
link: https://leetcode.com/problems/course-schedule-iv/
lists: [Interview Extras]
followup_of: ["0207 Course Schedule"]
related: ["0207 Course Schedule", "0210 Course Schedule II", "0399 Evaluate Division"]
---

# 1462. Course Schedule IV

## ⚡ 30-Second Summary
**Pattern:** Precompute reachability once, answer each query in O(1)
**Key insight:** "Is u a prerequisite of v" means "is there a path u → v" in the prerequisite DAG. With n ≤ 100, compute the full reachability matrix: `reach[i][j] |= reach[i][k] && reach[k][j]` for every k (Floyd–Warshall with booleans), in O(n³) = 10⁶ steps. Each query is then a lookup.
**Go-to:** Floyd–Warshall closure, O(n³ + q) time, O(n²) space

## Problem
Given n courses and direct prerequisite pairs `[a, b]` (a must be taken before b), answer queries `[u, v]`: is u a prerequisite of v, directly or indirectly? [LeetCode](https://leetcode.com/problems/course-schedule-iv/)

**Examples:**
```
Input:  n = 2, prerequisites = [[1,0]], queries = [[0,1],[1,0]]
Output: [false,true]
Why:    1 → 0 exists; there is no path 0 → 1.

Input:  n = 2, prerequisites = [], queries = [[1,0],[0,1]]
Output: [false,false]
Why:    No prerequisites at all.

Input:  n = 3, prerequisites = [[1,2],[1,0],[2,0]], queries = [[1,0],[1,2]]
Output: [true,true]
Why:    Both are direct edges (1 → 0 is also reachable via 2).
```

**Constraints:**
- 2 ≤ n ≤ 100; the prerequisite graph is a DAG; up to 10⁴ queries.

## Hints
<details><summary>Hint 1</summary>
Rephrase a query as a graph question.
</details>
<details><summary>Hint 2</summary>
Is v reachable from u? With up to 10⁴ queries, recomputing a DFS each time is wasteful. What does n ≤ 100 allow?
</details>
<details><summary>Hint 3</summary>
An n × n reachability matrix. Start with the direct edges, then for k in 0..n−1, for i, j: reach[i][j] |= reach[i][k] && reach[k][j].
</details>

## Clarifying Questions
- Is the graph acyclic? (Yes, guaranteed.)
- Does a course count as its own prerequisite? (Queries have u ≠ v.)
- Number of queries vs n? (q up to 10⁴, n ≤ 100: precomputation pays off.)

## Example Walkthrough
Example 3: edges 1 → 2, 1 → 0, 2 → 0. With k = 2: reach[1][2] && reach[2][0] → reach[1][0] (already true). Queries (1,0) and (1,2) → true, true.

## Approaches

### 1. DFS per Query: O(q · (n + E)) time, O(n + E) space
Fine for few queries; repeats work for many.

### 2. Floyd–Warshall Closure ⭐ Go-to: O(n³ + q) time, O(n²) space
Three nested loops on a boolean matrix.
**Why it's the go-to:** five lines, and n ≤ 100 makes n³ cheap. (Alternative: topological order, propagating each node's ancestor set (a bitset) to its children: O(n · E / 64).)

## Dry Run (Approach 2)
n = 3, edges 1 → 2, 2 → 0 (chain).

| k | new true entries |
|---|------------------|
| 0 | none (0 has no outgoing edges) |
| 1 | none (nothing reaches 1) |
| 2 | reach[1][0] = reach[1][2] && reach[2][0] = **true** |

## Edge Case Check
- No prerequisites → all false. ✅
- Long chains → transitive entries filled. ✅
- Reverse-direction queries → false (DAG). ✅

## ⚠️ Pitfalls
- **Loop order:** k must be the **outermost** loop in Floyd–Warshall.
- **Edge direction:** `[a, b]` means a → b (a is the prerequisite of b).
- **DFS per query without memo** when q is large: repeated O(n + E) work.

## 🎯 What the Interviewer Wants
- Recognising reachability and choosing precomputation for many queries.
- Correct Floyd–Warshall loop order, or a topological propagation.

## Follow-ups
- **Can all courses be finished (cycle check):** [LC 0207 Course Schedule](../20-0207-course-schedule/)
- **Produce an order:** [LC 0210 Course Schedule II](../21-0210-course-schedule-ii/)
- **Weighted path queries:** [LC 0399 Evaluate Division](../30-0399-evaluate-division/)
