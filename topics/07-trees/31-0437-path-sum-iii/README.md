---
number: 437
title: Path Sum III
difficulty: Medium
topic: Trees
pattern: Prefix sums + hashmap along the root-to-node path (with undo)
link: https://leetcode.com/problems/path-sum-iii/
lists: [Interview Extras]
followup_of: ["0113 Path Sum II"]
related: ["0560 Subarray Sum Equals K", "0112 Path Sum", "0113 Path Sum II"]
---

# 0437. Path Sum III

## ⚡ 30-Second Summary
**Pattern:** LC 560 (subarray sum = k) on every root-to-node path
**Key insight:** A downward path ending at node x sums to target exactly when `prefix(x) − prefix(ancestor) = target`. Keep a count map of the prefix sums on the current root-to-node path, seeded with {0: 1}. At each node add `count[cur − target]`, then recurse. Remove cur from the map on the way back up, so sibling branches never see it.
**Go-to:** Prefix-sum hashmap DFS with backtracking, O(n) time, O(h) space

## Problem
Count the paths whose values sum to targetSum. A path can start and end at any nodes, but it must go downwards (parent to child). [LeetCode](https://leetcode.com/problems/path-sum-iii/)

**Examples:**
```
Input:  root = [10,5,-3,3,2,null,11,3,-2,null,1], targetSum = 8
Output: 3
Why:    5→3, 5→2→1 and -3→11 each sum to 8.

Input:  root = [5,4,8,11,null,13,4,7,2,null,null,5,1], targetSum = 22
Output: 3
Why:    5→4→11→2, 5→8→4→5 and 4→11→7.
```

**Constraints:**
- 0 ≤ n ≤ 1000; values in [−10⁹, 10⁹]: path sums overflow 32-bit ints.

## Hints
<details><summary>Hint 1</summary>
On a single array, how do you count subarrays with sum k in O(n)?
</details>
<details><summary>Hint 2</summary>
Prefix sums + a hashmap of how often each prefix has appeared (LC 560). In a tree, which prefixes are "before" a node?
</details>
<details><summary>Hint 3</summary>
Only the ancestors on the current path. DFS carrying the running sum; add count[cur − target]; increment count[cur]; recurse; decrement count[cur] before returning. Seed {0: 1}.
</details>

## Clarifying Questions
- Must a path go downwards? (Yes, never up then down.)
- Can a path be a single node? (Yes.)
- Values up to 10⁹: do sums need 64-bit? (Yes.)

## Example Walkthrough
Example 1, path 10 → 5 → 3: prefix sums 10, 15, 18. At node 3 (prefix 18): 18 − 8 = 10 is in the map (from node 10), so the path 5 → 3 counts. The two other answers are found the same way on their own branches.

## Approaches

### 1. Start a Path at Every Node: O(n²) worst (O(n log n) balanced), O(h) space
For each node, count the downward paths starting there that hit the target (a DFS carrying the remaining sum). Simple double recursion.

### 2. Prefix-sum Hashmap with Backtracking ⭐ Go-to: O(n) time, O(h) space
One DFS; the map holds only the prefixes on the current path.
**Why it's the go-to:** linear, and it shows you can carry LC 560 over to trees, which is what the question is testing.

## Dry Run (Approach 2)
Example 1 (target 8), map seeded {0: 1}.

| node | prefix | prefix − 8 in map? | count | map adds |
|------|--------|--------------------|-------|----------|
| 10 | 10 | 2: no | 0 | 10 |
| 5 | 15 | 7: no | 0 | 15 |
| 3 | 18 | 10: yes (×1) | 1 | 18 |
| 3 (leaf) | 21 | 13: no | 1 | 21, then undone |
| −2 (leaf) | 16 | 8: no | 1 | undone |
| 2 | 17 | 9: no | 1 | 17 |
| 1 | 18 | 10: yes | 2 | |
| −3 | 7 | −1: no | 2 | 7 (15–18 were undone) |
| 11 | 18 | 10: yes | **3** | |

## Edge Case Check
- Empty tree → 0. ✅
- Zeros (`[0,0]`, target 0) → [0], [0], [0,0] = 3: counts > 1 in the map matter. ✅
- Chain of 10⁹ values, target 0 → 0. In int the sums wrap around and give false matches; use 64-bit. ✅

## ⚠️ Pitfalls
- **Not undoing the map entry** on the way back: a prefix from one branch leaks into its sibling.
- **Forgetting the {0: 1} seed:** misses paths that start at the root.
- **int overflow in C++:** the classic test (a chain of 10⁹ values) wraps around and gives wrong counts. Use `long long`.
- **Checking the map after inserting cur:** with target 0, every node would match itself.

## 🎯 What the Interviewer Wants
- The O(n²) double recursion first, then the LC 560 reduction.
- Backtracking the map correctly.
- Overflow awareness.

## Follow-ups
- **The array version:** [LC 0560 Subarray Sum Equals K](../../01-arrays-hashing/30-0560-subarray-sum-equals-k/)
- **Root-to-leaf only, list the paths:** [LC 0113 Path Sum II](../29-0113-path-sum-ii/)
- **Root-to-leaf, yes/no:** [LC 0112 Path Sum](../08-0112-path-sum/)
