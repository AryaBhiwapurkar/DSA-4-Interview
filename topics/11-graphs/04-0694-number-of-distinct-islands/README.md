---
number: 694
title: Number of Distinct Islands
difficulty: Medium
topic: Graphs
pattern: Flood fill + canonical shape key in a hash set
link: https://leetcode.com/problems/number-of-distinct-islands/
lists: [Interview Extras]
followup_of: ["0200 Number of Islands"]
related: ["0200 Number of Islands", "0695 Max Area of Island", "0711 Number of Distinct Islands II"]
---

# 0694. Number of Distinct Islands

## ⚡ 30-Second Summary
**Pattern:** Flood fill, then hash a canonical form of each island
**Key insight:** Two islands are "the same" iff one is a translation of the other. Store every cell **relative to the island's first cell** (the first one met in a row-major scan); equal shapes then give equal coordinate sets. Put each sorted set in a hash set and return its size.
**Go-to:** Relative-coordinate shapes in a set, O(mn log(mn)) time, O(mn) space

## Problem
(LeetCode Premium.) In a binary grid (1 = land), count the islands with **distinct shapes**. Two islands count as the same if one can be shifted (not rotated or reflected) onto the other. [LeetCode](https://leetcode.com/problems/number-of-distinct-islands/)

**Examples:**
```
Input:  grid = [[1,1,0,0,0],[1,1,0,0,0],[0,0,0,1,1],[0,0,0,1,1]]
Output: 1
Why:    Both islands are 2 × 2 squares.

Input:  grid = [[1,1,0,1,1],[1,0,0,0,0],[0,0,0,0,1],[1,1,0,1,1]]
Output: 3
Why:    The two horizontal pairs match; the two L shapes are mirror images, so they differ.
```

**Constraints:**
- 1 ≤ m, n ≤ 50; cells are 0 or 1.

## Hints
<details><summary>Hint 1</summary>
Finding islands is Number of Islands. What makes two islands equal here?
</details>
<details><summary>Hint 2</summary>
Translation only. If you subtract an anchor cell from every cell of an island, what stays the same for equal shapes?
</details>
<details><summary>Hint 3</summary>
Anchor = the first cell found in a row-major scan. Collect (r − r0, c − c0) for every cell, sort, and insert the list into a hash set. Answer = set size.
</details>

## Clarifying Questions
- Do rotations or reflections count as the same shape? (No, only translation. That's LC 711.)
- 4-directional connectivity? (Yes.)
- Can I modify the grid? (Usually yes; otherwise keep a visited array.)

## Example Walkthrough
Example 2, islands in scan order:
- Anchor (0,0): cells (0,0),(0,1),(1,0) → {(0,0),(0,1),(1,0)}.
- Anchor (0,3): cells (0,3),(0,4) → {(0,0),(0,1)}.
- Anchor (2,4): cells (2,4),(3,3),(3,4) → {(0,0),(1,−1),(1,0)}.
- Anchor (3,0): cells (3,0),(3,1) → {(0,0),(0,1)}, already seen.

Three distinct keys → 3.

## Approaches

### 1. DFS Path Signature: O(mn) time, O(mn) space
Record the move directions of a fixed-order DFS, plus a "back" marker when a call returns. Equal shapes produce equal strings because the DFS order is fixed.

### 2. Relative Coordinates in a Set ⭐ Go-to: O(mn log(mn)) time, O(mn) space
Flood each island, subtract the anchor, sort the offsets, insert into a set.
**Why it's the go-to:** obviously correct (no subtle marker rule), and it extends naturally to LC 711 (try all 8 transforms, keep the smallest).

## Dry Run (Approach 2)
grid = [[1,0,1],[1,0,1]]

| island | anchor | cells | key | set size |
|--------|--------|-------|-----|----------|
| 1 | (0,0) | (0,0),(1,0) | [(0,0),(1,0)] | 1 |
| 2 | (0,2) | (0,2),(1,2) | [(0,0),(1,0)] | 1 (duplicate) |

Answer **1**.

## Edge Case Check
- No land → 0. ✅
- Every island a single cell → 1. ✅
- Mirror-image shapes (e.g. "L" vs "J") → counted as different. ✅

## ⚠️ Pitfalls
- **Path signature without the "back" marker:** different shapes can produce the same direction string.
- **Comparing unsorted offset lists:** with an iterative stack, visit order can differ between equal shapes. Sort (or use a set) first.
- **Anchoring on an arbitrary cell:** the anchor must be chosen the same way for every island (first in scan order).
- **C++ `set<vector<pair<int,int>>>`** works out of the box; `unordered_set` would need a custom hash.

## 🎯 What the Interviewer Wants
- Recognising "count islands" + "canonical key" as two separate steps.
- A canonical form that is provably translation-invariant, and the trade-off against the path signature.

## Follow-ups
- **Plain island count:** [LC 0200 Number of Islands](../02-0200-number-of-islands/)
- **Rotations and reflections count as equal:** LC 0711 Number of Distinct Islands II (not added yet)
- **Largest island instead of distinct shapes:** [LC 0695 Max Area of Island](../03-0695-max-area-of-island/)
