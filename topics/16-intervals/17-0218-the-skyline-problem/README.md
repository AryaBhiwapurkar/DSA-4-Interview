---
number: 218
title: The Skyline Problem
difficulty: Hard
topic: Intervals
pattern: Sweep line over x with a max-heap of active heights (lazy removal)
link: https://leetcode.com/problems/the-skyline-problem/
lists: [Interview Extras]
followup_of: ["0253 Meeting Rooms II"]
related: ["0253 Meeting Rooms II", "0480 Sliding Window Median", "0850 Rectangle Area II"]
---

# 0218. The Skyline Problem

## ⚡ 30-Second Summary
**Pattern:** Sweep line + max-heap with lazy deletion
**Key insight:** The outline can only change at a building's left or right edge. Sweep those x values in order. At each x, add every building starting at x to a max-heap keyed by height (remembering its right edge), then pop from the top any building whose right edge ≤ x (it has ended). The top's height (or 0) is the current skyline height; emit `[x, h]` only if it differs from the last emitted height.
**Go-to:** Sweep + max-heap, O(n log n) time, O(n) space

## Problem
Given buildings `[left, right, height]` (rectangles on flat ground), return the skyline: the list of key points `[x, h]` where the outline's height changes, sorted by x, with no two consecutive points of equal height. The last point always has height 0. [LeetCode](https://leetcode.com/problems/the-skyline-problem/)

**Examples:**
```
Input:  buildings = [[2,9,10],[3,7,15],[5,12,12],[15,20,10],[19,24,8]]
Output: [[2,10],[3,15],[7,12],[12,0],[15,10],[20,8],[24,0]]
Why:    The height changes at those x values: up at 2 and 3, down to 12 when the 15 ends at 7, ground at 12, and so on.

Input:  buildings = [[0,2,3],[2,5,3]]
Output: [[0,3],[5,0]]
Why:    Two equal-height buildings touching at x = 2 form one flat roof, so no point at 2.
```

**Constraints:**
- 1 ≤ n ≤ 10⁴; 0 ≤ left < right ≤ 2³¹ − 1; heights ≥ 1; buildings sorted by left.

## Hints
<details><summary>Hint 1</summary>
At which x values can the outline possibly change height?
</details>
<details><summary>Hint 2</summary>
Only at building edges. At such an x, the height is the tallest building currently covering x (left ≤ x < right). Which structure gives "tallest active" quickly?
</details>
<details><summary>Hint 3</summary>
A max-heap of (height, right). For each edge x in sorted order: push buildings with left ≤ x not yet pushed; pop while top.right ≤ x; height = top or 0; emit if it changed.
</details>

## Clarifying Questions
- Is a building's right edge included? (No: [l, r) for the coverage test, so a building ending at x doesn't count at x.)
- Output when adjacent buildings have the same height? (Merge: no repeated heights in a row.)
- Coordinates up to 2³¹ − 1? (Yes, so no array over x.)

## Example Walkthrough
Example 1 at x = 7: active buildings are [2,9,10], [5,12,12], and [3,7,15] whose right edge is 7 → popped. Top is 12 → emit [7,12]. At x = 12: [5,12,12] ends, [2,9,10] ended at 9 → heap empty → emit [12,0].

## Approaches

### 1. Height at Every Edge, Brute Force: O(n²) time, O(n) space
For each edge x (sorted), height = max height of buildings with left ≤ x < right (0 if none); emit when it changes.

### 2. Sweep + Max-heap with Lazy Removal ⭐ Go-to: O(n log n) time, O(n) space
Ended buildings are removed only when they reach the top (lazy deletion), which is enough because only the top's height matters. (C++ alternative: a multiset of heights with explicit erase.)
**Why it's the go-to:** the standard O(n log n) answer and it reuses the lazy-heap idea from other problems.

## Dry Run (Approach 2)
buildings = [[2,9,10],[3,7,15],[5,12,12]].

| x | pushed | popped (right ≤ x) | top height | emit |
|---|--------|--------------------|------------|------|
| 2 | (10, r9) | – | 10 | [2,10] |
| 3 | (15, r7) | – | 15 | [3,15] |
| 5 | (12, r12) | – | 15 | – |
| 7 | – | (15, r7) | 12 | [7,12] |
| 9 | – | – (top is 12, r12) | 12 | – |
| 12 | – | (12, r12), (10, r9) | 0 | [12,0] |

At x = 9 the 10-building has ended but sits below the top; it's removed later, which is fine.

## Edge Case Check
- Touching buildings with the same height → no duplicate point. ✅
- A building fully inside a taller one → never changes the top. ✅
- Several buildings starting at the same x → all pushed before reading the top. ✅

## ⚠️ Pitfalls
- **Emitting at every edge:** only emit when the height changes.
- **Popping only exact matches:** pop while `right ≤ x`, including stale entries that ended earlier.
- **Processing starts one at a time at the same x:** push all buildings at x before reading the top, or you emit intermediate heights.
- **Python heapq is a min-heap:** push `(-height, right)`.

## 🎯 What the Interviewer Wants
- Reducing to "max active height at each event".
- A correct sweep with lazy deletion (or multiset), plus tie handling.

## Follow-ups
- **Max number of active intervals instead of max height:** [LC 0253 Meeting Rooms II](../10-0253-meeting-rooms-ii/)
- **Lazy deletion in a heap:** [LC 0480 Sliding Window Median](../../09-heap-priority-queue/16-0480-sliding-window-median/)
- **Union area of rectangles:** [LC 0850 Rectangle Area II](../18-0850-rectangle-area-ii/)
