---
number: 729
title: My Calendar I
difficulty: Medium
topic: Intervals
pattern: Sorted map of bookings; check only the predecessor and successor
link: https://leetcode.com/problems/my-calendar-i/
lists: [Interview Extras]
followup_of: ["0252 Meeting Rooms"]
related: ["0252 Meeting Rooms", "0731 My Calendar II", "0732 My Calendar III"]
---

# 0729. My Calendar I

## ⚡ 30-Second Summary
**Pattern:** Ordered set of disjoint intervals
**Key insight:** Existing bookings never overlap, so sorted by start they are also sorted by end. A new [s, e) can only clash with its two neighbours in that order: the booking with the **first start ≥ s** (must start at or after e) and the one **just before** it (must end at or before s). That's two O(log n) lookups in a sorted map.
**Go-to:** Sorted map + neighbour check, O(log n) per booking, O(n) space

## Problem
Design a calendar where `book(start, end)` adds the half-open event [start, end) and returns true, unless it would overlap an existing event, in which case it returns false and adds nothing. [LeetCode](https://leetcode.com/problems/my-calendar-i/)

**Examples:**
```
Input:  ["MyCalendar","book","book","book"]
        [[],[10,20],[15,25],[20,30]]
Output: [null,true,false,true]
Why:    [15,25) overlaps [10,20); [20,30) starts exactly when [10,20) ends, which is allowed.
```

**Constraints:**
- 0 ≤ start < end ≤ 10⁹; at most 1000 calls to book.

## Hints
<details><summary>Hint 1</summary>
When do two half-open intervals [s1, e1) and [s2, e2) overlap?
</details>
<details><summary>Hint 2</summary>
When s1 < e2 and s2 < e1. Checking every booking is O(n). Since bookings are disjoint, which ones can possibly conflict with the new one?
</details>
<details><summary>Hint 3</summary>
Keep a sorted map start → end. Find the first booking with start ≥ s: it must have start ≥ e. The booking before it must have end ≤ s. If both hold, insert.
</details>

## Clarifying Questions
- Half-open intervals, so touching ends are fine? (Yes.)
- Is a rejected booking stored? (No.)
- Number of calls? (≤ 1000, so even O(n) per call passes, but O(log n) is the expected answer.)

## Example Walkthrough
After [10,20): book(15,25): first start ≥ 15 → none; previous is [10,20), end 20 > 15 → conflict, false. book(20,30): first start ≥ 20 → none; previous [10,20), end 20 ≤ 20 → OK, insert.

## Approaches

### 1. List Scan: O(n) per booking, O(n) space
Compare against every stored interval with the overlap test.

### 2. Sorted Map + Neighbour Check ⭐ Go-to: O(log n) per booking, O(n) space
C++ `map::lower_bound`, Java `TreeMap.floorKey/ceilingKey`, Python `bisect` on a sorted list (insert is O(n) shifting, but fast in practice).
**Why it's the go-to:** the standard answer, and it extends naturally to merging / counting variants.

## Dry Run (Approach 2)
Bookings so far {10: 20, 40: 50}. book(25, 40).

| step | value | check | ok? |
|------|-------|-------|-----|
| next = first start ≥ 25 | [40, 50) | 40 ≥ 40 (e) | ✅ |
| prev = booking before next | [10, 20) | 20 ≤ 25 (s) | ✅ |
| insert | {10:20, 25:40, 40:50} | | **true** |

## Edge Case Check
- First booking → no neighbours → true. ✅
- Booking exactly between two others, touching both → true. ✅
- Booking that swallows an existing one → caught by the `next` check. ✅

## ⚠️ Pitfalls
- **Closed-interval thinking:** [10,20) and [20,30) do **not** overlap.
- **Checking only one neighbour:** a new event can collide on either side.
- **C++ `prev(it)` on `begin()`:** undefined; check `it != begin()` first.

## 🎯 What the Interviewer Wants
- The overlap condition for half-open intervals.
- Using an ordered structure to check only the two neighbours.

## Follow-ups
- **Allow double booking, reject triple:** [LC 0731 My Calendar II](../14-0731-my-calendar-ii/)
- **Report the max overlap after each booking:** [LC 0732 My Calendar III](../../20-advanced-data-structures/06-0732-my-calendar-iii/)
- **Offline version (all intervals at once):** [LC 0252 Meeting Rooms](../03-0252-meeting-rooms/)
