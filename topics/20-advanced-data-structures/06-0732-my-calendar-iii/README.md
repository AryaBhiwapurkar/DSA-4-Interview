---
number: 732
title: My Calendar III
difficulty: Hard
topic: Advanced Data Structures
pattern: Difference map sweep (or dynamic segment tree with lazy max)
link: https://leetcode.com/problems/my-calendar-iii/
lists: [Interview Extras]
followup_of: ["0729 My Calendar I"]
related: ["0729 My Calendar I", "0731 My Calendar II", "0253 Meeting Rooms II"]
---

# 0732. My Calendar III

## ⚡ 30-Second Summary
**Pattern:** Sweep line over an ordered difference map
**Key insight:** The max number of overlapping bookings is the peak of a running sum: +1 at every start, −1 at every end (half-open, so an end and a start at the same time cancel first). Keep the deltas in an ordered map and re-sweep after each booking: O(n) per call, fine for ≤ 400 calls. For many calls over a huge range, a **dynamic segment tree** with lazy "add 1 on [s, e)" and "max" answers in O(log C).
**Go-to:** Difference map sweep, O(n) per booking, O(n) space

## Problem
Bookings [start, end) arrive one at a time. After each, return the largest k such that some moment is covered by k bookings (a k-booking). [LeetCode](https://leetcode.com/problems/my-calendar-iii/)

**Examples:**
```
Input:  book(10,20), book(50,60), book(10,40), book(5,15), book(5,10), book(25,55)
Output: [null, 1, 1, 2, 3, 3, 3]
Why:    The first two don't overlap; [10,40) doubles up 10-20; [5,15) makes 10-15 triple;
        later bookings never push any moment past 3.
```

**Constraints:**
- 0 ≤ start < end ≤ 10⁹; at most 400 calls to `book`.

## Hints
<details><summary>Hint 1</summary>
How many bookings cover time t? Express it with what happens at starts and ends.
</details>
<details><summary>Hint 2</summary>
+1 at each start, −1 at each end; coverage at t is the running sum up to t. Only boundary points matter.
</details>
<details><summary>Hint 3</summary>
Ordered map time → delta. After each booking, sweep the map in order keeping a running sum; return the max. (For speed: segment tree over [0, 10⁹] created lazily, node value = lazy add + max of children.)
</details>

## Clarifying Questions
- Half-open intervals? (Yes: [10,20) and [20,30) don't overlap.)
- Coordinate range? (Up to 10⁹, so no array over time.)
- Number of calls? (≤ 400, so an O(n) sweep per call is fine.)

## Example Walkthrough
After book(5,15) the deltas are {5:+1, 10:+2, 15:−1, 20:−1, 40:−1, 50:+1, 60:−1}. Running sums 1, 3, 2, 1, 0, 1, 0 → max 3.

## Approaches

### 1. Difference Map Sweep ⭐ Go-to: O(n) per booking, O(n) space
**Why it's the go-to:** five lines, obviously correct, and fast enough for the limits.

### 2. Dynamic Segment Tree (lazy add, max): O(log C) per booking, O(n log C) space
Nodes created on demand over [0, 10⁹]. A fully covered node gets `mx += 1, lz += 1`; otherwise recurse and set `mx = lz + max(children)` (no push-down needed).

## Dry Run (Approach 1)
| book | deltas after (time:delta) | running sums | answer |
|------|---------------------------|--------------|--------|
| (10,20) | 10:1, 20:−1 | 1, 0 | 1 |
| (50,60) | 10:1, 20:−1, 50:1, 60:−1 | 1, 0, 1, 0 | 1 |
| (10,40) | 10:2, 20:−1, 40:−1, 50:1, 60:−1 | 2, 1, 0, 1, 0 | 2 |
| (5,15) | 5:1, 10:2, 15:−1, 20:−1, 40:−1, … | 1, 3, 2, 1, 0, … | 3 |
| (5,10) | 5:2, 10:1, 15:−1, … | 2, 3, 2, … | 3 |
| (25,55) | …, 25:1, 40:−1, 50:1, 55:−1, 60:−1 | …, 2, 1, 2, 1, 0 | **3** |

## Edge Case Check
- Touching bookings [1,2) and [2,3) → 1. ✅
- Same booking twice → 2. ✅
- A booking covering everything → adds 1 to the peak. ✅

## ⚠️ Pitfalls
- **Using an unordered map:** the sweep needs times in order.
- **Closed intervals:** with half-open [s, e) the −1 goes exactly at e.
- **Segment tree bounds:** add on [s, e − 1] when the tree uses inclusive ranges; node ids reach ~2³¹, so use 64-bit ids in C++.
- **Python has no built-in sorted map:** sort the dict keys each call (fine for 400 calls), or use a segment tree.

## 🎯 What the Interviewer Wants
- Turning "max overlap" into a prefix-sum sweep.
- Knowing when the O(n) sweep is enough and how a segment tree would scale it.

## Follow-ups
- **Reject any double booking:** [LC 0729 My Calendar I](../../16-intervals/13-0729-my-calendar-i/)
- **Reject triple bookings:** [LC 0731 My Calendar II](../../16-intervals/14-0731-my-calendar-ii/)
- **Static version (min rooms):** [LC 0253 Meeting Rooms II](../../16-intervals/10-0253-meeting-rooms-ii/)
