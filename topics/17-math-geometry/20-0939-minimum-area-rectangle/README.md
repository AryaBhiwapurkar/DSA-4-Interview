---
number: 939
title: Minimum Area Rectangle
difficulty: Medium
topic: Math & Geometry
pattern: Pick two points as a diagonal, look up the other two corners
link: https://leetcode.com/problems/minimum-area-rectangle/
lists: [Interview Extras]
followup_of: []
related: ["2013 Detect Squares", "0963 Minimum Area Rectangle II", "0149 Max Points on a Line"]
---

# 0939. Minimum Area Rectangle

## ⚡ 30-Second Summary
**Pattern:** Diagonal pair + hash set of points
**Key insight:** An axis-aligned rectangle is fixed by one diagonal. For every pair (x1, y1), (x2, y2) with x1 ≠ x2 and y1 ≠ y2, the rectangle exists iff (x1, y2) and (x2, y1) are also in the set. Check in O(1) each, keep the smallest |x1 − x2| · |y1 − y2|. Return 0 if none.
**Go-to:** Diagonal pairs + set, O(n²) time, O(n) space

## Problem
Given distinct points on a plane, return the minimum area of a rectangle with sides parallel to the axes whose four corners are all in the set, or 0 if no such rectangle exists. [LeetCode](https://leetcode.com/problems/minimum-area-rectangle/)

**Examples:**
```
Input:  points = [[1,1],[1,3],[3,1],[3,3],[2,2]]
Output: 4
Why:    The 2 × 2 square with corners (1,1), (1,3), (3,1), (3,3); (2,2) doesn't form a smaller one.

Input:  points = [[1,1],[1,3],[3,1],[3,3],[4,1],[4,3]]
Output: 2
Why:    Corners (3,1), (3,3), (4,1), (4,3) give 1 × 2.
```

**Constraints:**
- 1 ≤ n ≤ 500; coordinates in [0, 4 · 10⁴]; points are distinct.

## Hints
<details><summary>Hint 1</summary>
Trying all groups of 4 points is O(n⁴). How few points determine an axis-aligned rectangle?
</details>
<details><summary>Hint 2</summary>
Two opposite corners. Given them, where must the other two be?
</details>
<details><summary>Hint 3</summary>
Put all points in a hash set. For each pair with different x and different y, check (x1, y2) and (x2, y1) are in the set; track the minimum area.
</details>

## Clarifying Questions
- Axis-aligned only? (Yes; rotated is LC 963.)
- No rectangle → 0? (Yes.)
- Duplicate points? (No, distinct.)

## Example Walkthrough
Example 2: pair (3,1)–(4,3): need (3,3) ✓ and (4,1) ✓ → area 1 · 2 = 2. Pair (1,1)–(3,3) gives 4, (1,1)–(4,3) gives 6. Minimum 2.

## Approaches

### 1. Diagonal Pairs + Point Set ⭐ Go-to: O(n²) time, O(n) space
**Why it's the go-to:** short, obviously correct, and n ≤ 500 makes n² = 2.5 · 10⁵ checks.

### 2. Group by Column, Remember Last x per y-pair: O(Σ k²) time, O(n²) space
Sort points by x. For each column, for every pair (y1, y2) of its y's, if that pair was seen at an earlier column x', a rectangle of width x − x' exists; update the minimum and set last[(y1, y2)] = x. Faster when points spread over many columns, but more code.

## Dry Run (Approach 1)
points = [[1,1],[1,3],[3,1],[3,3],[2,2]].

| p1 | p2 | other corners present? | area | best |
|----|----|------------------------|------|------|
| (1,1) | (3,3) | (1,3) ✓ (3,1) ✓ | 4 | 4 |
| (1,1) | (2,2) | (1,2) ✗ | – | 4 |
| (1,3) | (3,1) | (1,1) ✓ (3,3) ✓ | 4 | 4 |
| (2,2) | (3,3) | (2,3) ✗ | – | 4 |

Answer **4**.

## Edge Case Check
- Fewer than 4 points → 0. ✅
- All points on one line → every pair is skipped → 0. ✅
- Same rectangle found via both diagonals → counted twice, harmless for a min. ✅

## ⚠️ Pitfalls
- **Not skipping pairs with equal x or equal y:** they're a side, not a diagonal, and give area 0.
- **C++ key collisions:** `x * 40001 + y` (or a set of pairs); `x * 10 + y`-style keys collide.
- **Returning INT_MAX when nothing is found:** convert to 0.

## 🎯 What the Interviewer Wants
- Reducing to "two points fix the rectangle" with O(1) lookups.
- Clean handling of no-rectangle and degenerate pairs.

## Follow-ups
- **Count squares with a query point:** [LC 2013 Detect Squares](../19-2013-detect-squares/)
- **Rectangles at any angle:** [LC 0963 Minimum Area Rectangle II](../21-0963-minimum-area-rectangle-ii/)
