---
number: 473
title: Matchsticks to Square
difficulty: Medium
topic: Backtracking
pattern: Fill 4 equal buckets, sorted descending, prune overflow and symmetry
link: https://leetcode.com/problems/matchsticks-to-square/
lists: [Interview Extras]
followup_of: ["0698 Partition to K Equal Sum Subsets"]
related: ["0698 Partition to K Equal Sum Subsets", "2305 Fair Distribution of Cookies", "0416 Partition Equal Subset Sum"]
---

# 0473. Matchsticks to Square

## ⚡ 30-Second Summary
**Pattern:** Backtracking into k = 4 buckets of a fixed target size
**Key insight:** The total must split into 4 sides of `sum / 4`. Place sticks one by one into a side that still has room. Two prunes make it fast: sort sticks **descending** (big sticks fail early), and if a stick fails in a side, skip every other side with the **same current length** (they are interchangeable, including all empty sides).
**Go-to:** Bucket backtracking, O(4ⁿ) worst case but tiny in practice, O(n) space

## Problem
Each matchstick has a length. Using every stick exactly once without breaking any, can you form a square? [LeetCode](https://leetcode.com/problems/matchsticks-to-square/)

**Examples:**
```
Input:  matchsticks = [1,1,2,2,2]
Output: true
Why:    Sides 2, 2, 2 and 1+1, each of length 2.

Input:  matchsticks = [3,3,3,3,4]
Output: false
Why:    The total is 16, so each side would be 4, but three of the 3s can't reach 4 with what's left.
```

**Constraints:**
- 1 ≤ n ≤ 15; lengths up to 10⁸ (sum fits in 32 bits only just; use 64-bit in C++ to be safe).

## Hints
<details><summary>Hint 1</summary>
What must each side's length be? When is the answer immediately false?
</details>
<details><summary>Hint 2</summary>
Treat it as 4 buckets of capacity sum/4 and try each stick in each bucket. Which orderings of sticks make failures show up early?
</details>
<details><summary>Hint 3</summary>
Sort descending; reject if the longest stick exceeds the side. When a stick doesn't work in a bucket, don't try another bucket with the same current fill, since it's the same situation.
</details>

## Clarifying Questions
- Must every stick be used? (Yes, exactly once.)
- Can sticks be broken? (No.)
- Fewer than 4 sticks? (Then it's impossible.)

## Example Walkthrough
[3,3,3,3,4]: total 16, side 4. Sorted: 4,3,3,3,3. The 4 fills side 1. Each 3 then goes to its own side (2, 3, 4), and the last 3 fits nowhere (every side is at 3 or 4). False.

## Approaches

### 1. Bitmask DP over Used Sticks: O(n · 2ⁿ) time, O(2ⁿ) space
`fill[mask]` = length of the current (partly built) side after using the sticks in `mask`, or −1 if unreachable. Add stick i to mask if `fill + len[i] ≤ side`; the new fill is `(fill + len[i]) % side`. Answer: `fill[all] == 0`.

### 2. Bucket Backtracking ⭐ Go-to: O(4ⁿ) worst, fast with pruning; O(n) space
Recursive placement with descending sort, overflow check and equal-fill skipping.
**Why it's the go-to:** short, intuitive, and the pruning makes it instant for n ≤ 15. The DP is the safe answer if asked for a guaranteed bound.

## Dry Run (Approach 2)
[1,1,2,2,2], side 2, sorted 2,2,2,1,1.

| stick | sides before | placed in | sides after |
|-------|--------------|-----------|-------------|
| 2 | [0,0,0,0] | side 1 | [2,0,0,0] |
| 2 | [2,0,0,0] | side 2 (side 1 full) | [2,2,0,0] |
| 2 | [2,2,0,0] | side 3 | [2,2,2,0] |
| 1 | [2,2,2,0] | side 4 | [2,2,2,1] |
| 1 | [2,2,2,1] | side 4 | [2,2,2,2] → **true** |

## Edge Case Check
- Sum not divisible by 4 → false immediately. ✅
- Longest stick > side → false immediately. ✅
- n < 4 → false (sum check usually catches it; guard anyway). ✅

## ⚠️ Pitfalls
- **No descending sort:** small sticks first explores a huge tree before failing.
- **Missing the equal-fill skip:** trying all 4 empty sides for the first stick multiplies the work by 4! for nothing.
- **C++ overflow:** 15 sticks of 10⁸ sum to 1.5·10⁹, close to INT_MAX; use `long long` for the total.

## 🎯 What the Interviewer Wants
- Reducing to "k equal buckets" and the early-reject checks.
- Pruning by sort order and symmetry, and knowing the bitmask DP alternative.

## Follow-ups
- **General k buckets:** [LC 0698 Partition to K Equal Sum Subsets](../17-0698-partition-to-k-equal-sum-subsets/)
- **Minimise the largest bucket instead:** [LC 2305 Fair Distribution of Cookies](../15-2305-fair-distribution-of-cookies/)
- **Two buckets (subset sum DP):** [LC 0416 Partition Equal Subset Sum](../../13-1d-dp/11-0416-partition-equal-subset-sum/)
