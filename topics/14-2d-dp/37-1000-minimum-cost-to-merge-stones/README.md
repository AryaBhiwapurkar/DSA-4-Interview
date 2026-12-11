---
number: 1000
title: Minimum Cost to Merge Stones
difficulty: Hard
topic: 2-D Dynamic Programming
pattern: Interval DP over (i, j), splits stepping by k − 1, add the range sum when it collapses to one pile
link: https://leetcode.com/problems/minimum-cost-to-merge-stones/
lists: [Interview Extras]
followup_of: ["0312 Burst Balloons"]
related: ["0312 Burst Balloons", "1547 Minimum Cost to Cut a Stick", "1039 Minimum Score Triangulation of Polygon"]
---

# 1000. Minimum Cost to Merge Stones

## ⚡ 30-Second Summary
**Pattern:** Interval DP with a pile-count constraint
**Key insight:** Each merge turns k piles into 1, so the pile count drops by k − 1. One final pile is only possible if `(n − 1) % (k − 1) == 0`; otherwise return −1. Let `dp[i][j]` = min cost to merge `stones[i..j]` as far as possible. Split at `mid` stepping by k − 1, so the left part always collapses to exactly one pile. Whenever `(j − i) % (k − 1) == 0`, the range ends as one pile, which costs one more merge of `sum(i..j)`.
**Go-to:** 2-D interval DP, O(n³ / k) time, O(n²) space

## Problem
Stones sit in a row of piles. A move merges exactly k **consecutive** piles into one, costing their total. Return the minimum total cost to end with a single pile, or −1 if that's impossible. [LeetCode](https://leetcode.com/problems/minimum-cost-to-merge-stones/)

**Examples:**
```
Input:  stones = [3,2,4,1], k = 2
Output: 20
Why:    Merge 3+2 (5) and 4+1 (5), then 5+5 (10): 5 + 5 + 10 = 20.

Input:  stones = [3,2,4,1], k = 3
Output: -1
Why:    4 piles drop by 2 per merge: 4 → 2, never 1.

Input:  stones = [3,5,1,2,6], k = 3
Output: 25
Why:    Merge 5+1+2 (8) first, then 3+8+6 (17): 8 + 17 = 25.
```

**Constraints:**
- 1 ≤ n ≤ 30; 2 ≤ k ≤ 30; stones[i] ≤ 100.

## Hints
<details><summary>Hint 1</summary>
How many piles disappear per merge? When can you end with exactly one pile?
</details>
<details><summary>Hint 2</summary>
The last merge combines k piles; each came from a contiguous block. So think in intervals. What state is needed beyond (i, j)?
</details>
<details><summary>Hint 3</summary>
dp[i][j] = min cost to reduce i..j as far as possible. Try splits mid = i, i + k − 1, i + 2(k − 1), ... so the left part is one pile; when (j − i) is a multiple of k − 1, add sum(i..j) for the final merge of that range.
</details>

## Clarifying Questions
- Must the merged piles be consecutive? (Yes, that's what makes it interval DP rather than Huffman.)
- n = 1? (Already one pile: cost 0.)
- Can the answer overflow int? (No: at most about 30 · 30 · 100.)

## Example Walkthrough
Example 3, k = 3: (5 − 1) % 2 == 0, so it's possible. The best plan merges the middle block [5,1,2] first (cost 8), giving [3,8,6], then merges everything (cost 17). Merging [3,5,1] first costs 9 + 17 = 26, which is worse.

## Approaches

### 1. 3-D Memo on (i, j, piles): O(n³ · k) time, O(n² · k) space
`f(i, j, p)` = min cost to turn i..j into exactly p piles. For p > 1, split off a left part that becomes 1 pile: `min f(i, mid, 1) + f(mid + 1, j, p − 1)`. For p = 1: `f(i, j, k) + sum(i..j)`. It's the most direct state, and easy to reason about.

### 2. 2-D Interval DP ⭐ Go-to: O(n³ / k) time, O(n²) space
Drop the pile count: the length of i..j already fixes how many piles it reduces to (`(len − 1) % (k − 1) + 1`). Split only at mid stepping by k − 1, and add the range sum when the range reduces to one pile.
**Why it's the go-to:** same reasoning as approach 1 with one dimension removed. Short to code once the "step by k − 1" idea is clear.

## Dry Run (Approach 2)
stones = [3,2,4,1], k = 2, prefix sums [0,3,5,9,10]. With k = 2 every range collapses to one pile, so the sum is always added.

| range | best split | split cost | + sum | dp |
|-------|------------|-----------:|------:|---:|
| [0,1] | 0 \| 1 | 0 | 5 | 5 |
| [1,2] | 1 \| 2 | 0 | 6 | 6 |
| [2,3] | 2 \| 3 | 0 | 5 | 5 |
| [0,2] | [0,1] \| 2 | 5 | 9 | 14 |
| [1,3] | 1 \| [2,3] | 5 | 7 | 12 |
| [0,3] | [0,1] \| [2,3] | 10 | 10 | **20** |

## Edge Case Check
- n = 1 → 0 (no merge needed). ✅
- (n − 1) % (k − 1) ≠ 0 → −1 before any DP. ✅
- k = n → one merge of everything: total sum. ✅

## ⚠️ Pitfalls
- **Treating it as Huffman (always merge the smallest):** piles must be consecutive, so greedy fails.
- **Splitting at every mid:** the left part must be able to become exactly one pile; step mid by k − 1.
- **Adding the sum on every range:** only when `(j − i) % (k − 1) == 0`; otherwise the range is left as several piles.
- **C++ `INT_MAX + x` overflow** when combining "impossible" states in the 3-D version: check before adding.

## 🎯 What the Interviewer Wants
- The feasibility check `(n − 1) % (k − 1) == 0` up front.
- Recognising interval DP, defining the state precisely, and handling the pile count (3-D, then reduced to 2-D).

## Follow-ups
- **Interval DP, last item chosen:** [LC 0312 Burst Balloons](../34-0312-burst-balloons/)
- **Interval DP over sorted cut points:** [LC 1547 Minimum Cost to Cut a Stick](../35-1547-minimum-cost-to-cut-a-stick/)
- **Interval DP with a split vertex:** [LC 1039 Minimum Score Triangulation of Polygon](../19-1039-minimum-score-triangulation-of-polygon/)
