---
number: 850
title: Rectangle Area II
difficulty: Hard
topic: Intervals
pattern: Sweep line over x; covered length of active y-intervals times strip width
link: https://leetcode.com/problems/rectangle-area-ii/
lists: [Interview Extras]
followup_of: ["0218 The Skyline Problem"]
related: ["0218 The Skyline Problem", "0056 Merge Intervals", "0223 Rectangle Area"]
---

# 0850. Rectangle Area II

## ⚡ 30-Second Summary
**Pattern:** Sweep line + interval union
**Key insight:** Sweep a vertical line from left to right. Between two consecutive x-events nothing changes, so the covered area of that strip is `width × (union length of the active y-intervals)`. Rectangles enter at x1 and leave at x2; the union length is a Merge Intervals pass over the active set. Sum the strips, mod 10⁹+7.
**Go-to:** Sweep line with merged y-intervals, O(n² log n) time, O(n) space

## Problem
Given axis-aligned rectangles `[x1, y1, x2, y2]` (bottom-left and top-right corners), return the total area covered by their union, counting overlaps once, modulo 10⁹ + 7. [LeetCode](https://leetcode.com/problems/rectangle-area-ii/)

**Examples:**
```
Input:  rectangles = [[0,0,2,2],[1,0,2,3],[1,0,3,1]]
Output: 6
Why:    The 2×2 square gives 4; the tall strip adds the 1×1 cell above it; the wide strip adds the 1×1 cell to its right.

Input:  rectangles = [[0,0,1000000000,1000000000]]
Output: 49
Why:    The area is 10¹⁸, and 10¹⁸ mod (10⁹ + 7) = 49.
```

**Constraints:**
- 1 ≤ n ≤ 200; 0 ≤ coordinates ≤ 10⁹; x1 ≤ x2, y1 ≤ y2 (zero-area rectangles allowed).
- Answer modulo 10⁹ + 7.

## Hints
<details><summary>Hint 1</summary>
Coordinates go up to 10⁹, so you can't paint unit cells. Which x positions actually matter?
</details>
<details><summary>Hint 2</summary>
Only the rectangle edges. Between two consecutive edge x-values, the set of rectangles crossing the strip is fixed. What is the covered area of one strip?
</details>
<details><summary>Hint 3</summary>
Width × union length of the y-intervals of rectangles active in that strip. Sort events by x; before applying each event, add (x − prevX) × union length; then add or remove the rectangle's y-interval.
</details>

## Clarifying Questions
- Overlaps counted once? (Yes, it's the union area.)
- Zero-width or zero-height rectangles? (Allowed; they add nothing.)
- Overflow? (A single area is up to 10¹⁸: use 64-bit and reduce mod 10⁹+7.)

## Example Walkthrough
Example 1. x-events at 0, 1, 2, 3. Strip [0,1): active y = [0,2) → length 2, area 2. Strip [1,2): active [0,2), [0,3), [0,1) → union [0,3) → 3. Strip [2,3): active [0,1) → 1. Total 2 + 3 + 1 = 6.

## Approaches

### 1. Coordinate Compression Grid: O(n³) time, O(n²) space
Compress the distinct x and y coordinates; each grid cell between consecutive coordinates is either fully covered or not. Mark the cells of each rectangle, then sum the areas of marked cells. Up to 400 × 400 cells × 200 rectangles, fine for n = 200.

### 2. Sweep Line with Merged y-Intervals ⭐ Go-to: O(n² log n) time, O(n) space
2n events sorted by x; per strip, merge the active y-intervals to get the covered length.
**Why it's the go-to:** the standard technique (same skeleton as the skyline), better complexity, and easy to code with a merge pass. A segment tree over compressed y brings it to O(n log n), but that's rarely expected.

## Dry Run (Approach 2)
rectangles = [[0,0,3,3],[1,1,2,2]] (one inside the other).

| event x | strip width | active y before event | union length | strip area | total |
|---------|-------------|-----------------------|--------------|------------|-------|
| 0 (+[0,3)) | – | – | – | – | 0 |
| 1 (+[1,2)) | 1 | [0,3) | 3 | 3 | 3 |
| 2 (−[1,2)) | 1 | [0,3), [1,2) | 3 | 3 | 6 |
| 3 (−[0,3)) | 1 | [0,3) | 3 | 3 | **9** |

## Edge Case Check
- Nested rectangles → inner one adds nothing. ✅
- Disjoint rectangles → areas simply add. ✅
- Zero-area rectangle → width or length 0. ✅
- Huge coordinates → 64-bit products, mod at the end of each strip. ✅

## ⚠️ Pitfalls
- **Inclusion–exclusion over all subsets:** exponential; only fine for 2 or 3 rectangles (LC 0223).
- **C++ overflow:** `(x - prevX) * length` can reach 10¹⁸; compute in `long long` before taking the mod.
- **Applying the event before measuring the strip:** measure the strip ending at x first, then add/remove.
- **Tie order at the same x:** a zero-width rectangle enters and leaves at the same x; sort enters first, or the removal finds nothing (C++ `erase(end())` is undefined).

## 🎯 What the Interviewer Wants
- Reducing a 2-D union to a sequence of 1-D interval unions with a sweep.
- Coordinate compression as the simpler fallback, and awareness of the segment-tree upgrade.

## Follow-ups
- **Outline instead of area:** [LC 0218 The Skyline Problem](../17-0218-the-skyline-problem/)
- **The 1-D building block:** [LC 0056 Merge Intervals](../04-0056-merge-intervals/)
- **Just two rectangles (inclusion–exclusion):** LC 0223 Rectangle Area (not added yet)
