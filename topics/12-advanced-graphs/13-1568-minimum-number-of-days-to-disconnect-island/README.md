---
number: 1568
title: Minimum Number of Days to Disconnect Island
difficulty: Hard
topic: Advanced Graphs
pattern: Answer is 0, 1 or 2: check islands, then try removing each cell (or find an articulation point)
link: https://leetcode.com/problems/minimum-number-of-days-to-disconnect-island/
lists: [Interview Extras]
followup_of: ["1192 Critical Connections in a Network"]
related: ["1192 Critical Connections in a Network", "0200 Number of Islands", "0827 Making A Large Island"]
---

# 1568. Minimum Number of Days to Disconnect Island

## ⚡ 30-Second Summary
**Pattern:** Bounded answer + connectivity checks
**Key insight:** The answer is never more than **2**: any island has a corner-most land cell with at most two land neighbours, and removing those two cuts it off. So: if the grid doesn't have exactly one island, answer 0. If removing some single cell breaks it (or the island is one cell), answer 1. Otherwise 2. With m, n ≤ 30, trying every cell and recounting islands is fast enough; the optimal check is "does the land graph have an articulation point?" (Tarjan).
**Go-to:** Try removing each land cell, O((mn)²) time, O(mn) space

## Problem
In a 0/1 grid, the grid is "connected" when it has exactly one island (4-directional). Each day you can turn one land cell into water. Return the minimum number of days to make the grid disconnected (zero islands or more than one). [LeetCode](https://leetcode.com/problems/minimum-number-of-days-to-disconnect-island/)

**Examples:**
```
Input:  grid = [[0,1,1,0],[0,1,1,0],[0,0,0,0]]
Output: 2
Why:    A 2 × 2 block survives any single removal; removing two diagonal cells splits it.

Input:  grid = [[1,1]]
Output: 2
Why:    Removing one cell still leaves one island; removing both leaves zero islands.
```

**Constraints:**
- 1 ≤ m, n ≤ 30.

## Hints
<details><summary>Hint 1</summary>
What is the largest the answer can ever be? Think about the top-left land cell.
</details>
<details><summary>Hint 2</summary>
It's at most 2, so you only need to decide between 0, 1 and 2. How do you test "0" and "1" directly?
</details>
<details><summary>Hint 3</summary>
0 if the island count isn't 1. Otherwise try each land cell: turn it to water, recount; any count ≠ 1 means 1. Else 2. (Faster: 1 iff the land graph has an articulation point, or has a single cell.)
</details>

## Clarifying Questions
- Does zero islands count as disconnected? (Yes.)
- Can the grid already be disconnected? (Yes: answer 0.)
- Diagonal cells connected? (No, 4-directional only.)

## Example Walkthrough
Example 1: one island of four cells in a 2 × 2 block. Removing any one cell leaves an L of three cells, still one island, so the answer isn't 1. The bound says 2.

## Approaches

### 1. Try Removing Each Land Cell ⭐ Go-to: O((mn)²) time, O(mn) space
Count islands (0 → done). For each land cell, set it to water, recount, restore. Any recount ≠ 1 → 1. Otherwise 2.
**Why it's the go-to:** with at most 900 cells it's about 810k cell visits, simple and hard to get wrong.

### 2. Articulation Points (Tarjan): O(mn) time, O(mn) space
Treat land cells as graph nodes. Run one DFS with discovery times and low-links; a non-root u is a cut vertex if a child v has `low[v] >= disc[u]`, the root if it has ≥ 2 DFS children. Cut vertex (or a single land cell) → 1, else 2.

## Dry Run (Approach 1)
Example 1 (land at (0,1), (0,2), (1,1), (1,2)); island count is 1.

| removed cell | islands left | disconnected? |
|--------------|-------------:|---------------|
| (0,1) | 1 | no |
| (0,2) | 1 | no |
| (1,1) | 1 | no |
| (1,2) | 1 | no |

No single removal works → answer **2**.

## Edge Case Check
- No land, or already 2+ islands → 0. ✅
- A single land cell → 1 (removing it leaves zero islands). ✅
- Two land cells → 2 (neither is a cut vertex). ✅
- A ring with a hole → 2. ✅

## ⚠️ Pitfalls
- **Forgetting the bound:** trying all pairs of cells is unnecessary; the answer is ≤ 2.
- **Single-cell island:** no articulation point exists, yet the answer is 1 (zero islands counts).
- **Tarjan root rule:** the root is a cut vertex only with ≥ 2 DFS children; using `low[v] >= disc[root]` for it marks every root.
- **Not restoring the cell** after each trial in approach 1.

## 🎯 What the Interviewer Wants
- The "answer ≤ 2" argument, which turns a search into three checks.
- A correct island count, and articulation points as the optimal follow-up.

## Follow-ups
- **Bridges instead of cut vertices:** [LC 1192 Critical Connections in a Network](../12-1192-critical-connections-in-a-network/)
- **Count islands:** [LC 0200 Number of Islands](../../11-graphs/02-0200-number-of-islands/)
- **Flip one cell to join islands:** [LC 0827 Making A Large Island](../../11-graphs/36-0827-making-a-large-island/)
