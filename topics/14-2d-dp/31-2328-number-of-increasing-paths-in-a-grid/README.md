---
number: 2328
title: Number of Increasing Paths in a Grid
difficulty: Hard
topic: 2-D Dynamic Programming
pattern: DFS + memo on a DAG (count paths starting at each cell)
link: https://leetcode.com/problems/number-of-increasing-paths-in-a-grid/
lists: [Interview Extras]
followup_of: ["0329 Longest Increasing Path in a Matrix"]
related: ["0329 Longest Increasing Path in a Matrix", "0062 Unique Paths", "0797 All Paths From Source to Target"]
---

# 2328. Number of Increasing Paths in a Grid

## ⚡ 30-Second Summary
**Pattern:** Memoised DFS over an implicit DAG
**Key insight:** "Strictly increasing" means a path can never revisit a cell, so the moves form a DAG and no visited set is needed. Let `ways(cell)` = number of increasing paths **starting** at that cell = `1` (the cell alone) + the sum of `ways(neighbour)` over larger neighbours. Each cell is computed once. Answer = sum over all cells, mod 10⁹+7. (Equivalently: sort cells by value and push counts upward.)
**Go-to:** DFS + memo, O(m·n) time, O(m·n) space

## Problem
Count all strictly increasing paths in a grid (4-directional moves, any start and end, single cells count), modulo 10⁹ + 7. [LeetCode](https://leetcode.com/problems/number-of-increasing-paths-in-a-grid/)

**Examples:**
```
Input:  grid = [[1,1],[3,4]]
Output: 8
Why:    4 single cells, plus 1→3, 1→4, 3→4, and 1→3→4.

Input:  grid = [[1],[2]]
Output: 3
Why:    The two single cells and 1→2.
```

**Constraints:**
- 1 ≤ m, n ≤ 1000; m·n ≤ 10⁵; values up to 10⁵. Answer mod 10⁹ + 7.

## Hints
<details><summary>Hint 1</summary>
Can an increasing path loop back to a cell it already used? What does that say about the graph?
</details>
<details><summary>Hint 2</summary>
It's a DAG, so count paths that start at each cell. How does a cell's count relate to its neighbours'?
</details>
<details><summary>Hint 3</summary>
ways(c) = 1 + sum of ways(nb) for neighbours with a larger value. Memoise; sum ways over all cells mod 1e9+7.
</details>

## Clarifying Questions
- Does a single cell count as a path? (Yes.)
- Strictly increasing, or non-decreasing? (Strictly.)
- Are paths counted by direction? (Yes; 1→3 and 3→1 can't both be increasing anyway.)

## Example Walkthrough
[[1,1],[3,4]]: ways(4) = 1. ways(3) = 1 + ways(4) = 2. Top-right 1 has the larger neighbour 4: 1 + 1 = 2. Top-left 1 has the larger neighbour 3: 1 + 2 = 3. Total 1 + 2 + 2 + 3 = 8.

## Approaches

### 1. DFS from Every Cell, No Memo: exponential time, O(m·n) space
Enumerate every increasing path explicitly by DFS. Correct, but it repeats the same suffixes many times.

### 2. DFS + Memo ⭐ Go-to: O(m·n) time, O(m·n) space
Cache `ways(cell)`; each cell's count is computed once from at most 4 neighbours.
**Why it's the go-to:** a one-line change from approach 1, and it's the same template as LC 329. (Sorting cells by value descending and filling bottom-up avoids deep recursion.)

## Dry Run (Approach 2)
grid = [[1,2],[3,4]].

| cell (value) | larger neighbours | ways |
|--------------|-------------------|------|
| (1,1) 4 | – | 1 |
| (0,1) 2 | 4 | 1 + 1 = 2 |
| (1,0) 3 | 4 | 1 + 1 = 2 |
| (0,0) 1 | 2, 3 | 1 + 2 + 2 = 5 |

Total = 1 + 2 + 2 + 5 = **10**.

## Edge Case Check
- 1 × 1 grid → 1. ✅
- All equal values → m·n (only single cells). ✅
- A long increasing snake → deep recursion: raise the limit or go bottom-up by sorted value. ✅

## ⚠️ Pitfalls
- **Adding a visited set:** unnecessary (strictly increasing already prevents cycles) and wrong if it blocks other paths.
- **Forgetting the mod** inside the neighbour sum: counts grow exponentially.
- **Python recursion depth** on 10⁵ cells: use the sorted-order bottom-up fill, or raise the limit.

## 🎯 What the Interviewer Wants
- Recognising the DAG and turning "count all paths" into a memoised per-cell count.
- Discussing recursion depth and the sort-by-value alternative.

## Follow-ups
- **Longest instead of count:** [LC 0329 Longest Increasing Path in a Matrix](../30-0329-longest-increasing-path-in-a-matrix/)
- **Counting paths in a grid DAG with fixed moves:** [LC 0062 Unique Paths](../01-0062-unique-paths/)
- **List every path in an explicit DAG:** [LC 0797 All Paths From Source to Target](../../10-backtracking/05-0797-all-paths-from-source-to-target/)
