---
number: 493
title: Reverse Pairs
difficulty: Hard
topic: Advanced Data Structures
pattern: Merge sort counting with a two-pointer pass between sorted halves
link: https://leetcode.com/problems/reverse-pairs/
lists: [Interview Extras]
followup_of: ["0315 Count of Smaller Numbers After Self"]
related: ["0315 Count of Smaller Numbers After Self", "0148 Sort List", "0327 Count of Range Sum"]
---

# 0493. Reverse Pairs

## ⚡ 30-Second Summary
**Pattern:** Modified merge sort (inversion counting)
**Key insight:** Count pairs i < j with `nums[i] > 2·nums[j]`. In merge sort, every cross pair has i in the left half and j in the right half, and both halves are already **sorted**. For each left value, a pointer into the right half only moves forward, so counting all cross pairs is O(n) per level. Count first, then merge. Total O(n log n). Use 64-bit for `2·nums[j]`.
**Go-to:** Merge sort counting, O(n log n) time, O(n) space

## Problem
Count the pairs of indices (i, j) with i < j and `nums[i] > 2 * nums[j]`. [LeetCode](https://leetcode.com/problems/reverse-pairs/)

**Examples:**
```
Input:  nums = [1,3,2,3,1]
Output: 2
Why:    Both 3s are more than twice the final 1.

Input:  nums = [2,4,3,5,1]
Output: 3
Why:    4, 3 and 5 are each more than twice the final 1.
```

**Constraints:**
- 1 ≤ n ≤ 5·10⁴ (O(n²) is too slow); values span the full 32-bit range, so 2·x overflows int.

## Hints
<details><summary>Hint 1</summary>
This is like counting inversions with a stricter condition. Which sorting algorithm naturally sees every (left, right) pair?
</details>
<details><summary>Hint 2</summary>
In merge sort, cross pairs have i in the left half and j in the right half. Once both halves are sorted, how cheaply can you count them?
</details>
<details><summary>Hint 3</summary>
For each left value in increasing order, advance a pointer j over the right half while left > 2·right[j]; add j. The pointer never moves back. Then merge as usual.
</details>

## Clarifying Questions
- Strictly greater than twice? (Yes.)
- Negative numbers? (Yes; the merge sort argument still holds since both halves are sorted.)
- Overflow? (2·x needs 64-bit in C++/Go.)

## Example Walkthrough
[2,4,3,5,1] splits into [2,4] | [3,5,1]. Left half: 2 > 8? no → 0. Right half: [5] vs [1] gives 5 > 2 → 1; [3] vs [1,5] gives 3 > 2 → 1. Cross, [2,4] vs sorted [1,3,5]: 2 > 2? no; 4 > 2·1 → 1. Total 0 + 2 + 1 = 3.

## Approaches

### 1. Brute Force: O(n²) time, O(1) space
Check every pair.

### 2. Merge Sort Counting ⭐ Go-to: O(n log n) time, O(n) space
**Why it's the go-to:** the classic answer; the count is one extra loop on top of merge sort.

### 3. Fenwick Tree over Compressed 2·x: O(n log n) time, O(n) space
Right to left: count inserted values 2·nums[j] that are < nums[i], then insert 2·nums[i]. Needs compression of all 2·x values.

## Dry Run (Approach 2)
nums = [1,3,2,3,1], split [1,3] | [2,3,1].

| merge step | left (sorted) | right (sorted) | cross pairs |
|------------|---------------|----------------|-------------|
| [1] + [3] | [1] | [3] | 1 > 6? 0 |
| [3] + [1] | [3] | [1] | 3 > 2 → 1 |
| [2] + [1,3] | [2] | [1,3] | 2 > 2? 0 |
| [1,3] + [1,2,3] | [1,3] | [1,2,3] | 1: none; 3 > 2·1 → 1 |

Total **2**.

## Edge Case Check
- Single element → 0. ✅
- All values = INT_MAX → 0 (no overflow with 64-bit). ✅
- Negatives: [−5,−5] → −5 > −10 → 1. ✅

## ⚠️ Pitfalls
- **Overflow in `2 * nums[j]`** (C++/Go): cast to `long long` first.
- **Counting during the merge itself:** the merge compares a[i] ≤ a[j], the count needs a[i] > 2·a[j]; do two separate passes.
- **Resetting the pointer** for each left element makes it O(n²) per level.

## 🎯 What the Interviewer Wants
- Seeing the inversion-count structure and why sorted halves make the count linear.
- Overflow awareness.

## Follow-ups
- **Per-element counts:** [LC 0315 Count of Smaller Numbers After Self](../03-0315-count-of-smaller-numbers-after-self/)
- **Merge sort on a linked list:** [LC 0148 Sort List](../../06-linked-list/24-0148-sort-list/)
- **Range-sum pairs via merge sort:** [LC 0327 Count of Range Sum](../05-0327-count-of-range-sum/)
