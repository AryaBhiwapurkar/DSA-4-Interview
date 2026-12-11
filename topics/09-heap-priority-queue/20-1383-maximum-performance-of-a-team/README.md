---
number: 1383
title: Maximum Performance of a Team
difficulty: Hard
topic: Heap / Priority Queue
pattern: Sort by efficiency descending, min-heap keeps the k fastest
link: https://leetcode.com/problems/maximum-performance-of-a-team/
lists: [Interview Extras]
followup_of: ["2542 Maximum Subsequence Score"]
related: ["2542 Maximum Subsequence Score", "0857 Minimum Cost to Hire K Workers", "0502 IPO"]
---

# 1383. Maximum Performance of a Team

## ⚡ 30-Second Summary
**Pattern:** Fix the minimum, heap the sum (2542 with "at most k")
**Key insight:** Performance = `sum(speeds) · min(efficiency)`. Process engineers by efficiency **descending**: when engineer i joins, the team's min efficiency is efficiency[i], because everyone before is at least as efficient. The best team with that minimum takes the fastest ≤ k engineers seen so far, so keep a size-k min-heap of speeds with a running sum and evaluate after **every** push (smaller teams count too). Take the max **before** applying the mod.
**Go-to:** Sort + min-heap, O(n log n) time, O(n) space

## Problem
There are n engineers, each with a speed and an efficiency. Choose **at most** k of them; the team's performance is the sum of their speeds times the minimum efficiency among them. Return the maximum performance modulo 10⁹ + 7. [LeetCode](https://leetcode.com/problems/maximum-performance-of-a-team/)

**Examples:**
```
Input:  n = 6, speed = [2,10,3,1,5,8], efficiency = [5,4,3,9,7,2], k = 2
Output: 60
Why:    Engineers 1 and 4: (10 + 5) · min(4, 7) = 60.

Input:  n = 6, speed = [2,10,3,1,5,8], efficiency = [5,4,3,9,7,2], k = 3
Output: 68
Why:    Engineers 0, 1, 4: (2 + 10 + 5) · min(5, 4, 7) = 68.

Input:  n = 6, speed = [2,10,3,1,5,8], efficiency = [5,4,3,9,7,2], k = 4
Output: 72
Why:    Engineers 0, 1, 3, 4: (2 + 10 + 1 + 5) · min(5, 4, 9, 7) = 18 · 4 = 72.
```

**Constraints:**
- 1 ≤ k ≤ n ≤ 10⁵; speed ≤ 10⁵, efficiency ≤ 10⁸ (the product needs 64 bits).

## Hints
<details><summary>Hint 1</summary>
The min efficiency is set by a single engineer. What if you tried each engineer as "the least efficient member"?
</details>
<details><summary>Hint 2</summary>
If engineer i is the least efficient, the others must be at least as efficient. Sorting by efficiency descending makes them exactly the engineers seen so far. Which of them should you take?
</details>
<details><summary>Hint 3</summary>
The k fastest (at most k). Keep a min-heap of speeds capped at k and its sum; after each push, candidate = sum · efficiency[i]. Mod only at the end.
</details>

## Clarifying Questions
- At most k or exactly k? (At most k; a 1-person team is allowed.)
- Is the mod applied to the max, or do we maximise the modded value? (Maximise the real value, then mod.)
- Ties in efficiency? (Fine in any order.)

## Example Walkthrough
Example 3 (k = 4), by efficiency descending: (9, s1), (7, s5), (5, s2), (4, s10), (3, s3), (2, s8).
Running heap sums give 1·9, 6·7, 8·5, **18·4 = 72**, then 20·3 = 60 (after evicting speed 1), then 26·2 = 52. Max is 72.

## Approaches

### 1. Try Every Team: O(2ⁿ · n) time, O(n) space
Enumerate all subsets of size ≤ k. Only for tiny n.

### 2. Sort by Efficiency + Min-heap of Speeds ⭐ Go-to: O(n log n) time, O(n) space
As above.
**Why it's the go-to:** the same template as 2542 and 0857: sort by the "min" factor, heap the "sum" factor.

## Dry Run (Approach 2)
Example 1, k = 2.

| (eff, speed) | heap after cap | sum | candidate | best |
|--------------|----------------|-----|-----------|------|
| (9, 1) | {1} | 1 | 9 | 9 |
| (7, 5) | {1, 5} | 6 | 42 | 42 |
| (5, 2) | {2, 5} (evict 1) | 7 | 35 | 42 |
| (4, 10) | {5, 10} (evict 2) | 15 | **60** | 60 |
| (3, 3) | {5, 10} (evict 3) | 15 | 45 | 60 |
| (2, 8) | {8, 10} (evict 5) | 18 | 36 | 60 |

## Edge Case Check
- k = 1 → max of speed[i] · efficiency[i]. ✅
- k = n → still evaluates every prefix, so dropping slow engineers is considered. ✅
- Huge values → 10¹⁰ · 10⁸ = 10¹⁸ fits in `long long`. ✅

## ⚠️ Pitfalls
- **Applying the mod inside the max:** a modded big value can look smaller than a small one. Keep the real max, mod once.
- **Only evaluating full teams:** with "at most k", every heap size from 1 to k counts (unlike 2542).
- **C++ overflow:** `sum * eff` must be computed in `long long`.
- **Max-heap of speeds:** you evict the slowest, so it's a min-heap.

## 🎯 What the Interviewer Wants
- Recognising sum × min and fixing the min by sorting.
- The size-k min-heap with a running sum, and handling the mod correctly.

## Follow-ups
- **Exactly k picks:** [LC 2542 Maximum Subsequence Score](../14-2542-maximum-subsequence-score/)
- **Ratio version (hire at min cost):** [LC 0857 Minimum Cost to Hire K Workers](../19-0857-minimum-cost-to-hire-k-workers/)
- **Sort + heap greedy for capital:** [LC 0502 IPO](../18-0502-ipo/)
