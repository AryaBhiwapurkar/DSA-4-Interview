---
number: 773
title: Sliding Puzzle
difficulty: Hard
topic: Graphs
pattern: BFS over board states encoded as strings
link: https://leetcode.com/problems/sliding-puzzle/
lists: [Interview Extras]
followup_of: ["0752 Open the Lock"]
related: ["0752 Open the Lock", "0127 Word Ladder", "0847 Shortest Path Visiting All Nodes"]
---

# 0773. Sliding Puzzle

## ⚡ 30-Second Summary
**Pattern:** Shortest path in an implicit state graph
**Key insight:** Each board configuration is a node, and sliding a tile into the blank is an edge. A 2 × 3 board has only 6! = 720 states, so plain **BFS** from the start state finds the fewest moves. Flatten the board into a 6-char string such as `"412503"`. Precompute which indices are adjacent to each blank position, swap to get neighbours, and track visited states in a set. If BFS exhausts all states without reaching `"123450"`, return −1. Half of all permutations are unreachable.
**Go-to:** BFS on string states, O(6! · 6) time, O(6!) space

## Problem
A 2 × 3 board holds tiles 1–5 and a blank (0). A move swaps the blank with a 4-directionally adjacent tile. Return the minimum number of moves to reach `[[1,2,3],[4,5,0]]`, or −1 if impossible. [LeetCode](https://leetcode.com/problems/sliding-puzzle/)

**Examples:**
```
Input:  board = [[1,2,3],[4,0,5]]
Output: 1
Why:    Slide 5 left into the blank and the board is solved.

Input:  board = [[1,2,3],[5,4,0]]
Output: -1
Why:    4 and 5 are swapped; that odd permutation can never be fixed by legal moves.

Input:  board = [[4,1,2],[5,0,3]]
Output: 5
Why:    The blank has to travel around the board; BFS finds that 5 moves is the minimum.
```

**Constraints:**
- board is 2 × 3 and holds a permutation of 0..5.

## Hints
<details><summary>Hint 1</summary>
Treat each whole board as one node. What are its neighbours, and what's the shortest number of edges to the goal?
</details>
<details><summary>Hint 2</summary>
How many states are there in total? Is BFS over all of them affordable?
</details>
<details><summary>Hint 3</summary>
Encode boards as 6-char strings. Precompute, for each blank index, the indices it can swap with ({1,3}, {0,2,4}, {1,5}, {0,4}, {1,3,5}, {2,4}). BFS from the start with a visited set; return the level when "123450" is popped, else −1.
</details>

## Clarifying Questions
- Board size fixed at 2 × 3? (Yes; the same idea works for 3 × 3 with 9!/2 reachable states.)
- Is the start ever already solved? (Possible; answer 0.)
- Moves are swaps with the blank only? (Yes, 4-directional.)

## Example Walkthrough
Example 3, start "412503" (blank at index 4):
- Level 1: blank swaps with 1, 3 or 5 → "402513", "412053", "412530".
- … BFS keeps expanding level by level until "123450" appears at level 5.

## Approaches

### 1. BFS on String States ⭐ Go-to: O(6! · 6) time, O(6!) space
Visited set + queue of (state, moves).
**Why it's the go-to:** the state space is tiny, so BFS is optimal and short to write.

### 2. A* with Manhattan Heuristic: O(6! · log 6!) time worst case, O(6!) space
Priority = moves so far + Σ Manhattan distance of each tile to its goal cell. The heuristic never overestimates, so the first time the goal is popped its cost is optimal. It explores far fewer states on larger puzzles (3 × 3, 4 × 4), but for 2 × 3 it's overkill.

## Dry Run (Approach 1)
Example 1, start "123405" (blank at index 4).

| level | popped | neighbours (blank swaps) | goal? |
|-------|--------|--------------------------|-------|
| 0 | 123405 | 103425, 123045, 123450 | 123450 is the goal |

The goal is first generated at level 1, so the answer is **1**.

## Edge Case Check
- Already solved → 0. ✅
- Unreachable parity → BFS empties → −1. ✅
- Blank in a corner vs middle → adjacency table handles both. ✅

## ⚠️ Pitfalls
- **Recomputing neighbours with 2-D index math every time:** error-prone; a fixed adjacency table for the 6 positions is cleaner.
- **Forgetting the visited set:** the blank can bounce back and forth forever.
- **Returning the level at push vs pop inconsistently:** count moves the same way for the start (0) and the goal.

## 🎯 What the Interviewer Wants
- Modelling configurations as graph nodes and recognising BFS.
- Bounding the state space (720) to justify the brute-force search.
- Bonus: the parity argument for −1, and A* for bigger boards.

## Follow-ups
- **Same BFS over lock states:** [LC 0752 Open the Lock](../19-0752-open-the-lock/)
- **States = (node, visited set):** [LC 0847 Shortest Path Visiting All Nodes](../35-0847-shortest-path-visiting-all-nodes/)
- **BFS over words:** [LC 0127 Word Ladder](../31-0127-word-ladder/)
