---
number: 857
title: Minimum Cost to Hire K Workers
difficulty: Hard
topic: Heap / Priority Queue
pattern: Sort by one key, max-heap to keep the k best of the other
link: https://leetcode.com/problems/minimum-cost-to-hire-k-workers/
lists: [Interview Extras]
followup_of: []
related: ["0502 IPO", "1383 Maximum Performance of a Team", "2542 Maximum Subsequence Score"]
---

# 0857. Minimum Cost to Hire K Workers

## ⚡ 30-Second Summary
**Pattern:** Fix the "captain" by sorting, then pick the best k with a heap
**Key insight:** In a hired group everyone is paid at the same rate per unit of quality. That rate must be at least the highest `wage/quality` ratio in the group, so cost = `maxRatio × sum(quality)`. Sort workers by ratio. Treat each worker in turn as the max-ratio one: all earlier workers are eligible, and you want the k smallest qualities among them. A max-heap of size k maintains that sum as you sweep.
**Go-to:** Sort by ratio + max-heap of qualities, O(n log n) time, O(n) space

## Problem
Hire exactly k workers. Pay must be proportional to quality within the group, and each worker must get at least their minimum wage. Return the minimum total pay. [LeetCode](https://leetcode.com/problems/minimum-cost-to-hire-k-workers/)

**Examples:**
```
Input:  quality = [10,20,5], wage = [70,50,30], k = 2
Output: 105.00000
Why:    Hire workers 0 and 2 at rate 7 per quality (worker 0's ratio): 70 + 35.

Input:  quality = [3,1,10,10,1], wage = [4,8,2,2,7], k = 3
Output: 30.66667
Why:    Hire workers 0, 2 and 3 at worker 0's ratio 4/3: (3 + 10 + 10) × 4/3.
```

**Constraints:**
- 1 ≤ k ≤ n ≤ 10⁴; quality, wage ≤ 10⁴; answers within 10⁻⁵ are accepted.

## Hints
<details><summary>Hint 1</summary>
If the group is fixed, what is the cheapest valid pay rate per unit of quality?
</details>
<details><summary>Hint 2</summary>
The largest wage/quality ratio in the group. So cost = maxRatio × total quality. What if you decide which worker has the max ratio?
</details>
<details><summary>Hint 3</summary>
Sort by ratio. Sweep: push each quality into a max-heap and add it to a running sum; if the heap has more than k, pop the largest. When it has exactly k, the cost is sum × current ratio; take the min.
</details>

## Clarifying Questions
- Exactly k workers? (Yes.)
- Precision? (Within 10⁻⁵; doubles are fine.)
- Must the max-ratio worker be among the k smallest qualities? (No need: if it isn't, that group is costed with a ratio at least as high, so it only overestimates, and the true captain's turn finds the real cost.)

## Example Walkthrough
Example 1: ratios w1 2.5, w2 6, w0 7. Captain w2 (6): group {w1, w2}, sum 25 → 150. Captain w0 (7): candidates 20, 5, 10 → drop 20 → sum 15 → 105. Min 105.

## Approaches

### 1. Try Each Captain: O(n² log n) time, O(n) space
For each worker i, take everyone with ratio ≤ ratio_i, sort their qualities and add the k smallest; cost = ratio_i × sum.

### 2. Sort by Ratio + Max-heap ⭐ Go-to: O(n log n) time, O(n) space
Same idea, but the heap updates the k smallest qualities incrementally.
**Why it's the go-to:** the standard "sort by one key, heap on the other" template (also used in LC 1383 and LC 2542).

## Dry Run (Approach 2)
quality = [3,1,10,10,1], wage = [4,8,2,2,7], k = 3. Sorted by ratio: w2 (0.2, q10), w3 (0.2, q10), w0 (1.33, q3), w4 (7, q1), w1 (8, q1).

| worker | push q | pop | sum | size = k? | cost |
|--------|--------|-----|-----|-----------|------|
| w2 | 10 | – | 10 | no | |
| w3 | 10 | – | 20 | no | |
| w0 | 3 | – | 23 | yes | 23 × 1.333 = **30.667** |
| w4 | 1 | 10 | 14 | yes | 14 × 7 = 98 |
| w1 | 1 | 10 | 5 | yes | 5 × 8 = 40 |

## Edge Case Check
- k = 1 → the minimum wage overall (ratio × own quality = own wage). ✅
- k = n → everyone, at the max ratio. ✅
- Equal ratios → order among them doesn't matter. ✅

## ⚠️ Pitfalls
- **Min-heap instead of max-heap:** you must evict the **largest** quality to keep the sum small.
- **Integer division for the ratio:** `wage / quality` in ints truncates; use double.
- **Recording the cost before the heap has k workers.**

## 🎯 What the Interviewer Wants
- Deriving cost = maxRatio × sum(quality).
- The sort-by-one-key + heap-on-the-other technique.

## Follow-ups
- **Unlock by threshold, pick the best:** [LC 0502 IPO](../18-0502-ipo/)
- **Same template (min efficiency × sum speed):** [LC 1383 Maximum Performance of a Team](../20-1383-maximum-performance-of-a-team/)
- **Same template (min × sum):** [LC 2542 Maximum Subsequence Score](../14-2542-maximum-subsequence-score/)
