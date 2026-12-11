---
number: 963
title: Minimum Area Rectangle II
difficulty: Medium
topic: Math & Geometry
pattern: Group point pairs by (midpoint, length): equal diagonals with a shared midpoint form a rectangle
link: https://leetcode.com/problems/minimum-area-rectangle-ii/
lists: [Interview Extras]
followup_of: ["0939 Minimum Area Rectangle"]
related: ["0939 Minimum Area Rectangle", "2013 Detect Squares", "0149 Max Points on a Line"]
---

# 0963. Minimum Area Rectangle II

## ⚡ 30-Second Summary
**Pattern:** Hash point pairs as candidate diagonals
**Key insight:** A quadrilateral is a rectangle exactly when its two diagonals **share a midpoint and have equal length**. So hash every pair of points by (doubled midpoint, squared length). Any two pairs in the same bucket are the diagonals of a rectangle, possibly rotated; its sides are the distances from one endpoint of the first diagonal to the two endpoints of the second. Keep the minimum area.
**Go-to:** Diagonal grouping, O(n²) pairs plus pairs within each bucket, O(n²) space

## Problem
Given distinct points in the plane, return the minimum area of a rectangle whose four corners are among the points; the sides do **not** have to be parallel to the axes. Return 0 if no rectangle exists. Answers within 10⁻⁵ are accepted. [LeetCode](https://leetcode.com/problems/minimum-area-rectangle-ii/)

**Examples:**
```
Input:  points = [[1,2],[2,1],[1,0],[0,1]]
Output: 2.00000
Why:    The four points form a square tilted by 45°, with sides of length √2.

Input:  points = [[0,1],[2,1],[1,1],[1,0],[2,0]]
Output: 1.00000
Why:    (1,0), (1,1), (2,1), (2,0) is a unit square; nothing smaller exists.

Input:  points = [[0,3],[1,2],[3,1],[1,3],[2,1]]
Output: 0
Why:    No four of these points form a rectangle.
```

**Constraints:**
- 1 ≤ n ≤ 50; 0 ≤ coordinates ≤ 4·10⁴; points are distinct.

## Hints
<details><summary>Hint 1</summary>
In 0939 the rectangle was axis-aligned, so a diagonal fixed the other two corners. What property of the diagonals holds for any rectangle?
</details>
<details><summary>Hint 2</summary>
The two diagonals bisect each other (same midpoint) and have the same length. How can you find pairs of point-pairs that satisfy both?
</details>
<details><summary>Hint 3</summary>
Bucket every pair by (x1 + x2, y1 + y2, squared length). For two pairs (p1, p2) and (p3, p4) in one bucket, area = |p1 − p3| · |p1 − p4|.
</details>

## Clarifying Questions
- Can the rectangle be rotated? (Yes, any orientation.)
- What if there's no rectangle? (Return 0.)
- Precision? (10⁻⁵, so floating-point sqrt is fine; keep the bucket keys in integers.)

## Example Walkthrough
Example 1. Pair (1,2)–(1,0): midpoint·2 = (2,2), length² = 4. Pair (2,1)–(0,1): midpoint·2 = (2,2), length² = 4. Same bucket → rectangle. Sides: |(1,2) − (2,1)| = √2 and |(1,2) − (0,1)| = √2 → area 2.

## Approaches

### 1. Fix a Corner and a Right Angle: O(n³) time, O(n) space
For each corner p and each pair (q, r) of other points with (q − p) · (r − p) = 0, the fourth corner is q + r − p; if it's in the point set, area = |q − p| · |r − p|. Simple and fast enough for n ≤ 50.

### 2. Diagonal Grouping ⭐ Go-to: O(n² + Σ bucket²) time, O(n²) space
Bucket all pairs by (doubled midpoint, squared length); every two pairs in a bucket form a rectangle.
**Why it's the go-to:** it's the natural extension of 0939's "diagonal" idea, keeps all keys integral, and avoids the cubic loop. Buckets stay small, since pairs with the same midpoint and length lie on one circle.

## Dry Run (Approach 2)
points = [[0,0],[0,1],[1,0],[1,1],[3,3]].

| pair | 2·midpoint | length² | bucket |
|------|------------|---------|--------|
| (0,0)–(1,1) | (1,1) | 2 | A |
| (0,1)–(1,0) | (1,1) | 2 | A |
| (0,0)–(3,3) | (3,3) | 18 | B |
| others | ... | ... | singletons |

Bucket A has two pairs: sides |(0,0) − (0,1)| = 1 and |(0,0) − (1,0)| = 1 → area **1.00000**.

## Edge Case Check
- Fewer than 4 points → 0. ✅
- Axis-aligned rectangle → also found (it's a special case). ✅
- Collinear points with a shared midpoint and length → impossible for distinct pairs on one line: they'd be the same pair. ✅

## ⚠️ Pitfalls
- **Keying on floating midpoints:** use the doubled midpoint (x1 + x2, y1 + y2) and the squared length, all integers.
- **C++ overflow:** squared length can reach 3.2·10⁹; use `long long`.
- **Returning infinity:** print 0 when no rectangle was found.

## 🎯 What the Interviewer Wants
- The diagonal property (shared midpoint, equal length) as the rectangle test.
- Integer hashing to avoid floating-point keys; awareness of the simpler O(n³) corner method for small n.

## Follow-ups
- **Axis-aligned only:** [LC 0939 Minimum Area Rectangle](../20-0939-minimum-area-rectangle/)
- **Count axis-aligned squares with a query point:** [LC 2013 Detect Squares](../19-2013-detect-squares/)
- **Geometry with hashed slopes:** [LC 0149 Max Points on a Line](../23-0149-max-points-on-a-line/)
