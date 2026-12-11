---
number: 731
title: My Calendar II
difficulty: Medium
topic: Intervals
pattern: Keep bookings and double-booked overlaps; reject a booking that hits an overlap
link: https://leetcode.com/problems/my-calendar-ii/
lists: [Interview Extras]
followup_of: ["0729 My Calendar I"]
related: ["0729 My Calendar I", "0732 My Calendar III", "0370 Range Addition"]
---

# 0731. My Calendar II

## ⚡ 30-Second Summary
**Pattern:** Two lists (bookings + overlaps), or a difference-map sweep
**Key insight:** A new event causes a triple booking exactly when it intersects a region that is **already double-booked**. So keep two lists: all accepted bookings, and the pairwise intersections between them (the double-booked regions). Reject if the new event hits any overlap; otherwise add its intersection with every booking to the overlaps, then store it.
**Go-to:** Bookings + overlaps lists, O(n) per booking, O(n) space

## Problem
Design a calendar where `book(start, end)` adds the half-open event [start, end) and returns true, unless that would make some moment covered by three events, in which case it returns false and adds nothing. Double bookings are allowed. [LeetCode](https://leetcode.com/problems/my-calendar-ii/)

**Examples:**
```
Input:  ["MyCalendarTwo","book","book","book","book","book","book"]
        [[],[10,20],[50,60],[10,40],[5,15],[5,10],[25,55]]
Output: [null,true,true,true,false,true,true]
Why:    [10,40) double-books [10,20); [5,15) would hit [10,15) a third time; [5,10) only touches one event;
        [25,55) double-books [25,40) and [50,55) but never triples.
```

**Constraints:**
- 0 ≤ start < end ≤ 10⁹; at most 1000 calls to book.

## Hints
<details><summary>Hint 1</summary>
When does adding [s, e) create a moment covered three times?
</details>
<details><summary>Hint 2</summary>
When [s, e) intersects a moment that two accepted events already cover. Can you keep those double-covered regions explicitly?
</details>
<details><summary>Hint 3</summary>
Keep `booked` and `overlaps`. If [s, e) intersects any overlap, return false. Otherwise, for every booking [a, b) that intersects, push [max(s, a), min(e, b)) into overlaps, then push [s, e) into booked.
</details>

## Clarifying Questions
- Half-open intervals, so touching events don't overlap? (Yes.)
- Is a rejected booking stored? (No.)
- Number of calls? (≤ 1000, so O(n) per call is fine.)

## Example Walkthrough
booked [10,20), [50,60). book(10,40): no overlaps yet; intersects [10,20) → overlaps gets [10,20); accept. book(5,15): hits overlap [10,20) → false. book(5,10): touches [10,20) only at 10 → no overlap hit; it intersects [10,40)? No (touching). Accept. book(25,55): no overlap hit; intersections [25,40) and [50,55) go into overlaps; accept.

## Approaches

### 1. Difference-Map Sweep: O(n) per booking (ordered map), O(n) space
Add +1 at s and −1 at e in an ordered map, sweep in key order keeping a running count; if it ever exceeds 2, undo both marks and return false. Generalises to "at most k" (and to My Calendar III).

### 2. Bookings + Overlaps Lists ⭐ Go-to: O(n) per booking, O(n) space
Check the new event against the double-booked regions, then record its new overlaps.
**Why it's the go-to:** no ordered map needed, the logic is two loops with one overlap test, and it explains *why* triples happen.

## Dry Run (Approach 2)
Calls book(1,5), book(5,10), book(1,10), book(3,7).

| call | hits an overlap? | new overlaps | result |
|------|------------------|--------------|--------|
| (1,5) | – | – | true |
| (5,10) | no | none (touches only) | true |
| (1,10) | no | [1,5), [5,10) | true |
| (3,7) | [1,5) ∩ [3,7) ≠ ∅ | – | **false** |

## Edge Case Check
- Same event three times → third call false. ✅
- Events that only touch → never counted as overlapping. ✅
- Overlaps list may contain touching or nested pieces; that's fine because it's only used for intersection tests. ✅

## ⚠️ Pitfalls
- **Adding overlaps before the check:** if the booking is rejected, the overlaps list must stay unchanged.
- **Closed-interval tests:** use `s < b && a < e` for half-open intervals.
- **Sweep version: forgetting to undo** the +1/−1 marks after a rejected booking.

## 🎯 What the Interviewer Wants
- The observation that a triple booking means hitting an existing double booking.
- Knowing the sweep generalisation for "at most k" bookings.

## Follow-ups
- **No double booking at all:** [LC 0729 My Calendar I](../13-0729-my-calendar-i/)
- **Return the maximum overlap after each booking:** [LC 0732 My Calendar III](../../20-advanced-data-structures/06-0732-my-calendar-iii/)
- **Offline range updates with a difference array:** [LC 0370 Range Addition](../11-0370-range-addition/)
