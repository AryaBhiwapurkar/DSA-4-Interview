---
number: 37
title: Sudoku Solver
difficulty: Hard
topic: Backtracking
pattern: Fill empty cells in order; row/column/box bitmasks for O(1) checks
link: https://leetcode.com/problems/sudoku-solver/
lists: [Interview Extras]
followup_of: ["0036 Valid Sudoku"]
related: ["0036 Valid Sudoku", "0051 N-Queens", "0079 Word Search"]
---

# 0037. Sudoku Solver

## ⚡ 30-Second Summary
**Pattern:** Constraint backtracking (same shape as N-Queens)
**Key insight:** List the empty cells. For the next empty cell, try each digit not already used in its row, column or 3×3 box; recurse; undo on failure. Keep three arrays of 9-bit masks (`rows`, `cols`, `boxes`) so checking and undoing a digit is O(1). Box index = `(r/3)*3 + c/3`.
**Go-to:** Backtracking with bitmasks, O(9^E) worst case (E = empty cells), O(E) space

## Problem
Fill a 9×9 sudoku board in place so that every row, column and 3×3 box contains each digit 1–9 exactly once. Empty cells are '.'. The puzzle has exactly one solution. [LeetCode](https://leetcode.com/problems/sudoku-solver/)

**Examples:**
```
Input:  board =
  53..7.... / 6..195... / .98....6. / 8...6...3 / 4..8.3..1 / 7...2...6 / .6....28. / ...419..5 / ....8..79
Output:
  534678912 / 672195348 / 198342567 / 859761423 / 426853791 / 713924856 / 961537284 / 287419635 / 345286179
Why:    The unique completion that satisfies every row, column and box.
```

**Constraints:**
- 9×9 board, digits or '.'; exactly one solution is guaranteed.

## Hints
<details><summary>Hint 1</summary>
How would you fill it by hand if you were allowed to guess and erase?
</details>
<details><summary>Hint 2</summary>
Pick an empty cell, try a digit that doesn't clash, move on; on a dead end, erase and try the next digit. How do you check "doesn't clash" quickly?
</details>
<details><summary>Hint 3</summary>
Keep, for each row, column and box, which digits are used (a set or a 9-bit mask). Placing or removing a digit updates three masks; a dead end returns false up the recursion.
</details>

## Clarifying Questions
- Unique solution guaranteed? (Yes; stop at the first one found.)
- Modify in place? (Yes; the function returns nothing.)
- Is the given board valid? (Yes.)

## Example Walkthrough
First empty cell (0,2): row 0 has 5,3,7; column 2 has 8; box 0 has 5,3,6,9,8. Candidates 1, 2, 4. Try 1 → continue with (0,3) … backtrack when some cell has no candidates.

## Approaches

### 1. Backtracking, Scan to Validate: O(9^E · 27) time, O(E) space
Same search; each candidate is validated by scanning its row, column and box (27 cells).

### 2. Backtracking with Bitmasks ⭐ Go-to: O(9^E) worst case, O(E) space
O(1) checks via `rows[r] | cols[c] | boxes[b]`.
**Why it's the go-to:** same code size, much faster. Bonus: choose the empty cell with the fewest candidates (MRV) to cut the search dramatically.

## Dry Run (Approach 2)
Cell (0,2) in the example.

| mask | digits used |
|------|-------------|
| rows[0] | 3, 5, 7 |
| cols[2] | 8 |
| boxes[0] | 3, 5, 6, 8, 9 |
| union | 3, 5, 6, 7, 8, 9 → candidates **1, 2, 4** |

The solver tries 1, 2, 4 in order; the final solution has 4 there.

## Edge Case Check
- Board already full → zero empties → return true immediately. ✅
- Few clues (hard puzzles) → plain order can be slow; MRV fixes it. ✅

## ⚠️ Pitfalls
- **Box index:** `(r / 3) * 3 + c / 3`, not `r / 3 + c / 3`.
- **Not undoing all three masks** (and the board cell) on backtrack.
- **Continuing after success:** return true up the stack the moment the last cell is filled, or later "undo" steps erase the solution.
- **Python: rebinding `board`** instead of mutating `board[r][c]`: the caller's board doesn't change.

## 🎯 What the Interviewer Wants
- Clean backtracking with place / recurse / undo.
- O(1) validity checks; MRV as a bonus optimisation.

## Follow-ups
- **Only validate:** [LC 0036 Valid Sudoku](../../01-arrays-hashing/21-0036-valid-sudoku/)
- **Same constraint-placement shape:** [LC 0051 N-Queens](../15-0051-n-queens/)
- **Grid backtracking with undo:** [LC 0079 Word Search](../12-0079-word-search/)
