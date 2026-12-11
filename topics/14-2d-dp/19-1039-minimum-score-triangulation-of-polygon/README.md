---
number: 1039
title: Minimum Score Triangulation of Polygon
difficulty: Medium
topic: 2-D Dynamic Programming
pattern: Interval DP: pick the apex triangle on edge (i, j)
link: https://leetcode.com/problems/minimum-score-triangulation-of-polygon/
lists: [Interview Extras]
followup_of: []
related: ["0312 Burst Balloons", "1547 Minimum Cost to Cut a Stick", "0664 Strange Printer"]
---

# 1039. Minimum Score Triangulation of Polygon

## ⚡ 30-Second Summary
**Pattern:** Interval DP over polygon vertices
**Key insight:** In any triangulation, the edge (i, j) belongs to exactly one triangle (i, k, j) with i < k < j. That triangle splits the polygon into two smaller polygons, i..k and k..j, which are solved independently. So `dp[i][j] = min over k of dp[i][k] + dp[k][j] + v[i]·v[k]·v[j]`, with `dp[i][i+1] = 0`. Answer `dp[0][n−1]`.
**Go-to:** Bottom-up interval DP, O(n³) time, O(n²) space

## Problem
A convex polygon's vertices have integer values, listed clockwise. Split it into n − 2 triangles; each triangle scores the product of its three vertex values. Return the minimum total score. [LeetCode](https://leetcode.com/problems/minimum-score-triangulation-of-polygon/)

**Examples:**
```
Input:  values = [1,2,3]
Output: 6
Why:    Already a triangle: 1·2·3.

Input:  values = [3,7,4,5]
Output: 144
Why:    Cutting along 3–4 gives 3·7·4 + 3·4·5 = 84 + 60 = 144; the other diagonal gives 245.

Input:  values = [1,3,1,4,1,5]
Output: 13
Why:    Join the three 1-valued vertices (1·1·1), then cut off the 3, 4 and 5: 1 + 3 + 4 + 5 = 13.
```

**Constraints:**
- 3 ≤ n ≤ 50; values ≤ 100 (a triangle's product ≤ 10⁶, totals fit in int).

## Hints
<details><summary>Hint 1</summary>
Pick one fixed edge of the polygon, say (0, n−1). How many triangles contain it?
</details>
<details><summary>Hint 2</summary>
Exactly one, with a third vertex k between them. Removing that triangle leaves two independent sub-polygons. What are their vertex ranges?
</details>
<details><summary>Hint 3</summary>
dp[i][j] = best score for vertices i..j. Base dp[i][i+1] = 0. dp[i][j] = min over i<k<j of dp[i][k] + dp[k][j] + v[i]v[k]v[j]. Fill by increasing length.
</details>

## Clarifying Questions
- Is the polygon convex, with vertices in order? (Yes, so any diagonal is valid.)
- Can values be 0 or negative? (No, 1 to 100.)
- Return the score or the triangulation? (The score.)

## Example Walkthrough
[3,7,4,5], edge (0,3): k = 1 → triangle 3·7·5 = 105 plus polygon 1..3 (7·4·5 = 140) = 245. k = 2 → triangle 3·4·5 = 60 plus polygon 0..2 (3·7·4 = 84) = 144. Minimum 144.

## Approaches

### 1. Plain Recursion: Catalan-many triangulations, O(n · Cₙ) time, O(n) space
`solve(i, j)` tries every k with no memo. Exponential; fine only for tiny polygons.

### 2. Interval DP ⭐ Go-to: O(n³) time, O(n²) space
Same recurrence, filled by interval length (or memoised top-down).
**Why it's the go-to:** the textbook interval DP; the same shape as Burst Balloons and cutting a stick.

## Dry Run (Approach 2)
values = [1,3,1,4], dp[i][j] for gap ≥ 2.

| (i, j) | k options | best |
|--------|-----------|------|
| (0,2) | k=1: 1·3·1 = 3 | 3 |
| (1,3) | k=2: 3·1·4 = 12 | 12 |
| (0,3) | k=1: 0 + dp[1][3] 12 + 1·3·4 = 24; k=2: dp[0][2] 3 + 0 + 1·1·4 = 7 | **7** |

## Edge Case Check
- n = 3 → the one triangle. ✅
- All values equal v → (n − 2) · v³. ✅
- Large values (100) → 48 · 10⁶ fits in a 32-bit int. ✅

## ⚠️ Pitfalls
- **Filling in the wrong order:** dp[i][j] needs shorter intervals, so iterate by length (or i from high to low).
- **Base case:** two adjacent vertices (j = i + 1) form no triangle: score 0, not infinity.
- **Using k = i or k = j:** the apex must be strictly between.

## 🎯 What the Interviewer Wants
- Finding the "one triangle on a fixed edge" split that makes subproblems independent.
- A clean interval DP fill order and complexity.

## Follow-ups
- **Choose the last balloon in an interval:** [LC 0312 Burst Balloons](../34-0312-burst-balloons/)
- **Choose the first cut in an interval:** [LC 1547 Minimum Cost to Cut a Stick](../35-1547-minimum-cost-to-cut-a-stick/)
- **Merging adjacent piles with a cost:** [LC 1000 Minimum Cost to Merge Stones](../37-1000-minimum-cost-to-merge-stones/)
