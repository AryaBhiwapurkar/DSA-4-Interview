---
number: 307
title: Range Sum Query - Mutable
difficulty: Medium
topic: Advanced Data Structures
pattern: Fenwick tree (BIT) / segment tree for point update + range sum
link: https://leetcode.com/problems/range-sum-query-mutable/
lists: [Interview Extras]
followup_of: ["0303 Range Sum Query - Immutable"]
related: ["0303 Range Sum Query - Immutable", "0315 Count of Smaller Numbers After Self", "0308 Range Sum Query 2D - Mutable"]
---

# 0307. Range Sum Query - Mutable

## ⚡ 30-Second Summary
**Pattern:** Fenwick tree (Binary Indexed Tree)
**Key insight:** A prefix-sum array makes queries O(1) but every update O(n). A Fenwick tree stores partial sums over power-of-two blocks (`i & -i`), so both a point update and a prefix sum walk only O(log n) cells. A range sum is `prefix(r + 1) − prefix(l)`. An update with a new value becomes "add `val − old`".
**Go-to:** Fenwick tree, O(log n) per update and query, O(n) space

## Problem
Design a class over an integer array that supports `update(index, val)` (set one element) and `sumRange(left, right)` (inclusive sum), with the two calls interleaved many times. [LeetCode](https://leetcode.com/problems/range-sum-query-mutable/)

**Examples:**
```
Input:  NumArray([1,3,5]), sumRange(0,2), update(1,2), sumRange(0,2)
Output: [null, 9, null, 8]
Why:    1+3+5 = 9; after setting index 1 to 2 the sum is 1+2+5 = 8.
```

**Constraints:**
- 1 ≤ n ≤ 3·10⁴; up to 3·10⁴ calls in total; values in [−100, 100] (sums fit in int).

## Hints
<details><summary>Hint 1</summary>
Plain array: update O(1), sum O(n). Prefix sums: sum O(1), update O(n). Can both be O(log n)?
</details>
<details><summary>Hint 2</summary>
Store sums of blocks instead of single prefixes. Which blocks would an update touch, and which would a prefix query need?
</details>
<details><summary>Hint 3</summary>
Fenwick tree: cell i covers the (i & −i) elements ending at i (1-based). Update: i += i & −i. Prefix query: i −= i & −i. Keep a copy of the array so update can add the difference.
</details>

## Clarifying Questions
- Is `update` a set or an add? (Set: convert to adding the difference.)
- Inclusive bounds in `sumRange`? (Yes.)
- Can the sums overflow? (Not with these limits.)

## Example Walkthrough
Fenwick over [1,3,5] (1-based cells): t[1] = 1, t[2] = 1+3 = 4, t[3] = 5. sumRange(0,2) = prefix(3) = t[3] + t[2] = 9. update(1,2) adds −1 at position 2: t[2] = 3 (next cell 4 is past the end). prefix(3) = 5 + 3 = 8.

## Approaches

### 1. Plain Array: update O(1), sum O(n), O(n) space
Loop over the range on every query. Too slow when both calls are frequent.

### 2. Fenwick Tree ⭐ Go-to: O(log n) per call, O(n) space
**Why it's the go-to:** two 3-line loops; the least code for point update + range sum.

### 3. Segment Tree (iterative): O(log n) per call, O(n) space
Leaves at t[n..2n); each parent = sum of its children. Generalises to min/max and lazy range updates.

## Dry Run (Approach 2)
nums = [-1,4,2,0,5]. Cells (1-based): t[1] = −1, t[2] = 3, t[3] = 2, t[4] = 5, t[5] = 5.

| call | Fenwick work | result |
|------|--------------|--------|
| sumRange(1,3) | prefix(4) = t[4] = 5; prefix(1) = t[1] = −1 | 5 − (−1) = **6** |
| update(0,10) | add +11 at 1: t[1] = 10, t[2] = 14, t[4] = 16 | – |
| sumRange(0,4) | prefix(5) = t[5] + t[4] = 5 + 16 | **21** |
| update(4,−5) | add −10 at 5: t[5] = −5 | – |
| sumRange(2,4) | prefix(5) − prefix(2) = (−5 + 16) − 14 | **−3** |

## Edge Case Check
- Single element → update and query index 0. ✅
- Updating to the same value → adds 0. ✅
- sumRange(i, i) → that element. ✅

## ⚠️ Pitfalls
- **Treating `update` as an add:** it sets the value; keep the array to compute the difference.
- **Index 0 in the Fenwick loop:** `0 & -0 = 0` loops forever; shift to 1-based.
- **Prefix bounds:** range [l, r] = prefix(r + 1) − prefix(l), where prefix(i) sums the first i elements.
- **C++ member init order:** initialise members in declaration order or `-Wall` warns (and later members may read garbage).

## 🎯 What the Interviewer Wants
- The trade-off between the array and prefix sums, then a log-time structure.
- Clean Fenwick or segment tree code with correct indexing.

## Follow-ups
- **No updates:** [LC 0303 Range Sum Query - Immutable](../../01-arrays-hashing/12-0303-range-sum-query-immutable/)
- **BIT used for counting:** [LC 0315 Count of Smaller Numbers After Self](../03-0315-count-of-smaller-numbers-after-self/)
- **2-D version:** [LC 0308 Range Sum Query 2D - Mutable](../02-0308-range-sum-query-2d-mutable/)
