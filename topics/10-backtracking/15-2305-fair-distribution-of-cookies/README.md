---
number: 2305
title: Fair Distribution of Cookies
difficulty: Medium
topic: Backtracking
pattern: Assign each bag to one of k children, prune by best answer and empty-child symmetry
link: https://leetcode.com/problems/fair-distribution-of-cookies/
lists: [Interview Extras]
followup_of: []
related: ["0473 Matchsticks to Square", "0698 Partition to K Equal Sum Subsets", "1011 Capacity To Ship Packages Within D Days"]
---

# 2305. Fair Distribution of Cookies

## ⚡ 30-Second Summary
**Pattern:** Backtracking into k buckets, minimising the largest bucket
**Key insight:** With at most 8 bags, try giving each bag to each child (k⁸ ≤ 6.7 million leaves at worst). Two prunes keep it tiny: stop a branch as soon as some child already has ≥ the best answer found, and only ever hand a bag to the **first** empty child (all empty children are interchangeable).
**Go-to:** Backtracking with pruning, O(kⁿ) worst, O(k + n) space

## Problem
Bags of cookies must each go, whole, to one of k children. The unfairness of a distribution is the largest total any child gets. Return the minimum possible unfairness. [LeetCode](https://leetcode.com/problems/fair-distribution-of-cookies/)

**Examples:**
```
Input:  cookies = [8,15,10,20,8], k = 2
Output: 31
Why:    One child gets 8+15+8 = 31, the other 10+20 = 30; no split does better.

Input:  cookies = [6,1,3,2,2,4,1,2], k = 3
Output: 7
Why:    The total 21 splits perfectly into three children of 7 each.
```

**Constraints:**
- 2 ≤ n ≤ 8; 2 ≤ k ≤ n; each bag ≤ 10⁵.

## Hints
<details><summary>Hint 1</summary>
n is at most 8. How many ways are there to assign bags to children?
</details>
<details><summary>Hint 2</summary>
Backtrack bag by bag, tracking each child's total. When can you abandon a branch early?
</details>
<details><summary>Hint 3</summary>
Abandon when a child's total reaches the best answer so far. Giving the current bag to two different empty children leads to identical subtrees, so try only one empty child.
</details>

## Clarifying Questions
- Can a bag be split? (No.)
- Can a child get nothing? (Yes, but with k ≤ n an optimal answer never needs that.)
- Is binary search on the answer possible? (Yes, with this backtracking as the feasibility check, but it's not needed for n ≤ 8.)

## Example Walkthrough
Example 1: once a branch finds 31, any branch where a child already holds ≥ 31 (e.g. 8+15+10 = 33) is cut immediately, so only a handful of the 2⁵ = 32 assignments are explored fully.

## Approaches

### 1. Bitmask DP over Subsets: O(k · 3ⁿ) time, O(2ⁿ) space
`sum[mask]` = total of the bags in mask. `dp[j][mask]` = best unfairness giving exactly the bags in mask to j children = min over submasks s of max(dp[j−1][mask ^ s], sum[s]). Answer dp[k][all].

### 2. Backtracking with Pruning ⭐ Go-to: O(kⁿ) worst, O(k + n) space
Assign bag i to each child; prune on the best answer and on duplicate empty children.
**Why it's the go-to:** a few lines, and the pruning makes it instant at n ≤ 8. Submask DP is the follow-up for a guaranteed bound.

## Dry Run (Approach 2)
cookies = [3,2,1], k = 2.

| step | assignment | children | best |
|------|------------|----------|------|
| 1 | 3→A, 2→A, 1→A | [6, 0] | 6 |
| 2 | 3→A, 2→A, 1→B | [5, 1] | 5 |
| 3 | 3→A, 2→B, 1→A | [4, 2] | 4 |
| 4 | 3→A, 2→B, 1→B | [3, 3] | **3** |

Giving bag 3 to B first is skipped: B is empty just like A was, so it's the same subtree mirrored.

## Edge Case Check
- k == n → each child gets one bag; answer = largest bag. ✅
- All bags equal → answer = bag × ceil(n / k). ✅
- One huge bag → the answer is at least that bag. ✅

## ⚠️ Pitfalls
- **No empty-child symmetry prune:** k! duplicate subtrees at the top.
- **Pruning with `>` instead of `≥`:** a branch that can only tie the best is useless; `≥` cuts more.
- **Python mutable default:** don't write `def go(i, kids=[0]*k)`; build the list once outside the recursion.

## 🎯 What the Interviewer Wants
- Recognising the tiny n and choosing exhaustive search.
- Concrete prunes (best-so-far bound, symmetry), plus awareness of the submask DP.

## Follow-ups
- **Equal sides instead of a minimum max:** [LC 0473 Matchsticks to Square](../16-0473-matchsticks-to-square/)
- **k equal subsets:** [LC 0698 Partition to K Equal Sum Subsets](../17-0698-partition-to-k-equal-sum-subsets/)
- **Contiguous pieces, large n (binary search on the answer):** [LC 1011 Capacity To Ship Packages Within D Days](../../05-binary-search/20-1011-capacity-to-ship-packages-within-d-days/)
