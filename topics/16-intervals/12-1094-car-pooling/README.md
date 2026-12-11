---
number: 1094
title: Car Pooling
difficulty: Medium
topic: Intervals
pattern: Difference array / sweep line over pick-up and drop-off events
link: https://leetcode.com/problems/car-pooling/
lists: [Interview Extras]
followup_of: ["0253 Meeting Rooms II"]
related: ["0253 Meeting Rooms II", "0370 Range Addition", "0732 My Calendar III"]
---

# 1094. Car Pooling

## ⚡ 30-Second Summary
**Pattern:** Sweep line / difference array
**Key insight:** Each trip adds `num` passengers at `from` and removes them at `to` (half-open: they get off before new ones get on at the same spot). The load at any point is the prefix sum of these changes. If the running sum ever exceeds capacity, return false. Locations ≤ 1000, so a plain array of deltas works; otherwise sort the events.
**Go-to:** Difference array, O(n + L) time, O(L) space

## Problem
A car drives east only and has a seat capacity. Each trip `[numPassengers, from, to]` picks people up at `from` and drops them at `to`. Return whether all trips can be served without exceeding capacity. [LeetCode](https://leetcode.com/problems/car-pooling/)

**Examples:**
```
Input:  trips = [[2,1,5],[3,3,7]], capacity = 4
Output: false
Why:    Between 3 and 5, 2 + 3 = 5 people are on board.

Input:  trips = [[2,1,5],[3,3,7]], capacity = 5
Output: true
Why:    The peak of 5 fits exactly.
```

**Constraints:**
- 1 ≤ trips.length ≤ 1000; 0 ≤ from < to ≤ 1000; capacity up to 10⁵.

## Hints
<details><summary>Hint 1</summary>
Ignore which trip is which. What changes the number of people in the car?
</details>
<details><summary>Hint 2</summary>
Only pick-ups (+num at from) and drop-offs (−num at to). The load at x is the sum of all changes at positions ≤ x.
</details>
<details><summary>Hint 3</summary>
delta[from] += num, delta[to] −= num; walk the array keeping a running sum; fail if it ever exceeds capacity.
</details>

## Clarifying Questions
- At a location where one trip ends and another starts, who goes first? (Drop-off first, so intervals are half-open [from, to).)
- Location range? (0 to 1000, small enough for an array.)
- Could num be 0? (Constraints say ≥ 1; it wouldn't matter anyway.)

## Example Walkthrough
Example 1: delta[1] = +2, delta[3] = +3, delta[5] = −2, delta[7] = −3. Running sums: 2 at 1, 5 at 3 → exceeds 4 → false.

## Approaches

### 1. Simulate Every Location: O(n · L) time, O(L) space
For each trip, add num to load[x] for every x in [from, to). Check the max.

### 2. Sorted Events: O(n log n) time, O(n) space
Events (pos, +num) and (pos, −num), sorted by position with drop-offs first on ties; sweep the running sum. Use this when locations are large.

### 3. Difference Array ⭐ Go-to: O(n + L) time, O(L) space
**Why it's the go-to:** locations are bounded by 1000, so it's the simplest linear solution; mention approach 2 for unbounded coordinates.

## Dry Run (Approach 3)
trips = [[2,1,5],[3,5,7]], capacity = 3 (drop-off and pick-up both at 5).

| x | delta[x] | running load | ≤ 3? |
|---|----------|--------------|------|
| 1 | +2 | 2 | ✅ |
| 5 | −2 + 3 = +1 | 3 | ✅ |
| 7 | −3 | 0 | ✅ → **true** |

## Edge Case Check
- Back-to-back trips at the same location → net delta handles drop-off first. ✅
- One trip larger than capacity → false at its start. ✅
- All trips disjoint → peak is the largest single trip. ✅

## ⚠️ Pitfalls
- **Counting `to` as occupied:** passengers leave at `to`; adding at [from, to] inclusive overcounts.
- **Sorting events with pick-ups first on ties:** creates a false overload. Sort (pos, delta) so negatives come first.
- **Array size:** index `to` can be 1000, so allocate 1001.

## 🎯 What the Interviewer Wants
- Seeing the interval-overlap count as a sweep line.
- Choosing the difference array because of small coordinates, and knowing the sorting fallback.

## Follow-ups
- **Max overlap of meetings:** [LC 0253 Meeting Rooms II](../10-0253-meeting-rooms-ii/)
- **Batch range updates on an array:** [LC 0370 Range Addition](../11-0370-range-addition/)
- **Online max overlap after each booking:** [LC 0732 My Calendar III](../../20-advanced-data-structures/06-0732-my-calendar-iii/)
