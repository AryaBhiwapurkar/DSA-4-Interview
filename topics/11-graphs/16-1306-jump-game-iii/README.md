---
number: 1306
title: Jump Game III
difficulty: Medium
topic: Graphs
pattern: Reachability on an implicit graph (index → i ± arr[i])
link: https://leetcode.com/problems/jump-game-iii/
lists: [Interview Extras]
followup_of: ["0055 Jump Game"]
related: ["0055 Jump Game", "0045 Jump Game II", "1345 Jump Game IV"]
---

# 1306. Jump Game III

## ⚡ 30-Second Summary
**Pattern:** BFS/DFS reachability with a visited set
**Key insight:** Each index has at most two outgoing edges: `i + arr[i]` and `i − arr[i]`. The question is whether any index with value 0 is reachable from `start`. Run BFS from start, marking indices visited (each one is processed once), and stop when you pop a 0.
**Go-to:** BFS, O(n) time, O(n) space

## Problem
From index i you may jump to `i + arr[i]` or `i − arr[i]` (staying in bounds). Starting at `start`, can you reach any index whose value is 0? [LeetCode](https://leetcode.com/problems/jump-game-iii/)

**Examples:**
```
Input:  arr = [4,2,3,0,3,1,2], start = 5
Output: true
Why:    5 → 4 → 1 → 3 (value 0).

Input:  arr = [4,2,3,0,3,1,2], start = 0
Output: true
Why:    0 → 4 → 1 → 3.

Input:  arr = [3,0,2,1,2], start = 2
Output: false
Why:    From 2 you can only bounce between 2, 4 and 0; index 1 is never reached.
```

**Constraints:**
- 1 ≤ n ≤ 5·10⁴; 0 ≤ arr[i] < n.

## Hints
<details><summary>Hint 1</summary>
Draw each index as a node. How many edges leave it?
</details>
<details><summary>Hint 2</summary>
Two. Now it's a plain reachability question. What stops you from looping forever?
</details>
<details><summary>Hint 3</summary>
A visited set. BFS from start; if you pop an index with arr[i] == 0 return true; push unvisited in-bounds i ± arr[i].
</details>

## Clarifying Questions
- Any zero counts? (Yes, any index with value 0.)
- Can jumps go out of bounds? (No: those moves aren't allowed.)
- Can I modify arr to mark visited? (Possible, e.g. negate it; the code here uses a separate array.)

## Example Walkthrough
Example 3: start 2 (value 2) → 0 or 4. 0 (value 3) → 3 (value 1) → 2, 4. 4 (value 2) → 2. Reached set {0, 2, 3, 4}; none has value 0, since the only 0 is at index 1 → false.

## Approaches

### 1. Recursive DFS: O(n) time, O(n) recursion depth
Mark and recurse into both jumps. Elegant, but depth can reach 5·10⁴ (Python's recursion limit is 1000).

### 2. BFS ⭐ Go-to: O(n) time, O(n) space
Queue + visited array.
**Why it's the go-to:** same complexity, no recursion-depth risk.

## Dry Run (Approach 2)
arr = [4,2,3,0,3,1,2], start = 5.

| pop | value | push |
|-----|-------|------|
| 5 | 1 | 6, 4 |
| 6 | 2 | (8 out), 4 already queued |
| 4 | 3 | (7 out), 1 |
| 1 | 2 | 3, (−1 out) |
| 3 | **0** | → **true** |

## Edge Case Check
- arr[start] == 0 → true immediately. ✅
- No zero in arr → false. ✅
- Cycles (2 ↔ 4) → visited set stops them. ✅

## ⚠️ Pitfalls
- **No visited set:** infinite loop on cycles.
- **Recursion depth in Python** on long chains: use BFS or an explicit stack.
- **Bounds:** check both `0 ≤ i ± arr[i] < n`.

## 🎯 What the Interviewer Wants
- Seeing the array as a graph and running a standard traversal.
- Cycle handling with a visited set.

## Follow-ups
- **Forward jumps up to arr[i] (greedy):** [LC 0055 Jump Game](../../15-greedy/05-0055-jump-game/)
- **Minimum number of jumps:** [LC 0045 Jump Game II](../../15-greedy/06-0045-jump-game-ii/)
- **Teleports between equal values (BFS):** [LC 1345 Jump Game IV](../33-1345-jump-game-iv/)
