---
number: 174
title: Dungeon Game
difficulty: Hard
topic: 2-D DP
pattern: Backward grid DP: min health needed to enter each cell
link: https://leetcode.com/problems/dungeon-game/
lists: [Interview Extras]
followup_of: ["0064 Minimum Path Sum"]
related: ["0064 Minimum Path Sum", "0741 Cherry Pickup", "0931 Minimum Falling Path Sum"]
---

# 0174. Dungeon Game

## ⚡ 30-Second Summary
**Pattern:** Grid DP filled from the **goal** backwards
**Key insight:** Going forwards you'd need to track two things (current health and the lowest point so far), and neither alone decides the best path. Going backwards there's one clean quantity: `need[r][c]` = minimum health needed when **entering** (r, c) to survive to the end. `need = max(1, min(need_right, need_down) − dungeon[r][c])`.
**Go-to:** Backward DP with one row, O(mn) time, O(n) space

## Problem
A knight starts at the top-left of a grid and must reach the princess at the bottom-right, moving only right or down. Each cell adds (potion) or subtracts (demon) health; health must stay ≥ 1 at all times. Return the minimum starting health. [LeetCode](https://leetcode.com/problems/dungeon-game/)

**Examples:**
```
Input:  dungeon = [[-2,-3,3],[-5,-10,1],[10,30,-5]]
Output: 7
Why:    Right, right, down, down: health 7 → 5 → 2 → 5 → 6 → 1, never below 1.

Input:  dungeon = [[0]]
Output: 1
Why:    Nothing happens; you just need to be alive.
```

**Constraints:**
- 1 ≤ m, n ≤ 200; values in [−1000, 1000].

## Hints
<details><summary>Hint 1</summary>
Why does a forward DP on "max health so far" fail? Try a path with a big early potion and a later huge demon.
</details>
<details><summary>Hint 2</summary>
Reverse the question: how much health must you have when you step into a cell, given what's needed after it?
</details>
<details><summary>Hint 3</summary>
need[r][c] = max(1, min(need of right, need of down) − d[r][c]), with the cells past the goal set to 1 and everything else off-grid to ∞. Answer need[0][0].
</details>

## Clarifying Questions
- Does the start and the goal cell's value count? (Yes, both.)
- Health must be strictly positive? (≥ 1 at every moment.)
- Only right / down moves? (Yes.)

## Example Walkthrough
Bottom-right −5: need 6. Cell above it (1): need max(1, 6 − 1) = 5. Cell left of goal (30): max(1, 6 − 30) = 1. Working back to the start gives 7.

## Approaches

### 1. Binary Search on Starting Health + Forward Check: O(mn · log S) time, O(mn) space
For a start value h, forward DP of the max health reachable while staying ≥ 1; find the smallest h that reaches the goal.

### 2. Backward DP ⭐ Go-to: O(mn) time, O(n) space
**Why it's the go-to:** one pass, the expected insight, and the code is short.

## Dry Run (Approach 2)
dungeon = [[-2,-3,3],[-5,-10,1],[10,30,-5]], need table built from the bottom-right.

| r \ c | 0 | 1 | 2 |
|-------|---|---|---|
| 2 | min(∞,1)−10 → 1 | min(∞,6)−30 → 1 | goal: 1−(−5) = 6 |
| 1 | min(1,11)+5 = 6 | min(1,5)+10 = 11 | min(6,∞)−1 = 5 |
| 0 | min(6,5)+2 = **7** | min(11,2)+3 = 5 | min(5,∞)−3 = 2 |

(Each cell: max(1, min(down, right) − value); `→ 1` marks the clamp.)

## Edge Case Check
- Single cell, negative v → 1 − v. ✅
- All potions → 1. ✅
- A big potion **after** a deep demon doesn't help you survive the demon; the backward DP respects that order. ✅

## ⚠️ Pitfalls
- **Forward DP on remaining health:** greedy and wrong.
- **Forgetting max(1, …):** need can't drop below 1 even after a big potion.
- **Off-grid sentinel:** use ∞ except for the two "virtual" neighbours of the goal, which are 1.

## 🎯 What the Interviewer Wants
- Explaining why the DP must go backwards.
- Correct boundary handling and O(n) space.

## Follow-ups
- **Forward min-sum on the same moves:** [LC 0064 Minimum Path Sum](../03-0064-minimum-path-sum/)
- **Two walkers at once:** [LC 0741 Cherry Pickup](../29-0741-cherry-pickup/)
- **Three parents per cell:** [LC 0931 Minimum Falling Path Sum](../04-0931-minimum-falling-path-sum/)
