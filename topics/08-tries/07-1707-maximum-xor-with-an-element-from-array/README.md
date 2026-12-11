---
number: 1707
title: Maximum XOR With an Element From Array
difficulty: Hard
topic: Tries
pattern: Offline queries sorted by limit + binary trie
link: https://leetcode.com/problems/maximum-xor-with-an-element-from-array/
lists: [Interview Extras]
followup_of: ["0421 Maximum XOR of Two Numbers in an Array"]
related: ["0421 Maximum XOR of Two Numbers in an Array", "0208 Implement Trie (Prefix Tree)", "1851 Minimum Interval to Include Each Query"]
---

# 1707. Maximum XOR With an Element From Array

## ⚡ 30-Second Summary
**Pattern:** Answer queries offline in increasing order of their limit, growing a binary trie
**Key insight:** The limit `m` is what breaks plain 0421. Sort the numbers and the queries by `m`; before answering a query, insert every number ≤ m into the binary trie. Then the usual greedy walk (take the opposite bit whenever it exists) gives the best XOR among exactly the allowed numbers.
**Go-to:** Offline sort + binary trie, O((n + q)·(log + 30)) time, O(30·n) space

## Problem
Given `nums` and queries `[x, m]`, answer each query with the maximum `x XOR nums[j]` over elements `nums[j] ≤ m`, or -1 if no element is ≤ m. [LeetCode](https://leetcode.com/problems/maximum-xor-with-an-element-from-array/)

**Examples:**
```
Input:  nums = [0,1,2,3,4], queries = [[3,1],[1,3],[5,6]]
Output: [3,3,7]
Why:    3 can use 0 or 1 (3^0 = 3); 1 can use 0..3 (1^2 = 3); 5 can use all (5^2 = 7).

Input:  nums = [5,2,4,6,6,3], queries = [[12,4],[8,1],[6,3]]
Output: [15,-1,5]
Why:    12^3 = 15 is best among {2,3,4}; nothing is ≤ 1; 6^3 = 5 beats 6^2 = 4.
```

**Constraints:**
- 1 ≤ n, q ≤ 10⁵, values < 2³⁰, so O(n·q) is too slow and 30 bits suffice.

## Hints
<details><summary>Hint 1</summary>
Without the limit this is 0421 (binary trie, greedy on opposite bits). What makes the limit awkward?
</details>
<details><summary>Hint 2</summary>
You'd like the trie to contain only numbers ≤ m. Is there an order in which to answer the queries so the trie only ever grows?
</details>
<details><summary>Hint 3</summary>
Sort nums; sort query indices by m. For each query, insert nums while nums[i] ≤ m, then walk the trie from bit 29 down, preferring the opposite bit of x. Empty trie → -1.
</details>

## Clarifying Questions
- Return answers in the original query order? (Yes, so remember indices.)
- Values range? (Up to 10⁹ < 2³⁰, so 30 bits per number.)
- Online or offline? (All queries known up front, so offline is allowed.)

## Example Walkthrough
Example 2: sorted nums = [2,3,4,5,6,6]. Queries by m: [8,1] → insert nothing → -1. [6,3] → insert 2, 3 → best 6^3 = 5. [12,4] → insert 4 → best 12^3 = 15. Answers back in order: [15,-1,5].

## Approaches

### 1. Brute Force: O(n·q) time, O(1) extra
For each query, scan all nums ≤ m and keep the best XOR.

### 2. Offline Sort + Binary Trie ⭐ Go-to: O(n log n + q log q + 30(n + q)) time, O(30n) space
Sort both by limit; insert as the limit grows; greedy walk per query.
**Why it's the go-to:** reuses 0421 directly; the offline trick is one sort and one pointer. (An online alternative stores the minimum value under each trie node and refuses branches whose minimum exceeds m.)

## Dry Run (Approach 2)
Query [6, 3] with the trie holding {2 = 010, 3 = 011} (3 bits shown).

| bit | x bit | want | exists? | go | xor so far |
|-----|-------|------|---------|----|------------|
| 2 | 1 | 0 | yes (both start with 0) | 0 | 100 |
| 1 | 1 | 0 | no (both have 1) | 1 | 100 |
| 0 | 0 | 1 | yes (3) | 1 | 101 = **5** |

## Edge Case Check
- m smaller than every number → -1. ✅
- Duplicates in nums → inserted twice, harmless. ✅
- x = 0 → returns the largest allowed number. ✅

## ⚠️ Pitfalls
- **Answering in sorted order but returning unsorted:** store results by original index.
- **Re-building the trie per query:** that's O(n·q·30); the pointer must only move forward.
- **Fewer than 30 bits:** values up to 10⁹ need bit 29.
- **Forgetting the empty-trie case:** return -1 before walking.

## 🎯 What the Interviewer Wants
- Recognising 0421 plus a constraint, and the offline sorting trick to handle it.
- Clean binary-trie code (two children per node, greedy walk).

## Follow-ups
- **No limit:** [LC 0421 Maximum XOR of Two Numbers in an Array](../05-0421-maximum-xor-of-two-numbers-in-an-array/)
- **The basic trie:** [LC 0208 Implement Trie (Prefix Tree)](../01-0208-implement-trie-prefix-tree/)
- **Same "sort queries offline" trick with a heap:** [LC 1851 Minimum Interval to Include Each Query](../../16-intervals/16-1851-minimum-interval-to-include-each-query/)
