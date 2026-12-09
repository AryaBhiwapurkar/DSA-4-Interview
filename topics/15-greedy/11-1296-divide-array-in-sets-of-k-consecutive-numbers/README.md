---
number: 1296
title: Divide Array in Sets of K Consecutive Numbers
difficulty: Medium
topic: Greedy
pattern: Smallest remaining value must start a group
link: https://leetcode.com/problems/divide-array-in-sets-of-k-consecutive-numbers/
lists: [Interview Extras]
followup_of: ["0846 Hand of Straights"]
related: ["0846 Hand of Straights", "0659 Split Array into Consecutive Subsequences"]
---

# 1296. Divide Array in Sets of K Consecutive Numbers

## ⚡ 30-Second Summary
**Pattern:** Greedy on sorted counts (identical to LC 846)
**Key insight:** The smallest value left can't be in the middle of any group, so it **must** start one: x, x+1, …, x+k−1. Remove `c = count[x]` copies of each of those at once; if any has fewer than c, fail. Repeat in increasing order.
**Go-to:** Sorted counts, O(n log n) time, O(n) space

## Problem
Decide whether an integer array can be split into groups of exactly k consecutive numbers, using every element once. [LeetCode](https://leetcode.com/problems/divide-array-in-sets-of-k-consecutive-numbers/)

**Examples:**
```
Input:  nums = [1,2,3,3,4,4,5,6], k = 4
Output: true
Why:    [1,2,3,4] and [3,4,5,6].

Input:  nums = [3,2,1,2,3,4,3,4,5,9,10,11], k = 3
Output: true
Why:    [1,2,3], [2,3,4], [3,4,5], [9,10,11].

Input:  nums = [1,2,3,4], k = 3
Output: false
Why:    4 elements can't form groups of 3.
```

**Constraints:**
- 1 ≤ k ≤ n ≤ 10⁵; values up to 10⁹ (so no counting array over values).

## Hints
<details><summary>Hint 1</summary>
Look at the smallest number. Which group positions can it take?
</details>
<details><summary>Hint 2</summary>
Only the first. So its group is forced. What's left is the same problem on a smaller input.
</details>
<details><summary>Hint 3</summary>
Count values, walk distinct values in sorted order. For value x with c = count[x] > 0, subtract c from count[x..x+k−1]; if any goes negative, return false.
</details>

## Clarifying Questions
- Must all elements be used? (Yes.)
- Is n % k ≠ 0 an instant false? (Yes, check it first.)
- Large values? (Up to 10⁹, so use a hashmap, not an array.)

## Example Walkthrough
Example 1: counts {1:1,2:1,3:2,4:2,5:1,6:1}. x = 1, c = 1 → remove 1,2,3,4 → {3:1,4:1,5:1,6:1}. x = 3, c = 1 → remove 3,4,5,6 → empty → true.

## Approaches

### 1. Sorted Counts ⭐ Go-to: O(n log n) time, O(n) space
Sort distinct values; process each with the "remove c copies of the next k values" rule.
**Why it's the go-to:** short, obviously correct, and matches 846.

### 2. Run-start Trick: O(n · k) time without sorting, O(n) space
For any x, walk back while x − 1 is present to find the start of its run, then process forward from there. Avoids sorting, but harder to get right.

## Dry Run (Approach 1)
nums = [3,2,1,2,3,4,3,4,5,9,10,11], k = 3 → counts {1:1,2:2,3:3,4:2,5:1,9:1,10:1,11:1}.

| x | c | subtract from | counts after (non-zero) |
|---|---|---------------|-------------------------|
| 1 | 1 | 1,2,3 | {2:1,3:2,4:2,5:1,9:1,10:1,11:1} |
| 2 | 1 | 2,3,4 | {3:1,4:1,5:1,9:1,10:1,11:1} |
| 3 | 1 | 3,4,5 | {9:1,10:1,11:1} |
| 9 | 1 | 9,10,11 | {} → **true** |

## Edge Case Check
- n % k ≠ 0 → false immediately. ✅
- k = 1 → always true. ✅
- Duplicates forming parallel groups ([1,1,2,2,3,3], k = 3) → c = 2 handles both at once. ✅

## ⚠️ Pitfalls
- **Decrementing one copy at a time:** correct but O(n · k) with repeated scanning; subtract c at once.
- **C++ `map[x + j]` inserts** missing keys with 0; that's fine here because we immediately check `< c`.
- **Skipping the `n % k` check** wastes work (the loop still returns false, but later).

## 🎯 What the Interviewer Wants
- The "smallest must start a group" argument.
- Sorted map / sorted distinct keys with bulk subtraction.

## Follow-ups
- **Identical problem:** [LC 0846 Hand of Straights](../10-0846-hand-of-straights/)
- **Groups of length ≥ 3, any length:** [LC 0659 Split Array into Consecutive Subsequences](../12-0659-split-array-into-consecutive-subsequences/)
