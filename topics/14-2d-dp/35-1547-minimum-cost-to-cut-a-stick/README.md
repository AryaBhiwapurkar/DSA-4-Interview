---
number: 1547
title: Minimum Cost to Cut a Stick
difficulty: Hard
topic: 2-D Dynamic Programming
pattern: Interval DP over sorted cut positions (choose the first cut)
link: https://leetcode.com/problems/minimum-cost-to-cut-a-stick/
lists: [Interview Extras]
followup_of: []
related: ["0312 Burst Balloons", "1039 Minimum Score Triangulation of Polygon", "1000 Minimum Cost to Merge Stones"]
---

# 1547. Minimum Cost to Cut a Stick

## ⚡ 30-Second Summary
**Pattern:** Interval DP on the cut array, padded with the two stick ends
**Key insight:** Sort the cuts and add 0 and n as sentinels: `c = [0, sorted cuts…, n]`. A piece between `c[i]` and `c[j]` costs its length `c[j] − c[i]` for the **first** cut made inside it, at some `c[k]`. After that, the two halves are independent. So `dp[i][j] = c[j] − c[i] + min over i<k<j of dp[i][k] + dp[k][j]`, and `dp[i][i+1] = 0` (no cut inside). The DP is indexed by cuts (m ≤ 100), not by stick length (n ≤ 10⁶).
**Go-to:** Interval DP, O(m³) time, O(m²) space

## Problem
A wooden stick of length n must be cut at the given positions, in any order. Each cut costs the current length of the piece being cut. Return the minimum total cost. [LeetCode](https://leetcode.com/problems/minimum-cost-to-cut-a-stick/)

**Examples:**
```
Input:  n = 7, cuts = [1,3,4,5]
Output: 16
Why:    Cut at 3 (7), then 5 on the right piece (4), then 1 (3) and 4 (2): 7 + 4 + 3 + 2 = 16.

Input:  n = 9, cuts = [5,6,1,4,2]
Output: 22
Why:    Cutting in the given order costs 25; the best order (e.g. 4, 6, 2, 1, 5) costs 22.
```

**Constraints:**
- 2 ≤ n ≤ 10⁶; 1 ≤ cuts.length ≤ min(n − 1, 100); distinct positions strictly inside the stick.

## Hints
<details><summary>Hint 1</summary>
The order of cuts matters. Once the first cut in a piece is made, are the two sides related?
</details>
<details><summary>Hint 2</summary>
No, they're independent subproblems. Define a state by which two cut positions bound the current piece. Why sort the cuts and add 0 and n?
</details>
<details><summary>Hint 3</summary>
c = [0] + sorted(cuts) + [n]. dp[i][j] = 0 if j = i + 1, else c[j] − c[i] + min over i<k<j of dp[i][k] + dp[k][j]. Fill by increasing j − i; answer dp[0][m+1].
</details>

## Clarifying Questions
- Can the cuts be done in any order? (Yes.)
- Are cut positions distinct and strictly inside? (Yes.)
- Is n huge? (Up to 10⁶: index the DP by cuts, not positions.)

## Example Walkthrough
n = 7, c = [0,1,3,4,5,7]. For the whole stick (0..7), trying first cut 3: cost 7 + best(0..3) + best(3..7). best(0..3) has one cut (1): 3. best(3..7) has cuts 4 and 5: cut 5 first (4) then 4 (2) = 6, or 4 first (4) then 5 (3) = 7, so 6. Total 7 + 3 + 6 = 16, which is the minimum.

## Approaches

### 1. Plain Recursion on (left end, right end): exponential time, O(m) space
Try every cut strictly inside the current piece as the first one, recursing on both halves, with no memo.

### 2. Interval DP on Sorted Cuts ⭐ Go-to: O(m³) time, O(m²) space
Index pieces by positions in the padded, sorted cut array.
**Why it's the go-to:** same shape as Burst Balloons; the sentinel padding makes the base case trivial.

## Dry Run (Approach 2)
n = 7, c = [0,1,3,4,5,7] (indices 0..5).

| interval (i, j) | pieces c[i]..c[j] | options | dp |
|-----------------|-------------------|---------|-----|
| (0,2) | 0..3 | k=1: 3 | 3 |
| (2,4) | 3..5 | k=3: 2 | 2 |
| (3,5) | 4..7 | k=4: 3 | 3 |
| (2,5) | 3..7 | k=3: 4 + 0 + dp(3,5) 3 = 7; k=4: 4 + dp(2,4) 2 + 0 = 6 | 6 |
| (0,5) | 0..7 | … k=2: 7 + dp(0,2) 3 + dp(2,5) 6 = 16 (best) | **16** |

## Edge Case Check
- One cut → n. ✅
- Cuts at every integer → still O(m³) with m ≤ 100. ✅
- Cuts given unsorted → sort first. ✅

## ⚠️ Pitfalls
- **DP over positions 0..n:** n up to 10⁶ makes an n² table impossible; index by cuts.
- **Forgetting to sort** the cuts before building intervals.
- **Charging c[j] − c[i] when there's no cut inside:** dp[i][i+1] must be 0.

## 🎯 What the Interviewer Wants
- Reframing "order of operations" as "which cut is first in this interval".
- The sentinel trick and indexing by cuts, with O(m³).

## Follow-ups
- **Pick the last balloon instead of the first cut:** [LC 0312 Burst Balloons](../34-0312-burst-balloons/)
- **Interval DP on a polygon:** [LC 1039 Minimum Score Triangulation of Polygon](../19-1039-minimum-score-triangulation-of-polygon/)
- **Merge k piles at a time:** [LC 1000 Minimum Cost to Merge Stones](../37-1000-minimum-cost-to-merge-stones/)
