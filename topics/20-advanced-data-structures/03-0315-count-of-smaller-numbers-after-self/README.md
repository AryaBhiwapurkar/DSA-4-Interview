---
number: 315
title: Count of Smaller Numbers After Self
difficulty: Hard
topic: Advanced Data Structures
pattern: Right-to-left Fenwick tree over value ranks (or merge sort with indices)
link: https://leetcode.com/problems/count-of-smaller-numbers-after-self/
lists: [Interview Extras]
followup_of: ["0307 Range Sum Query - Mutable"]
related: ["0493 Reverse Pairs", "0307 Range Sum Query - Mutable", "0327 Count of Range Sum"]
---

# 0315. Count of Smaller Numbers After Self

## ⚡ 30-Second Summary
**Pattern:** Fenwick tree as a frequency table over compressed values
**Key insight:** Walk from **right to left**. Everything already seen is "after self". Keep a Fenwick tree of counts indexed by value rank: the answer for `nums[i]` is the count of seen ranks below its rank (a prefix sum). Then insert its rank. Compressing values to ranks 1..k keeps the tree size n. Alternative: merge sort the indices; when a left element is placed, the right elements already placed are exactly the smaller ones after it.
**Go-to:** Fenwick over ranks, O(n log n) time, O(n) space

## Problem
For each element of an integer array, count how many elements to its right are strictly smaller. Return the counts as an array. [LeetCode](https://leetcode.com/problems/count-of-smaller-numbers-after-self/)

**Examples:**
```
Input:  nums = [5,2,6,1]
Output: [2,1,1,0]
Why:    5 has 2 and 1 after it; 2 has 1; 6 has 1; nothing follows 1.

Input:  nums = [-1]
Output: [0]
Why:    Nothing to the right.

Input:  nums = [-1,-1]
Output: [0,0]
Why:    Equal is not smaller.
```

**Constraints:**
- 1 ≤ n ≤ 10⁵ (O(n²) is too slow); values in [−10⁴, 10⁴].

## Hints
<details><summary>Hint 1</summary>
Process from the right. What question do you ask about the elements seen so far?
</details>
<details><summary>Hint 2</summary>
"How many seen values are < x?" with inserts in between. Which structure answers prefix counts with updates in O(log n)?
</details>
<details><summary>Hint 3</summary>
Map values to ranks 1..k. Fenwick of counts: answer[i] = prefix(rank − 1), then add 1 at rank. (Or merge sort indices and, when taking from the left half, add the number of right-half elements taken so far.)
</details>

## Clarifying Questions
- Strictly smaller? (Yes; duplicates don't count.)
- Value range? (Small here, so an offset works too; compression is general.)
- Output order? (Same as input.)

## Example Walkthrough
[5,2,6,1] → ranks 1:1, 2:2, 5:3, 6:4. From the right: 1 → 0 seen below rank 1; 6 → ranks < 4 seen: {1} → 1; 2 → ranks < 2: {1} → 1; 5 → ranks < 3: {1,2} → 2.

## Approaches

### 1. Brute Force: O(n²) time, O(1) extra space
For each i, scan j > i.

### 2. Fenwick Tree over Ranks ⭐ Go-to: O(n log n) time, O(n) space
**Why it's the go-to:** compress + a 2-function Fenwick; the counting logic is one line.

### 3. Merge Sort with Indices: O(n log n) time, O(n) space
Sort indices by value. While merging, taking a left element means every right element taken before it is smaller and was originally after it: add that count.

## Dry Run (Approach 2)
nums = [5,2,6,1], ranks {1:1, 2:2, 5:3, 6:4}.

| i | value (rank) | prefix(rank − 1) | answer | ranks in tree after |
|---|--------------|------------------|--------|---------------------|
| 3 | 1 (1) | 0 | 0 | {1} |
| 2 | 6 (4) | count ≤ 3 = 1 | 1 | {1,4} |
| 1 | 2 (2) | count ≤ 1 = 1 | 1 | {1,2,4} |
| 0 | 5 (3) | count ≤ 2 = 2 | 2 | {1,2,3,4} |

Result **[2,1,1,0]**.

## Edge Case Check
- Single element → [0]. ✅
- All equal → all 0 (strictly smaller). ✅
- Strictly decreasing → n−1, n−2, …, 0. ✅

## ⚠️ Pitfalls
- **Counting equal values:** query rank − 1, not rank; in merge sort take from the left on `<=`.
- **Losing the original positions in merge sort:** sort indices, not values.
- **Fenwick index 0:** ranks must start at 1.
- **Python `bisect` for insertion into a sorted list:** looks O(n log n) but `insort` is O(n) per insert.

## 🎯 What the Interviewer Wants
- Recognising "count of earlier/later smaller" as an order-statistics problem.
- Either BIT + compression or merge sort counting, with complexity and duplicates handled.

## Follow-ups
- **Count pairs with a[i] > 2·a[j]:** [LC 0493 Reverse Pairs](../04-0493-reverse-pairs/)
- **The Fenwick tree itself:** [LC 0307 Range Sum Query - Mutable](../01-0307-range-sum-query-mutable/)
- **Count range sums in [lo, hi]:** [LC 0327 Count of Range Sum](../05-0327-count-of-range-sum/)
