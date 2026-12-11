---
number: 1345
title: Jump Game IV
difficulty: Hard
topic: Graphs
pattern: BFS over indices with value buckets, cleared after first use
link: https://leetcode.com/problems/jump-game-iv/
lists: [Interview Extras]
followup_of: ["1306 Jump Game III"]
related: ["1306 Jump Game III", "0045 Jump Game II", "0127 Word Ladder"]
---

# 1345. Jump Game IV

## ⚡ 30-Second Summary
**Pattern:** Unweighted shortest path → BFS, with a shared-edge optimisation
**Key insight:** Every move costs 1, so BFS from index 0 gives the fewest steps. The "teleport" edges between equal values can make the graph O(n²) (e.g. all values equal). Fix: group indices by value, and after you expand a value's bucket **once, clear it**. Any later index with that value would only lead to indices already queued at an earlier or equal level.
**Go-to:** BFS + clear each value bucket after use, O(n) time, O(n) space

## Problem
From index i you may jump to i + 1, i − 1, or any j with arr[j] == arr[i] (j ≠ i). Starting at index 0, return the minimum number of jumps to reach the last index. [LeetCode](https://leetcode.com/problems/jump-game-iv/)

**Examples:**
```
Input:  arr = [100,-23,-23,404,100,23,23,23,3,404]
Output: 3
Why:    0 → 4 (both 100), 4 → 3 (step left), 3 → 9 (both 404).

Input:  arr = [7]
Output: 0
Why:    Already at the last index.

Input:  arr = [7,6,9,6,9,6,9,7]
Output: 1
Why:    Index 0 and the last index both hold 7.
```

**Constraints:**
- 1 ≤ n ≤ 5·10⁴; values in [−10⁸, 10⁸].

## Hints
<details><summary>Hint 1</summary>
All moves have the same cost. Which shortest-path algorithm fits?
</details>
<details><summary>Hint 2</summary>
BFS, using a map value → indices for the teleports. What happens with 5·10⁴ copies of the same value?
</details>
<details><summary>Hint 3</summary>
Each bucket would be scanned again for every index in it (O(n²)). After expanding a bucket the first time, erase it: everything in it is already queued at the best level.
</details>

## Clarifying Questions
- Can I jump outside the array? (No, stay within 0..n−1.)
- n = 1? (Answer 0.)
- Are values small enough for an array index? (No, they range to ±10⁸; use a hash map.)

## Example Walkthrough
Example 1: level 0 = {0}. Level 1 = {1, 4} (step right, and the other 100). Level 2 = {2, 3, 5} (from 1: index 2 by step and also by value −23; from 4: 3 and 5). Level 3 reaches 9 from 3 via 404. Answer 3.

## Approaches

### 1. BFS, Buckets Kept: O(n²) worst case time, O(n) space
Plain BFS using the value → indices map, never clearing it. Correct, but with all-equal values every pop scans the whole bucket.

### 2. BFS, Clear Each Bucket After Use ⭐ Go-to: O(n) time, O(n) space
Same BFS; after expanding arr[i]'s bucket, erase it.
**Why it's the go-to:** each index enters the queue once and each bucket is scanned once, so it is linear.

## Dry Run (Approach 2)
arr = [7,6,9,6,9,6,9,7]

| level | pop | neighbours via ±1 | neighbours via value | queue additions |
|-------|-----|-------------------|----------------------|-----------------|
| 0 | 0 (7) | 1 | 7 (last index) | 1, 7 → bucket 7 cleared |
| 1 | 1 (6) | 2 | 3, 5 | ... |
| 1 | 7 | target reached | | answer **1** |

(Most implementations check the target when pushing, returning 1 as soon as index 7 is queued.)

## Edge Case Check
- n = 1 → 0. ✅
- All values equal → 1 jump (0 → n−1), and the bucket is scanned only once. ✅
- Strictly distinct values → only ±1 moves → n − 1 jumps. ✅

## ⚠️ Pitfalls
- **Not clearing buckets:** TLE on inputs like 50 000 copies of one value.
- **Marking visited on pop:** duplicates flood the queue; mark when pushing.
- **Forgetting i − 1:** sometimes the best path steps backwards first (Example 1 does 4 → 3).

## 🎯 What the Interviewer Wants
- Recognising BFS on an implicit graph of indices.
- Spotting the O(n²) blow-up from dense equal-value edges and the bucket-clearing fix, with the argument why it stays correct.

## Follow-ups
- **Reachability only, jumps of ±arr[i]:** [LC 1306 Jump Game III](../16-1306-jump-game-iii/)
- **Greedy fewest jumps with forward ranges:** [LC 0045 Jump Game II](../../15-greedy/06-0045-jump-game-ii/)
- **Shared-bucket edges on words (wildcard patterns):** [LC 0127 Word Ladder](../31-0127-word-ladder/)
