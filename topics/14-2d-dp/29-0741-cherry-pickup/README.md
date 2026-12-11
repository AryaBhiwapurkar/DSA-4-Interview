---
number: 741
title: Cherry Pickup
difficulty: Hard
topic: 2-D Dynamic Programming
pattern: Two walkers moving together: DP over (step, r1, r2), count a shared cell once
link: https://leetcode.com/problems/cherry-pickup/
lists: [Interview Extras]
followup_of: ["0064 Minimum Path Sum"]
related: ["0064 Minimum Path Sum", "0174 Dungeon Game", "1463 Cherry Pickup II"]
---

# 0741. Cherry Pickup

## ⚡ 30-Second Summary
**Pattern:** Grid DP with two simultaneous paths
**Key insight:** A trip down to (n−1, n−1) and back up is the same as **two people walking down at the same time**. After t steps both are on the anti-diagonal r + c = t, so the state is just (t, r1, r2) (columns follow as c = t − r). Each step, add both cells' cherries, but only once if they stand on the same cell. Greedy (take the best path, then the best of what's left) is wrong.
**Go-to:** Memo DFS on (r1, c1, r2), O(n³) time, O(n³) space (bottom-up with a rolling layer: O(n²) space)

## Problem
In an n × n grid of 0 (empty), 1 (cherry) and −1 (thorn), go from the top-left to the bottom-right moving right/down, then come back moving left/up, through non-thorn cells. Each cherry is collected once. Return the maximum cherries, or 0 if no round trip exists. [LeetCode](https://leetcode.com/problems/cherry-pickup/)

**Examples:**
```
Input:  grid = [[0,1,-1],[1,0,-1],[1,1,1]]
Output: 5
Why:    Down the left column and along the bottom (4 cherries), back up through the middle picking the last one.

Input:  grid = [[1,1,-1],[1,-1,1],[-1,1,1]]
Output: 0
Why:    Thorns block every route from the start to the end.
```

**Constraints:**
- 1 ≤ n ≤ 50; grid[0][0] and grid[n−1][n−1] are not thorns.

## Hints
<details><summary>Hint 1</summary>
Why does "best path down, clear it, best path back" fail? Can you think of the return trip differently?
</details>
<details><summary>Hint 2</summary>
Reverse the return trip: it's a second path from the top-left down. Move both paths one step at a time. What do they have in common after t steps?
</details>
<details><summary>Hint 3</summary>
Both satisfy r + c = t, so (r1, c1, r2) fixes c2. Recurse over the 4 move combinations, add grid of both cells (once if equal), −∞ for thorns or out of bounds; answer = max(0, result).
</details>

## Clarifying Questions
- Is the start cell guaranteed free? (Yes, both corners are not thorns.)
- If no round trip exists, return 0? (Yes.)
- Does a cherry count twice if both trips pass it? (No, once.)

## Example Walkthrough
Example 1: one walker goes down the left column and along the bottom (4 cherries); the other goes (0,1) → (1,1) → (2,1) → (2,2), adding the cherry at (0,1). The cells (2,1) and (2,2) are shared, so they count once: 5. Greedy happens to find 5 here too, but on the 7 × 7 grid in the solution files it gets fewer than 15: its best first path takes the centre column and leaves the scattered cherries unreachable for one more path.

## Approaches

### 1. Memo DFS on (r1, c1, r2) ⭐ Go-to: O(n³) time, O(n³) space
`dfs(r1, c1, r2)` with `c2 = r1 + c1 − r2` returns the best cherries from these two positions to the end. Try the 4 combinations of (down/right) × (down/right).
**Why it's the go-to:** the state and transitions fall straight out of the "two walkers" idea; memo handles the order of evaluation.

### 2. Step-indexed Bottom-up DP: O(n³) time, O(n²) space
Loop t = 1..2n−2, keeping `dp[r1][r2]` for the current step only; each state takes the best of the 4 previous (r1 or r1−1, r2 or r2−1). Same recurrence, less memory.

## Dry Run (Approach 2)
Example 1. A state is (r1, r2) on diagonal t; −1 marks blocked or unreachable.

| t | free cells on diagonal | best state | value |
|---|------------------------|-----------|------:|
| 0 | (0,0) | (0,0) | 0 |
| 1 | (0,1)=1, (1,0)=1 | walkers split: (0,1) | 2 |
| 2 | (1,1)=0, (2,0)=1 ((0,2) is a thorn) | (1,2) | 3 |
| 3 | (2,1)=1 ((1,2) is a thorn) | (2,2), both on (2,1): counted once | 4 |
| 4 | (2,2)=1 | (2,2) | **5** |

## Edge Case Check
- n = 1 → grid[0][0]. ✅
- No path at all → every final state is −∞ → 0. ✅
- Both walkers on the same cell → its cherry counted once. ✅

## ⚠️ Pitfalls
- **Greedy two passes:** the best first path can block a better combined route; you need both paths together.
- **Double counting** when r1 == r2 (then c1 == c2 too).
- **Forgetting to clamp:** an impossible trip returns −∞ from the DP; the answer is max(0, result).
- **C++ memo sentinel vs −∞:** keep "not computed" (e.g. INT_MIN) distinct from "blocked" (e.g. −10⁹).

## 🎯 What the Interviewer Wants
- Explaining why greedy fails, and reframing the round trip as two simultaneous walks.
- The state reduction to (t, r1, r2) and correct handling of the shared cell.

## Follow-ups
- **One path, min cost:** [LC 0064 Minimum Path Sum](../03-0064-minimum-path-sum/)
- **Grid DP with a running constraint:** [LC 0174 Dungeon Game](../28-0174-dungeon-game/)
- **Two robots both starting on the top row:** LC 1463 Cherry Pickup II (not added yet)
