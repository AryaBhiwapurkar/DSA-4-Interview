---
number: 442
title: Find All Duplicates in an Array
difficulty: Medium
topic: Arrays & Hashing
pattern: Index as hash (sign marking)
link: https://leetcode.com/problems/find-all-duplicates-in-an-array/
lists: [Interview Extras]
followup_of: ["0448 Find All Numbers Disappeared in an Array"]
related: ["0448 Find All Numbers Disappeared in an Array", "0041 First Missing Positive", "0287 Find the Duplicate Number"]
---

# 0442. Find All Duplicates in an Array

## ⚡ 30-Second Summary
**Pattern:** Use the array itself as the hash set
**Key insight:** Values are in 1..n, so every value v has its own slot `v − 1`. Visit each value and flip the sign of its slot. If the slot is **already negative**, v was seen before, so it's a duplicate. Use `abs()` when reading, because earlier flips may have made the current value negative.
**Go-to:** Sign marking, O(n) time, O(1) extra space

## Problem
Given an array of n integers in the range 1..n where each value appears once or twice, return every value that appears twice, in O(n) time and constant extra space. [LeetCode](https://leetcode.com/problems/find-all-duplicates-in-an-array/)

**Examples:**
```
Input:  nums = [4,3,2,7,8,2,3,1]
Output: [2,3]
Why:    2 and 3 are the only values seen twice.

Input:  nums = [1,1,2]
Output: [1]
Why:    1 shows up twice.

Input:  nums = [1]
Output: []
Why:    A single value can't repeat.
```

**Constraints:**
- 1 ≤ n ≤ 10⁵; 1 ≤ nums[i] ≤ n; each value appears at most twice.
- O(n) time and O(1) extra space (the output doesn't count).

## Hints
<details><summary>Hint 1</summary>
A hash set solves it in O(n) space. Where could you store "seen" without extra memory?
</details>
<details><summary>Hint 2</summary>
Every value v maps to a unique index v − 1. Can you leave a mark at that index without losing the value stored there?
</details>
<details><summary>Hint 3</summary>
Mark by negating nums[|v| − 1]. Before negating, if it's already negative, |v| is a duplicate. Always read values with abs().
</details>

## Clarifying Questions
- Are values guaranteed to be in 1..n? (Yes; this is what makes the index trick work.)
- Can a value appear three times? (No, at most twice.)
- Can I modify the input? (Yes here; restore signs afterwards if the caller needs it.)
- Does the output order matter? (No.)

## Example Walkthrough
Example 1: visit 4 → negate index 3; 3 → index 2; 2 → index 1; 7 → index 6; 8 → index 7. Then 2 again: index 1 is already negative → 2 is a duplicate. Then 3: index 2 is negative → 3 is a duplicate. Finally 1 → index 0. Result [2,3].

## Approaches

### 1. Hash Set: O(n) time, O(n) space
Add each value to a set; if it's already there, record it.

### 2. Sign Marking ⭐ Go-to: O(n) time, O(1) extra space
Negate `nums[|v| − 1]` on first sight; a negative slot on the second sight means duplicate.
**Why it's the go-to:** it meets the constant-space requirement in one pass and is short to code.

## Dry Run (Approach 2)
nums = [1,1,2].

| i | v = \|nums[i]\| | slot v − 1 | nums[slot] before | action | nums after |
|---|----------------|------------|-------------------|--------|-----------|
| 0 | 1 | 0 | 1 | negate | [−1,1,2] |
| 1 | 1 | 0 | −1 | already negative → **add 1** | [−1,1,2] |
| 2 | 2 | 1 | 1 | negate | [−1,−1,2] |

Result [1].

## Edge Case Check
- n = 1 → []. ✅
- Every value duplicated, e.g. [1,1,2,2] → [1,2]. ✅
- No duplicates (a permutation) → []. ✅

## ⚠️ Pitfalls
- **Reading a negated value as an index:** use `abs(nums[i])`; an earlier step may have flipped it.
- **Off by one:** value v lives at index v − 1, not v.
- **Mutating the input silently:** if the caller needs the array, restore with a final `abs` pass.

## 🎯 What the Interviewer Wants
- Seeing that the value range 1..n lets indices act as hash buckets.
- O(1) extra space, with the abs() detail handled.

## Follow-ups
- **Values that never appear:** [LC 0448 Find All Numbers Disappeared in an Array](../13-0448-find-all-numbers-disappeared-in-an-array/)
- **Read-only array, one duplicate:** [LC 0287 Find the Duplicate Number](../../06-linked-list/21-0287-find-the-duplicate-number/)
- **Same index trick with out-of-range values:** [LC 0041 First Missing Positive](../47-0041-first-missing-positive/)
- **One value duplicated and one missing:** LC 0645 Set Mismatch (not added yet)
