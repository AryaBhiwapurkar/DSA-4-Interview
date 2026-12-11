---
number: 886
title: Possible Bipartition
difficulty: Medium
topic: Graphs
pattern: Bipartite check by BFS 2-colouring on a dislike graph
link: https://leetcode.com/problems/possible-bipartition/
lists: [Interview Extras]
followup_of: ["0785 Is Graph Bipartite?"]
related: ["0785 Is Graph Bipartite?", "0990 Satisfiability of Equality Equations", "1042 Flower Planting With No Adjacent"]
---

# 0886. Possible Bipartition

## ⚡ 30-Second Summary
**Pattern:** 2-colouring = bipartite check
**Key insight:** "Split into two groups so no dislike pair shares a group" is exactly "is the dislike graph bipartite?". Build an undirected adjacency list from the pairs, then BFS-colour every component, giving each neighbour the opposite colour. A neighbour that already has the **same** colour means an odd cycle, so the split is impossible.
**Go-to:** BFS colouring, O(n + E) time, O(n + E) space

## Problem
People are numbered 1..n. Each pair in `dislikes` must end up in different groups. Return whether everyone can be split into two groups this way. [LeetCode](https://leetcode.com/problems/possible-bipartition/)

**Examples:**
```
Input:  n = 4, dislikes = [[1,2],[1,3],[2,4]]
Output: true
Why:    Groups {1,4} and {2,3} keep every disliking pair apart.

Input:  n = 3, dislikes = [[1,2],[1,3],[2,3]]
Output: false
Why:    The three people form a triangle; two of them must share a group.
```

**Constraints:**
- 1 ≤ n ≤ 2000; up to 10⁴ pairs; all pairs distinct, a_i < b_i.

## Hints
<details><summary>Hint 1</summary>
Draw people as nodes and dislikes as edges. What does a valid split look like on that graph?
</details>
<details><summary>Hint 2</summary>
Every edge goes between the two groups: the graph is bipartite. When is a graph not bipartite?
</details>
<details><summary>Hint 3</summary>
When it has an odd cycle. BFS from each uncoloured node, colour neighbours with the opposite colour, and fail if a neighbour already has your colour.
</details>

## Clarifying Questions
- Are people 1-indexed? (Yes, 1..n; size arrays n + 1.)
- Is the graph connected? (No, colour every component.)
- Can a group be empty? (Yes, so no dislikes at all → true.)

## Example Walkthrough
Example 1: colour 1 → A. Neighbours 2, 3 → B. From 2: neighbour 4 → A. From 3: neighbour 1 is A, fine. No conflict → true.

## Approaches

### 1. Union-Find: O((n + E) α(n)) time, O(n + E) space
All the people a person dislikes must end up in the same group (the other one). For each person, union all their disliked neighbours together; if any neighbour ends up in the person's own set, fail.

### 2. BFS Colouring ⭐ Go-to: O(n + E) time, O(n + E) space
Colour components one by one; any same-colour edge means no.
**Why it's the go-to:** the direct definition of bipartite, easy to trace, and it's the same code as LC 785.

## Dry Run (Approach 2)
n = 3, dislikes = [[1,2],[1,3],[2,3]]

| pop | colour | neighbour | neighbour colour | action |
|-----|--------|-----------|------------------|--------|
| 1 | 0 | 2 | none | colour 1, push |
| 1 | 0 | 3 | none | colour 1, push |
| 2 | 1 | 3 | 1 | same colour → **false** |

## Edge Case Check
- No dislikes → true. ✅
- n = 1 → true. ✅
- Odd cycle in a later component → caught because every component is coloured. ✅

## ⚠️ Pitfalls
- **Directed edges only:** dislikes are mutual; add both directions.
- **0-indexed arrays for 1..n people:** size n + 1 or subtract 1.
- **Only colouring from node 1:** disconnected components are missed.

## 🎯 What the Interviewer Wants
- Translating "two groups" into "bipartite graph" quickly.
- A BFS colouring that covers every component, and the odd-cycle explanation.

## Follow-ups
- **Same check on an adjacency list:** [LC 0785 Is Graph Bipartite?](../24-0785-is-graph-bipartite/)
- **Union-Find on equal/not-equal constraints:** [LC 0990 Satisfiability of Equality Equations](../28-0990-satisfiability-of-equality-equations/)
- **More than two colours, greedy works:** LC 1042 Flower Planting With No Adjacent (not added yet)
