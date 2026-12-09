---
number: 715
title: Range Module
difficulty: Hard
topic: Advanced Data Structures
pattern: Ordered map of disjoint, merged half-open intervals
link: https://leetcode.com/problems/range-module/
lists: [Interview Extras]
followup_of: ["0057 Insert Interval"]
related: ["0057 Insert Interval", "0056 Merge Intervals", "0352 Data Stream as Disjoint Intervals"]
---

# 0715. Range Module

## ⚡ 30-Second Summary
**Pattern:** Interval map (start → end) kept disjoint and merged
**Key insight:** Store the tracked set as non-overlapping half-open intervals sorted by start, merging touching ones. Then a query [l, r) is covered iff the **single** interval starting at or before l reaches r. Add: find the first interval that could overlap l, absorb every interval starting ≤ r, insert the union. Remove: erase every overlapping interval and re-insert the leftover pieces outside [l, r). In C++ use `std::map`; in Python a flat sorted list of boundaries with `bisect` (even index = start, odd = end).
**Go-to:** Ordered interval map, O(log n + k) per op (k = intervals touched), O(n) space

## Problem
Design a class tracking a set of real numbers as half-open ranges: `addRange(l, r)` tracks [l, r), `removeRange(l, r)` stops tracking [l, r), and `queryRange(l, r)` returns whether every number in [l, r) is tracked. [LeetCode](https://leetcode.com/problems/range-module/)

**Examples:**
```
Input:  addRange(10,20), removeRange(14,16), queryRange(10,14), queryRange(13,15), queryRange(16,17)
Output: [null, null, null, true, false, true]
Why:    The removal cuts [10,20) into [10,14) and [16,20); 14-15 falls in the gap.
```

**Constraints:**
- 1 ≤ left < right ≤ 10⁹; at most 10⁴ calls in total.

## Hints
<details><summary>Hint 1</summary>
Coordinates go to 10⁹, so store intervals, not points. What invariant makes queries easy?
</details>
<details><summary>Hint 2</summary>
Keep intervals sorted, disjoint and merged (touching ones joined). Then one interval must contain the whole query. How do you find the interval at l quickly?
</details>
<details><summary>Hint 3</summary>
Ordered map start → end. upper_bound(l) then step back one gives the candidate. Add: absorb all intervals that start ≤ r (and the one before l if it reaches l). Remove: erase overlapping ones, re-insert [start, l) and [r, end) leftovers.
</details>

## Clarifying Questions
- Half-open? (Yes: tracking [10,20) and [20,30) covers [10,30).)
- Must the query be fully covered? (Yes, every point.)
- Number of operations? (≤ 10⁴, so even O(n) per op passes; aim for log + touched.)

## Example Walkthrough
add(10,20) → {[10,20)}. remove(14,16) → {[10,14), [16,20)}. query(10,14): interval at 10 is [10,14), reaches 14 → true. query(13,15): interval at 13 is [10,14), 14 < 15 → false. query(16,17): [16,20) → true.

## Approaches

### 1. List of Intervals, Re-merge Every Op: O(n log n) per op, O(n) space
Append and sort + merge on add; clip every interval on remove; scan on query.

### 2. Ordered Interval Map ⭐ Go-to: O(log n + k) per op, O(n) space
**Why it's the go-to:** the standard design answer; each op only touches the intervals it overlaps.

## Dry Run (Approach 2)
| op | map after | answer |
|----|-----------|--------|
| add(10,20) | {10→20} | – |
| remove(14,16) | erase 10→20, keep 10→14 and 16→20 | – |
| query(10,14) | candidate 10→14, 14 ≥ 14 | **true** |
| query(13,15) | candidate 10→14, 14 < 15 | **false** |
| query(16,17) | candidate 16→20 | **true** |
| add(20,30) | 16→20 touches 20 → merged 16→30 | – |
| query(16,25) | candidate 16→30 | **true** |

## Edge Case Check
- Adding a range that touches an existing one → merged, so later queries across the seam work. ✅
- Removing a range strictly inside an interval → splits it in two. ✅
- Query starting before every interval → false. ✅

## ⚠️ Pitfalls
- **Not merging touching intervals:** [10,20) and [20,30) stored separately make query(15,25) wrongly false.
- **Missing the interval that starts before l:** after upper_bound(l), step back once and check whether it reaches l.
- **Erasing while iterating** a C++ map: use `it = m.erase(it)`.
- **Python bisect on boundaries:** add uses `bisect_left(l)`/`bisect_right(r)`; query uses `bisect_right(l)`/`bisect_left(r)`. Mixing them up breaks the touching cases.

## 🎯 What the Interviewer Wants
- A clean invariant (disjoint + merged) and how each operation preserves it.
- Ordered-map navigation and correct half-open boundary handling.

## Follow-ups
- **One insertion into a sorted interval list:** [LC 0057 Insert Interval](../../16-intervals/04-0057-insert-interval/)
- **Merge a batch:** [LC 0056 Merge Intervals](../../16-intervals/03-0056-merge-intervals/)
- **Add-only stream of points:** [LC 0352 Data Stream as Disjoint Intervals](../../16-intervals/12-0352-data-stream-as-disjoint-intervals/)
