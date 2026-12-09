---
number: 352
title: Data Stream as Disjoint Intervals
difficulty: Hard
topic: Intervals
pattern: Sorted map of intervals; merge with the left and right neighbour on insert
link: https://leetcode.com/problems/data-stream-as-disjoint-intervals/
lists: [Interview Extras]
followup_of: ["0228 Summary Ranges"]
related: ["0228 Summary Ranges", "0057 Insert Interval", "0715 Range Module"]
---

# 0352. Data Stream as Disjoint Intervals

## ⚡ 30-Second Summary
**Pattern:** Ordered map start → end, kept merged on every insert
**Key insight:** A new value v touches at most two intervals: the one starting at or before v (its **left neighbour**) and the one starting at v + 1 (its **right neighbour**). If the left one already contains v, do nothing. Otherwise glue v onto the left one if it ends at v − 1, onto the right one if it starts at v + 1, or both (they merge into one), or neither (new [v, v]).
**Go-to:** Sorted map with neighbour merge, O(log k) add, O(k) get, O(k) space

## Problem
Numbers arrive one at a time. Support `addNum(value)` and `getIntervals()`, which returns the numbers seen so far summarised as a sorted list of disjoint intervals of consecutive integers. [LeetCode](https://leetcode.com/problems/data-stream-as-disjoint-intervals/)

**Examples:**
```
Input:  ["SummaryRanges","addNum","getIntervals","addNum","getIntervals","addNum","getIntervals","addNum","getIntervals","addNum","getIntervals"]
        [[],[1],[],[3],[],[7],[],[2],[],[6],[]]
Output: [null,null,[[1,1]],null,[[1,1],[3,3]],null,[[1,1],[3,3],[7,7]],null,[[1,3],[7,7]],null,[[1,3],[6,7]]]
Why:    2 bridges [1,1] and [3,3] into [1,3]; 6 extends [7,7] to the left.
```

**Constraints:**
- 0 ≤ value ≤ 10⁴; up to 3·10⁴ calls. Follow-up: many merges and few distinct intervals.

## Hints
<details><summary>Hint 1</summary>
Simplest version: store all values in a sorted set and build intervals on every get. When does that get too slow?
</details>
<details><summary>Hint 2</summary>
When gets are frequent. Keep the intervals themselves instead. Which existing intervals can a new value affect?
</details>
<details><summary>Hint 3</summary>
Only the interval with the greatest start ≤ v and the interval starting at v + 1. Use a sorted map: skip if covered, merge left if its end is v − 1, merge right if a start equals v + 1, else insert [v, v].
</details>

## Clarifying Questions
- Duplicates? (Yes, ignore them.)
- Which call is frequent, add or get? (Shapes the trade-off; the follow-up says many merges.)
- Value range? (0 to 10⁴.)

## Example Walkthrough
State {1:1, 3:3, 7:7}. addNum(2): left neighbour [1,1] ends at 1 = v − 1 → merge left; right neighbour starts at 3 = v + 1 → merge right too → {1:3, 7:7}. addNum(6): left [1,3] ends at 3 (not 5), right [7,7] starts at 7 = v + 1 → {1:3, 6:7}.

## Approaches

### 1. Sorted Set of Values, Build on Get: O(log n) add, O(n) get, O(n) space
Insert into a set; on get, scan the values and cut a new interval whenever there's a gap.

### 2. Sorted Map with Neighbour Merge ⭐ Go-to: O(log k) add, O(k) get, O(k) space
k = number of intervals (≤ n).
**Why it's the go-to:** answers the follow-up (k ≪ n) and keeps get cheap.

## Dry Run (Approach 2)
State {1:3, 6:7}. addNum(5), then addNum(4).

| v | left neighbour | covers v? | left end == v−1? | right start == v+1? | state after |
|---|----------------|-----------|------------------|---------------------|-------------|
| 5 | [1,3] | no | no (3) | yes ([6,7]) | {1:3, 5:7} |
| 4 | [1,3] | no | yes | yes ([5,7]) | {1:7} |

## Edge Case Check
- Duplicate value inside an interval → no change. ✅
- Value 0 (no left neighbour) → only right merge possible. ✅
- Value that bridges two intervals → both merge into one. ✅

## ⚠️ Pitfalls
- **Forgetting the "already covered" check:** v inside [s, e] with e > v must be a no-op.
- **Merging both sides:** remove the right interval after extending the left one, or you keep an overlapping duplicate.
- **C++ `prev(upper_bound(v))` on `begin()`:** check before stepping back.

## 🎯 What the Interviewer Wants
- An ordered structure keyed by interval start and correct neighbour cases.
- Discussing the add-vs-get trade-off from the follow-up.

## Follow-ups
- **Static version of the same summary:** [LC 0228 Summary Ranges](../01-0228-summary-ranges/)
- **Insert a whole interval:** [LC 0057 Insert Interval](../04-0057-insert-interval/)
- **Add / remove / query ranges:** [LC 0715 Range Module](../../20-advanced-data-structures/05-0715-range-module/)
