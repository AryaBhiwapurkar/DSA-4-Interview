---
number: 480
title: Sliding Window Median
difficulty: Hard
topic: Heap / Priority Queue
pattern: Two heaps with lazy deletion
link: https://leetcode.com/problems/sliding-window-median/
lists: [Interview Extras]
followup_of: ["0295 Find Median from Data Stream"]
related: ["0295 Find Median from Data Stream", "0239 Sliding Window Maximum", "0218 The Skyline Problem"]
---

# 0480. Sliding Window Median

## ⚡ 30-Second Summary
**Pattern:** LC 295's two heaps, plus removal
**Key insight:** A max-heap `lo` holds the smaller half and a min-heap `hi` the larger half, so the median sits at the tops. Heaps can't delete from the middle, so **delete lazily**: record the outgoing value in a `delayed` map, adjust the *valid* sizes, and actually pop it only when it reaches a top. Rebalance on valid sizes, and prune both tops after every change.
**Go-to:** Two heaps + lazy deletion, O(n log n) time, O(n) space

## Problem
For every window of k consecutive elements, return its median: the middle value for odd k, the mean of the two middle values for even k. [LeetCode](https://leetcode.com/problems/sliding-window-median/)

**Examples:**
```
Input:  nums = [1,3,-1,-3,5,3,6,7], k = 3
Output: [1.00000,-1.00000,-1.00000,3.00000,5.00000,6.00000]
Why:    Windows [1,3,-1], [3,-1,-3], [-1,-3,5], [-3,5,3], [5,3,6], [3,6,7] have middles 1, -1, -1, 3, 5, 6.

Input:  nums = [1,2,3,4,2,3,1,4,2], k = 3
Output: [2.00000,3.00000,3.00000,3.00000,2.00000,3.00000,2.00000]
Why:    The middle value of each sorted window of three.
```

**Constraints:**
- 1 ≤ k ≤ n ≤ 10⁵: O(n·k) can reach 10¹⁰ in the worst case.
- Values span the full 32-bit range: averaging two must not overflow.

## Hints
<details><summary>Hint 1</summary>
How do you track a running median when elements only arrive? (LC 295.)
</details>
<details><summary>Hint 2</summary>
Two heaps. Now elements also leave the window. Heaps can't remove arbitrary elements. Can you postpone the removal?
</details>
<details><summary>Hint 3</summary>
Keep a count of "to delete" values. Track valid sizes separately from heap sizes. When a delayed value reaches a heap top, pop it. Rebalance using valid sizes and prune tops after each move.
</details>

## Clarifying Questions
- Even k → average as a double? (Yes; compute in double or 64-bit to avoid overflow.)
- Duplicates? (Yes, which is why `delayed` is a count map, not a set.)
- Output precision? (Any double within 10⁻⁵.)

## Example Walkthrough
Window [1,3,-1]: lo = {1, −1}, hi = {3} → median 1. Slide: add −3, remove 1 → lo = {−1, −3}, hi = {3} → median −1.

## Approaches

### 1. Sorted Window, Binary Search Insert/Erase: O(n·k) time, O(k) space
Keep the window sorted; each slide erases one value and inserts one (O(k) shifting). The median is read by index. Simple, and fast enough in practice for moderate k.

### 2. Two Heaps + Lazy Deletion ⭐ Go-to: O(n log n) time, O(n) space
Same invariant as LC 295 (|lo| = |hi| or |lo| = |hi| + 1, counted on valid elements).
**Why it's the go-to:** O(log n) per slide in every language. (In C++ a `multiset` with a middle iterator is an equally good answer.)

## Dry Run (Approach 2)
nums = [1,3,−1,−3,5,3,…], k = 3; after the first window lo = {1, −1}, hi = {3}. "Valid" lists exclude delayed values.

| step | insert | erase | lo (valid) | hi (valid) | median |
|------|--------|-------|------------|------------|--------|
| init | 1, 3, −1 | – | {1, −1} | {3} | 1 |
| i=3 | −3 → lo, then 1 moves to hi | 1 (top of hi → popped) | {−1, −3} | {3} | −1 |
| i=4 | 5 → hi | 3 (top of hi → popped) | {−1, −3} | {5} | −1 |
| i=5 | 3 → hi | −1 (top of lo → popped); rebalance 3 → lo | {3, −3} | {5} | 3 |

## Edge Case Check
- k = 1 → each element itself. ✅
- k = n → a single median. ✅
- Two values of 2³¹ − 1 → mean 2147483647.0 without overflow. ✅
- Many duplicates → delayed counts, not flags. ✅

## ⚠️ Pitfalls
- **Using heap sizes instead of valid sizes** to rebalance: delayed elements still sit in the heap.
- **Forgetting to prune after moving a top** in rebalance: the new top may be a delayed value.
- **`(a + b) / 2` in int:** overflows and truncates; use `((double)a + b) / 2`.
- **Python max-heap via negation:** remember to negate when comparing with `lo`'s top.

## 🎯 What the Interviewer Wants
- Reusing LC 295 and adding lazy deletion correctly.
- Careful size bookkeeping and overflow-safe averaging.
- Mentioning `multiset` (C++) or SortedList (Python, third-party) as alternatives.

## Follow-ups
- **Insert-only median:** [LC 0295 Find Median from Data Stream](../15-0295-find-median-from-data-stream/)
- **Window max (monotonic deque):** [LC 0239 Sliding Window Maximum](../../03-sliding-window/19-0239-sliding-window-maximum/)
- **Lazy deletion in another heap problem:** [LC 0218 The Skyline Problem](../../16-intervals/17-0218-the-skyline-problem/)
