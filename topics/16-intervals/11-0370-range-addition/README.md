---
number: 370
title: Range Addition
difficulty: Medium
topic: Intervals
pattern: Difference array: +inc at start, -inc after end, then prefix sum
link: https://leetcode.com/problems/range-addition/
lists: [Interview Extras]
followup_of: []
related: ["1094 Car Pooling", "0303 Range Sum Query - Immutable", "0731 My Calendar II"]
---

# 0370. Range Addition

## ⚡ 30-Second Summary
**Pattern:** Difference array
**Key insight:** Adding `inc` to every index in `[start, end]` changes the *differences* between neighbours at only two places: `diff[start] += inc` and `diff[end + 1] -= inc`. Record every update that way in O(1), then one prefix-sum pass turns the differences back into the final array.
**Go-to:** Difference array, O(n + k) time, O(n) space (k = number of updates)

## Problem
(LeetCode Premium.) Start with an array of `length` zeros. Each update `[start, end, inc]` adds `inc` to every element from index start to end inclusive. Return the array after applying all updates. [LeetCode](https://leetcode.com/problems/range-addition/)

**Examples:**
```
Input:  length = 5, updates = [[1,3,2],[2,4,3],[0,2,-2]]
Output: [-2,0,3,5,3]
Why:    Index 2 gets all three updates (2 + 3 - 2 = 3); index 3 gets the first two (5); the ends get one each.

Input:  length = 10, updates = [[2,4,6],[5,6,8],[1,9,-4]]
Output: [0,-4,2,2,2,4,4,-4,-4,-4]
Why:    The -4 covers everything from index 1; indices 2..4 also get +6 and 5..6 get +8.
```

**Constraints:**
- 1 ≤ length ≤ 10⁵; 0 ≤ updates ≤ 10⁴; -1000 ≤ inc ≤ 1000.

## Hints
<details><summary>Hint 1</summary>
Applying each update element by element is O(n · k). What information about an update is really needed?
</details>
<details><summary>Hint 2</summary>
Look at the differences between neighbouring elements. Which differences does one range update change?
</details>
<details><summary>Hint 3</summary>
Only two: +inc at start and -inc at end + 1. Store those in a diff array, then take a running sum from left to right.
</details>

## Clarifying Questions
- Inclusive end? (Yes.)
- Can inc be negative? (Yes.)
- Overflow? (At most 10⁴ · 1000 = 10⁷ in absolute value, fits in `int`.)

## Example Walkthrough
length 5. diff after [1,3,2]: [0,2,0,0,-2]. After [2,4,3]: [0,2,3,0,-2] (end + 1 = 5 is past the end, skipped). After [0,2,-2]: [-2,2,3,2,-2]. Prefix sums: -2, 0, 3, 5, 3.

## Approaches

### 1. Apply Each Update Directly: O(n · k) time, O(1) extra space
Loop over every index of every update and add inc. Up to 10⁹ steps.

### 2. Difference Array ⭐ Go-to: O(n + k) time, O(n) space
Mark both ends of each update, then one running-sum pass.
**Why it's the go-to:** optimal, two short loops, and the same trick powers car pooling, flight bookings and calendar sweeps.

## Dry Run (Approach 2)
length = 10, updates = [[2,4,6],[5,6,8],[1,9,-4]].

| update | diff changes | diff after |
|--------|--------------|------------|
| [2,4,6] | d[2] += 6, d[5] -= 6 | [0,0,6,0,0,-6,0,0,0,0] |
| [5,6,8] | d[5] += 8, d[7] -= 8 | [0,0,6,0,0,2,0,-8,0,0] |
| [1,9,-4] | d[1] -= 4, (d[10] skipped) | [0,-4,6,0,0,2,0,-8,0,0] |

Prefix sums: **[0,-4,2,2,2,4,4,-4,-4,-4]**.

## Edge Case Check
- No updates → all zeros. ✅
- end = length − 1 → the `end + 1` mark is skipped (or lands in a padding slot). ✅
- Single-index update (start == end) → +inc then -inc on the next index. ✅

## ⚠️ Pitfalls
- **Writing past the array:** `end + 1` can equal length; allocate length + 1 or guard the write.
- **Prefix sum in place vs a new array:** both work, but don't read diff[i] after overwriting it with the sum.
- **Inclusive vs exclusive end:** the minus goes at `end + 1` because the end is inclusive.

## 🎯 What the Interviewer Wants
- Moving from O(n · k) to O(n + k) by recording only the boundaries.
- Recognising the same trick in 2-D (corner marks) and in event sweeps.

## Follow-ups
- **Capacity check over a trip timeline:** [LC 1094 Car Pooling](../12-1094-car-pooling/)
- **Range queries instead of range updates (prefix sums):** [LC 0303 Range Sum Query - Immutable](../../01-arrays-hashing/12-0303-range-sum-query-immutable/)
- **Updates and queries interleaved:** [LC 0307 Range Sum Query - Mutable](../../20-advanced-data-structures/01-0307-range-sum-query-mutable/)
