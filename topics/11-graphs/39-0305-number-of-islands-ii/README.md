---
number: 305
title: Number of Islands II
difficulty: Hard
topic: Graphs
pattern: Online Union-Find: add a cell, union with land neighbours, track the count
link: https://leetcode.com/problems/number-of-islands-ii/
lists: [Interview Extras]
followup_of: ["0200 Number of Islands"]
related: ["0200 Number of Islands", "0323 Number of Connected Components in an Undirected Graph", "0827 Making A Large Island"]
---

# 0305. Number of Islands II

## ⚡ 30-Second Summary
**Pattern:** Dynamic connectivity with only additions → Union-Find
**Key insight:** Each new land cell starts as its own island (count + 1). Then union it with each of its up to 4 land neighbours; every union that actually merges two different sets lowers the count by 1. Re-adding a cell that is already land changes nothing. Each operation is nearly O(1), so k additions cost O(k · α).
**Go-to:** Union-Find over cell ids, O(mn + k · α(mn)) time, O(mn) space

## Problem
(LeetCode Premium.) An m × n grid starts as all water. Positions are turned into land one at a time. After each addition, return the current number of islands. [LeetCode](https://leetcode.com/problems/number-of-islands-ii/)

**Examples:**
```
Input:  m = 3, n = 3, positions = [[0,0],[0,1],[1,2],[2,1]]
Output: [1,1,2,3]
Why:    (0,1) joins (0,0); (1,2) and (2,1) each start a separate island.

Input:  m = 1, n = 1, positions = [[0,0]]
Output: [1]
Why:    One land cell.
```

**Constraints:**
- m, n, k ≤ 10⁴ with m·n ≤ 10⁴; positions may repeat.

## Hints
<details><summary>Hint 1</summary>
Recounting islands with BFS after every addition costs O(mn) each time. What structure handles "merge groups" incrementally?
</details>
<details><summary>Hint 2</summary>
Union-Find. What happens to the island count when a new cell appears, and when it merges with a neighbour?
</details>
<details><summary>Hint 3</summary>
New land: count++. For each land neighbour: if find(cell) != find(neighbour), union and count−−. Skip duplicates.
</details>

## Clarifying Questions
- Can a position repeat? (Yes: the count is unchanged.)
- 4-directional connectivity? (Yes.)
- Is the output one count per addition? (Yes.)

## Example Walkthrough
Example 1: (0,0) → 1. (0,1) → 2, then union with (0,0) → 1. (1,2) → 2 (no land neighbours: (0,2) is water). (2,1) → 3.

## Approaches

### 1. Recount with BFS After Each Addition: O(k · mn) time, O(mn) space
Correct, but repeats all the work every time.

### 2. Union-Find ⭐ Go-to: O(mn + k · α(mn)) time, O(mn) space
Cell id = r·n + c; parent −1 means water.
**Why it's the go-to:** the textbook online-connectivity solution.

## Dry Run (Approach 2)
m = 2, n = 2, positions [[0,0],[1,1],[0,1]].

| add | count after add | unions that merge | count |
|-----|-----------------|-------------------|-------|
| (0,0) | 1 | – | 1 |
| (1,1) | 2 | – | 2 |
| (0,1) | 3 | with (0,0), with (1,1) | **1** |

## Edge Case Check
- Duplicate position → same count again. ✅
- A new cell bridging two islands → count drops by 2 − 1. ✅
- One cell grid → [1]. ✅

## ⚠️ Pitfalls
- **Not skipping duplicates:** the count increments wrongly.
- **Decrementing on every neighbour** instead of only on successful unions (two neighbours may already be in the same island).
- **Using 0 as "water"** when 0 is also a valid cell id: use −1.

## 🎯 What the Interviewer Wants
- Recognising incremental connectivity → Union-Find.
- Correct count bookkeeping with path compression and union by rank.

## Follow-ups
- **Static grid:** [LC 0200 Number of Islands](../02-0200-number-of-islands/)
- **Union-Find on an edge list:** [LC 0323 Number of Connected Components in an Undirected Graph](../10-0323-number-of-connected-components-in-an-undirected-graph/)
- **Joining islands by one flip:** [LC 0827 Making A Large Island](../36-0827-making-a-large-island/)
