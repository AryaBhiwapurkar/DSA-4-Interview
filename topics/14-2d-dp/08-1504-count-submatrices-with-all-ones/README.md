---
number: 1504
title: Count Submatrices With All Ones
difficulty: Medium
topic: 2-D Dynamic Programming
pattern: Column heights per row, count rectangles by bottom-right corner
link: https://leetcode.com/problems/count-submatrices-with-all-ones/
lists: [Interview Extras]
followup_of: ["1277 Count Square Submatrices with All Ones"]
related: ["1277 Count Square Submatrices with All Ones", "0085 Maximal Rectangle", "0084 Largest Rectangle in Histogram"]
---

# 1504. Count Submatrices With All Ones

## ⚡ 30-Second Summary
**Pattern:** Histogram heights + count by bottom-right corner
**Key insight:** For each row, `h[c]` = number of consecutive 1s ending at this row in column c (the 0085 trick). Count the all-ones rectangles whose bottom-right corner is (r, c): walk left from c, keeping `minH = min(h[c..k])`; each left edge k contributes `minH` rectangles (one per possible height). Stop when minH hits 0. Summing over all cells gives the answer.
**Go-to:** Heights + walk left, O(m · n²) time, O(n) space (a monotonic stack makes it O(mn))

## Problem
Given an m × n binary matrix, return how many submatrices consist entirely of 1s. [LeetCode](https://leetcode.com/problems/count-submatrices-with-all-ones/)

**Examples:**
```
Input:  mat = [[1,0,1],[1,1,0],[1,1,0]]
Output: 13
Why:    6 single cells, 2 horizontal 1×2, 3 vertical 2×1, 1 vertical 3×1 and 1 square 2×2.

Input:  mat = [[0,1,1,0],[0,1,1,1],[1,1,1,0]]
Output: 24
Why:    8 single cells plus 16 larger all-ones rectangles (5 of size 1×2, 2 of 1×3, 4 of 2×1, 2 of 3×1, 2 of 2×2, 1 of 3×2).
```

**Constraints:**
- 1 ≤ m, n ≤ 150, so O(m · n²) ≈ 3.4 · 10⁶ is fine.

## Hints
<details><summary>Hint 1</summary>
Count each rectangle once by fixing its bottom-right corner. What do you need to know about the cells above and to the left?
</details>
<details><summary>Hint 2</summary>
Keep heights of consecutive 1s per column, as in Maximal Rectangle. For a fixed bottom-right (r, c) and left edge k, how many heights work?
</details>
<details><summary>Hint 3</summary>
min(h[k..c]) heights. Walk k from c leftwards, update the running min, add it; break at 0. For O(mn), a monotonic stack gives cnt[c] = cnt[prev smaller] + h[c] · (c − prev smaller).
</details>

## Clarifying Questions
- Count all rectangles, not just squares? (Yes, any width and height.)
- Can the answer overflow an int? (At most (150·151/2)² ≈ 1.3 · 10⁸, fits.)
- An all-zero matrix? (0.)

## Example Walkthrough
Example 1, row 2 heights h = [3, 2, 0]. Corner (2,0): minH 3 → 3. Corner (2,1): k = 1 → 2, k = 0 → min(2,3) = 2 → 4. Corner (2,2): h = 0 → 0. Row 2 adds 7; rows 0 and 1 add 2 and 4 → 13.

## Approaches

### 1. Enumerate Rectangles with 2-D Prefix Sums: O(m² n²) time, O(mn) space
Try every (top, left, bottom, right) and check that its sum equals its area. Correct but ~5 · 10⁸ at the limit.

### 2. Heights + Walk Left ⭐ Go-to: O(m · n²) time, O(n) space
As above.
**Why it's the go-to:** fits the constraints comfortably, has a one-line inner loop, and reuses the 0085 heights idea.

### 3. Heights + Monotonic Stack: O(mn) time, O(n) space
With `p` = previous column with a strictly smaller height, `cnt[c] = cnt[p] + h[c] · (c − p)`. The follow-up if asked for optimal.

## Dry Run (Approach 2)
mat = [[1,1],[1,1]].

| row | h | corner c | walk left (minH added) | row total |
|-----|---|----------|------------------------|-----------|
| 0 | [1,1] | 0 / 1 | 1 / 1 + 1 | 3 |
| 1 | [2,2] | 0 / 1 | 2 / 2 + 2 | 6 |

Total **9** (four 1×1, two 1×2, two 2×1, one 2×2).

## Edge Case Check
- All zeros → 0. ✅
- Single row of k ones → k(k+1)/2. ✅
- Full m × n matrix → (m(m+1)/2) · (n(n+1)/2). ✅

## ⚠️ Pitfalls
- **Forgetting to reset h[c] to 0** on a 0 cell (it's not "keep the old height").
- **Not breaking at minH = 0:** wasted work, though still correct.
- **Stack version with ≤ vs <:** pop while height ≥ current so equal heights aren't double-counted.

## 🎯 What the Interviewer Wants
- Counting by a fixed corner so each rectangle is counted once.
- Reusing the histogram heights; mentioning the O(mn) stack as the optimisation.

## Follow-ups
- **Squares only:** [LC 1277 Count Square Submatrices with All Ones](../07-1277-count-square-submatrices-with-all-ones/)
- **Largest all-ones rectangle:** [LC 0085 Maximal Rectangle](../../04-stack/24-0085-maximal-rectangle/)
- **The histogram stack:** [LC 0084 Largest Rectangle in Histogram](../../04-stack/23-0084-largest-rectangle-in-histogram/)
