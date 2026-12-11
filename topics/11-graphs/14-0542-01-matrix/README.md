---
number: 542
title: 01 Matrix
difficulty: Medium
topic: Graphs
pattern: Multi-source BFS from all zeros
link: https://leetcode.com/problems/01-matrix/
lists: [Interview Extras]
followup_of: []
related: ["0286 Walls and Gates", "0994 Rotting Oranges", "1162 As Far from Land as Possible"]
---

# 0542. 01 Matrix

## ⚡ 30-Second Summary
**Pattern:** Multi-source BFS
**Key insight:** Don't search outward from each 1. Push **every 0** into the queue at distance 0 and run one BFS. Each cell is first reached from its nearest zero, so its first assigned distance is final. Alternatively, two DP sweeps (top-left → bottom-right, then the reverse) also give O(mn).
**Go-to:** Multi-source BFS, O(mn) time, O(mn) space

## Problem
Given a binary matrix, return a matrix where each cell holds the distance (4-directional steps) to the nearest 0. [LeetCode](https://leetcode.com/problems/01-matrix/)

**Examples:**
```
Input:  mat = [[0,0,0],[0,1,0],[0,0,0]]
Output: [[0,0,0],[0,1,0],[0,0,0]]
Why:    The only 1 touches a 0.

Input:  mat = [[0,0,0],[0,1,0],[1,1,1]]
Output: [[0,0,0],[0,1,0],[1,2,1]]
Why:    The bottom-middle 1 is two steps from the nearest 0.
```

**Constraints:**
- 1 ≤ m·n ≤ 10⁴; at least one 0 exists.

## Hints
<details><summary>Hint 1</summary>
BFS from one 1 finds its nearest 0. Doing that for every 1 is too slow. Can you reverse the direction?
</details>
<details><summary>Hint 2</summary>
Start from the zeros instead. What if they all start at the same time?
</details>
<details><summary>Hint 3</summary>
Queue every 0 with distance 0 and mark every 1 as unknown. Pop a cell; each unknown neighbour gets distance + 1 and is pushed. The first assignment is the shortest.
</details>

## Clarifying Questions
- 4-directional distance? (Yes.)
- Is there always a 0? (Yes, guaranteed.)
- Modify the input in place? (Allowed; the code here builds a new matrix.)

## Example Walkthrough
Example 2: the queue starts with the 7 zeros. Round 1 reaches (1,1), (2,0) and (2,2) → 1. Round 2 reaches (2,1) → 2.

## Approaches

### 1. BFS from Each 1: O((mn)²) time, O(mn) space
Independent BFS until a 0 is found. Too slow for 10⁴ cells in the worst case.

### 2. Multi-source BFS ⭐ Go-to: O(mn) time, O(mn) space
All zeros are sources; each cell is enqueued once.
**Why it's the go-to:** the standard technique (same as Rotting Oranges / Walls and Gates), linear time.

### 3. Two-pass DP: O(mn) time, O(1) extra space
Pass 1 (top-left → bottom-right): dist = min(dist, up + 1, left + 1). Pass 2 (bottom-right → top-left): with down and right. The nearest 0 is reached through some monotone direction pair, which the two passes cover.

## Dry Run (Approach 2)
mat = [[0,0,0],[0,1,0],[1,1,1]], "?" = unknown.

| round | cells assigned | dist |
|-------|----------------|------|
| 0 | all seven 0s | 0 |
| 1 | (1,1), (2,0), (2,2) | 1 |
| 2 | (2,1) | **2** |

## Edge Case Check
- All zeros → all zeros. ✅
- A single 0 in a corner → Manhattan-like distances spreading out. ✅
- A 1 × 1 matrix [[0]] → [[0]]. ✅

## ⚠️ Pitfalls
- **Marking visited when popping instead of when pushing:** cells get enqueued repeatedly.
- **Using 0 as "unvisited" for 1-cells:** 0 is a real distance. Use −1 or ∞.
- **Two-pass DP with INT_MAX:** `INT_MAX + 1` overflows; use a large but safe value like m + n.

## 🎯 What the Interviewer Wants
- Multi-source BFS instead of per-cell BFS.
- Bonus: the two-pass DP with O(1) extra space.

## Follow-ups
- **Same BFS, gates as sources:** [LC 0286 Walls and Gates](../13-0286-walls-and-gates/)
- **Multi-source BFS counting rounds:** [LC 0994 Rotting Oranges](../12-0994-rotting-oranges/)
- **Maximise the distance instead:** [LC 1162 As Far from Land as Possible](../15-1162-as-far-from-land-as-possible/)
