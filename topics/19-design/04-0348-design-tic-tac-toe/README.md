---
number: 348
title: Design Tic-Tac-Toe
difficulty: Medium
topic: Design
pattern: Per-line counters, +1 for player 1 and −1 for player 2
link: https://leetcode.com/problems/design-tic-tac-toe/
lists: [Interview Extras]
followup_of: []
related: ["0794 Valid Tic-Tac-Toe State", "1275 Find Winner on a Tic Tac Toe Game", "0036 Valid Sudoku"]
---

# 0348. Design Tic-Tac-Toe

## ⚡ 30-Second Summary
**Pattern:** Running counters per line
**Key insight:** A player wins when some row, column or diagonal holds n of their marks. Moves are always valid, so you don't need the board: keep one counter per row, per column and for the two diagonals. Add +1 for player 1 and −1 for player 2. A counter reaching ±n means that line is full of one player's marks.
**Go-to:** Counters, O(1) per move, O(n) space

## Problem
(LeetCode Premium.) Design an n × n tic-tac-toe game. `move(row, col, player)` places the player's mark (always on an empty cell, and no moves come after a win) and returns 0 if nobody has won yet, or the winning player (1 or 2). [LeetCode](https://leetcode.com/problems/design-tic-tac-toe/)

**Examples:**
```
Input:  ["TicTacToe","move","move","move","move","move","move","move"]
        [[3],[0,0,1],[0,2,2],[2,2,1],[1,1,2],[2,0,1],[1,0,2],[2,1,1]]
Output: [null,0,0,0,0,0,0,1]
Why:    Player 1's last move completes the bottom row (2,0), (2,1), (2,2).
```

**Constraints:**
- 2 ≤ n ≤ 100; player is 1 or 2; every move is on an empty cell; at most n² calls.

## Hints
<details><summary>Hint 1</summary>
After a move at (r, c), which lines could have just become complete?
</details>
<details><summary>Hint 2</summary>
Only row r, column c, and the diagonals if (r, c) lies on them. Can you know if a line is full of one player without looking at its cells?
</details>
<details><summary>Hint 3</summary>
Keep a signed counter per row, per column, diag and anti-diag: +1 for player 1, −1 for player 2. After updating, check whether any of the touched counters has |value| == n.
</details>

## Clarifying Questions
- Are moves guaranteed valid (empty cell, game not over)? (Yes.)
- Board size? (n × n, n up to 100.)
- Win condition? (A full row, column or one of the two main diagonals.)

## Example Walkthrough
Counters for n = 3: player 1 adds +1, player 2 adds −1. Bottom row: (2,2) by P1 → row2 = 1; (2,0) by P1 → row2 = 2; (2,1) by P1 → row2 = 3 = n → return 1.

## Approaches

### 1. Store the Board, Check Lines: O(n) per move, O(n²) space
Place the mark, then scan row r, column c, and the diagonals if (r, c) is on them.

### 2. Line Counters ⭐ Go-to: O(1) per move, O(n) space
`rows[r] += d; cols[c] += d; if r == c: diag += d; if r + c == n − 1: anti += d`, with d = ±1.
**Why it's the go-to:** O(1) per move, and the sign trick removes the need to store who owns what.

## Dry Run (Approach 2)
n = 2, the anti-diagonal is (0,1) and (1,0).

| move | d | rows | cols | diag | anti | result |
|------|---|------|------|------|------|--------|
| (0,1) P1 | +1 | [1,0] | [0,1] | 0 | 1 | 0 |
| (1,1) P2 | −1 | [1,−1] | [0,0] | −1 | 1 | 0 |
| (1,0) P1 | +1 | [1,0] | [1,0] | −1 | **2** | **1** |

## Edge Case Check
- Centre cell of an odd board lies on both diagonals → update both. ✅
- Mixed line (both players) → counter can't reach ±n. ✅
- n = 2 → any two same-player cells in a line win. ✅

## ⚠️ Pitfalls
- **Using one counter per line without a sign:** you can't tell P1 + P2 marks from n marks by one player.
- **Anti-diagonal test:** it's `r + c == n − 1`, not `r == n − 1 − r`.
- **Checking only `== n`:** player 2 reaches −n; compare `abs(x) == n`.
- **Forgetting the centre** on odd n belongs to both diagonals (two independent `if`s, not `else if`).

## 🎯 What the Interviewer Wants
- Starting from O(n) board checking, then the O(1) counters.
- The ±1 encoding and the diagonal conditions.
- Extensions: k-in-a-row on a big board needs a different approach (scan outwards from the move).

## Follow-ups
- **Validate a given board state:** LC 0794 Valid Tic-Tac-Toe State (not added yet)
- **Winner from a move list:** LC 1275 Find Winner on a Tic Tac Toe Game (not added yet)
- **Per-row / column / box bookkeeping:** [LC 0036 Valid Sudoku](../../01-arrays-hashing/21-0036-valid-sudoku/)
