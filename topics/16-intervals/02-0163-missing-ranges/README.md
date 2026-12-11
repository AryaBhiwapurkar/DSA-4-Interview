---
number: 163
title: Missing Ranges
difficulty: Easy
topic: Intervals
pattern: Gap scan between consecutive values, with sentinels lower-1 and upper+1
link: https://leetcode.com/problems/missing-ranges/
lists: [Interview Extras]
followup_of: ["0228 Summary Ranges"]
related: ["0228 Summary Ranges", "0057 Insert Interval", "0352 Data Stream as Disjoint Intervals"]
---

# 0163. Missing Ranges

## ⚡ 30-Second Summary
**Pattern:** Linear gap scan
**Key insight:** The missing numbers are exactly the gaps between consecutive present values. Pretend `lower - 1` sits before the array and `upper + 1` after it; then every pair (prev, cur) with `cur - prev ≥ 2` contributes the range `[prev + 1, cur - 1]`. The sentinels remove all the special cases for the two ends and the empty array.
**Go-to:** Gap scan with sentinels, O(n) time, O(1) extra space

## Problem
(LeetCode Premium.) You get a sorted array of distinct integers, all inside `[lower, upper]`. Return the shortest sorted list of ranges `[a, b]` that covers exactly the numbers of `[lower, upper]` that are not in the array. [LeetCode](https://leetcode.com/problems/missing-ranges/)

**Examples:**
```
Input:  nums = [0,1,3,50,75], lower = 0, upper = 99
Output: [[2,2],[4,49],[51,74],[76,99]]
Why:    The holes are 2, then 4..49, then 51..74, then everything after 75 up to 99.

Input:  nums = [-1], lower = -1, upper = -1
Output: []
Why:    The only number in the range is present, so nothing is missing.
```

**Constraints:**
- -10⁹ ≤ lower ≤ upper ≤ 10⁹; 0 ≤ n ≤ 100.
- nums is sorted, distinct, and every value is inside [lower, upper].

## Hints
<details><summary>Hint 1</summary>
Where can missing numbers appear relative to the values that are present?
</details>
<details><summary>Hint 2</summary>
Only between two consecutive present values, before the first one, or after the last one. How do you treat the two ends like any other gap?
</details>
<details><summary>Hint 3</summary>
Start with prev = lower - 1 and scan nums followed by upper + 1. Whenever cur - prev ≥ 2, emit [prev + 1, cur - 1]; then prev = cur.
</details>

## Clarifying Questions
- Output format: pairs `[a, b]` or strings like `"4->49"`? (Pairs in the current version; older versions used strings with single numbers as `"2"`.)
- Can nums be empty? (Yes: the answer is `[[lower, upper]]`.)
- Are values guaranteed inside the bounds and distinct? (Yes.)
- Older version: bounds up to ±2³¹ − 1, so `lower - 1` overflows `int`. Ask, and use 64-bit to be safe.

## Example Walkthrough
nums = [0,1,3,50,75], range [0, 99]. prev = -1. cur = 0: gap 1, nothing. cur = 1: nothing. cur = 3: gap 2 → [2,2]. cur = 50 → [4,49]. cur = 75 → [51,74]. Sentinel cur = 100 → [76,99].

## Approaches

### 1. Check Every Number in the Range: O(upper − lower) time, O(n) space
Put nums in a set, walk x from lower to upper, and group consecutive missing x into runs. Correct, but the range can hold 2·10⁹ numbers, so it only works for small ranges.

### 2. Gap Scan with Sentinels ⭐ Go-to: O(n) time, O(1) extra space
Scan consecutive pairs of (lower − 1, nums..., upper + 1) and emit each gap.
**Why it's the go-to:** linear in n, independent of the range size, and the sentinels make it a three-line loop.

## Dry Run (Approach 2)
nums = [5], lower = 0, upper = 10.

| prev | cur | cur − prev | emit |
|------|-----|------------|------|
| -1 | 5 | 6 | [0, 4] |
| 5 | 11 (sentinel) | 6 | [6, 10] |

Result **[[0,4],[6,10]]**.

## Edge Case Check
- Empty nums → one range [lower, upper]. ✅
- nums covers the whole range → []. ✅
- lower == upper and missing → [[lower, lower]]. ✅
- Values at the very ends (nums[0] == lower) → the first gap is 1, nothing emitted. ✅

## ⚠️ Pitfalls
- **Forgetting the tail gap** after the last value: the upper + 1 sentinel handles it.
- **C++ overflow:** `lower - 1` / `upper + 1` overflow `int` when the bounds are INT_MIN / INT_MAX (older version); use `long long`.
- **Off-by-one in the gap test:** a gap exists only when `cur - prev ≥ 2`, not `> 0`.

## 🎯 What the Interviewer Wants
- Seeing the problem as "gaps between consecutive values" and handling both ends uniformly.
- Asking about the output format and the overflow at the bounds.

## Follow-ups
- **Describe the present numbers instead:** [LC 0228 Summary Ranges](../01-0228-summary-ranges/)
- **Numbers arrive as a stream:** [LC 0352 Data Stream as Disjoint Intervals](../15-0352-data-stream-as-disjoint-intervals/)
- **Insert one interval into a sorted list:** [LC 0057 Insert Interval](../05-0057-insert-interval/)
