---
number: 47
title: Permutations II
difficulty: Medium
topic: Backtracking
pattern: Sort + used[] + skip equal neighbours whose twin is unused
link: https://leetcode.com/problems/permutations-ii/
lists: [Interview Extras]
followup_of: ["0046 Permutations"]
related: ["0046 Permutations", "0090 Subsets II", "0040 Combination Sum II"]
---

# 0047. Permutations II

## ⚡ 30-Second Summary
**Pattern:** LC 46 + the duplicate-skip rule
**Key insight:** Sort first so equal values sit together. Treat equal values as if they must be used **in order**: you may pick `nums[i]` only if its equal left neighbour `nums[i−1]` has already been used in the current path. So skip when `nums[i] == nums[i−1] && !used[i−1]`. Each distinct permutation is then generated exactly once.
**Go-to:** Sort + used[] + skip rule, O(n · n!) time, O(n) extra space

## Problem
Given numbers that may contain duplicates, return all **distinct** permutations, in any order. [LeetCode](https://leetcode.com/problems/permutations-ii/)

**Examples:**
```
Input:  nums = [1,1,2]
Output: [[1,1,2],[1,2,1],[2,1,1]]
Why:    3! = 6 orderings, but swapping the two 1s gives the same list, so only 3 are distinct.

Input:  nums = [1,2,3]
Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
Why:    No duplicates, so all 6 orderings are distinct.
```

**Constraints:**
- 1 ≤ n ≤ 8; values in [−10, 10].

## Hints
<details><summary>Hint 1</summary>
Run LC 46 on [1,1,2]. Where do the duplicates come from?
</details>
<details><summary>Hint 2</summary>
Choosing "the first 1" vs "the second 1" at the same position builds identical subtrees. How can you allow only one of them?
</details>
<details><summary>Hint 3</summary>
Sort. At each level, skip nums[i] if nums[i] == nums[i−1] and nums[i−1] is NOT used: that forces equal values to be placed left to right.
</details>

## Clarifying Questions
- Output order? (Any.)
- Can the input be modified (sorted)? (Yes, or sort a copy.)
- Size? (n ≤ 8, so up to 40320 permutations.)

## Example Walkthrough
[1,1,2] sorted: position 0 tries 1 (index 0), skips index 1 (an equal neighbour that's unused), tries 2. Under "1 first": the remaining choices are 1 (index 1, allowed since index 0 is used) and 2 → [1,1,2], [1,2,1]. Under "2 first" → [2,1,1].

## Approaches

### 1. All Permutations + Set: O(n · n!) time, O(n · n!) space
Generate all n! orderings, dedupe with a set. Wasteful when there are many duplicates.

### 2. Sort + used[] + Skip Rule ⭐ Go-to: O(n · n!) time (far less with duplicates), O(n) extra space
Never generates a duplicate in the first place.
**Why it's the go-to:** a one-line change to LC 46, and the same skip idea as LC 40 / LC 90. (A count-map version, which picks each distinct value per level, also works.)

## Dry Run (Approach 2)
Sorted [1a, 1b, 2] (a/b only label the two 1s).

| path | try | used | decision |
|------|-----|------|----------|
| [] | 1a | – | take |
| [1a] | 1b | 1a used | take → [1a,1b] → +2 → **[1,1,2]** |
| [1a] | 2 | – | take → +1b → **[1,2,1]** |
| [] | 1b | 1a unused | **skip** (would mirror the 1a branch) |
| [] | 2 | – | take → 1a, then 1b → **[2,1,1]** |

## Edge Case Check
- All equal ([2,2,2]) → exactly one permutation. ✅
- No duplicates → same as LC 46. ✅
- n = 1 → [[x]]. ✅

## ⚠️ Pitfalls
- **Forgetting to sort:** the skip rule only works when equal values are adjacent.
- **`used[i−1]` vs `!used[i−1]`:** both variants are correct, but `!used[i−1]` prunes much earlier. Know which one you wrote and why.
- **Pushing `path` itself:** C++ copies on `push_back`; in Python use `path[:]`.

## 🎯 What the Interviewer Wants
- Extending LC 46 with a principled dedupe (not a set).
- An explanation of why the skip rule yields each permutation once.

## Follow-ups
- **No duplicates:** [LC 0046 Permutations](../03-0046-permutations/)
- **Same skip rule for subsets:** [LC 0090 Subsets II](../08-0090-subsets-ii/)
- **Same skip rule for combinations:** [LC 0040 Combination Sum II](../09-0040-combination-sum-ii/)
