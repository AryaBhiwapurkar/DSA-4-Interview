---
number: 827
title: Making A Large Island
difficulty: Hard
topic: Graphs
pattern: Label islands with ids + sizes, then try each 0 against distinct neighbour ids
link: https://leetcode.com/problems/making-a-large-island/
lists: [Interview Extras]
followup_of: ["0695 Max Area of Island"]
related: ["0695 Max Area of Island", "0200 Number of Islands", "0305 Number of Islands II"]
---

# 0827. Making A Large Island

## ⚡ 30-Second Summary
**Pattern:** Precompute components, then evaluate each candidate in O(1)
**Key insight:** Flipping a 0 joins the islands around it. First flood-fill every island, writing an id (2, 3, …) into its cells and recording `size[id]`. Then for each 0, collect the **distinct** ids among its 4 neighbours and compute `1 + sum of their sizes`. Without the dedupe, an island touching the 0 from two sides would be counted twice. If there is no 0 at all, the answer is n².
**Go-to:** Label + evaluate, O(n²) time, O(n²) space

## Problem
In an n × n binary grid you may change at most one 0 to 1. Return the size of the largest island (4-directionally connected 1s) you can get. [LeetCode](https://leetcode.com/problems/making-a-large-island/)

**Examples:**
```
Input:  grid = [[1,0],[0,1]]
Output: 3
Why:    Flipping either 0 joins both single cells: 1 + 1 + 1.

Input:  grid = [[1,1],[1,0]]
Output: 4
Why:    Flipping the last 0 fills the grid.

Input:  grid = [[1,1],[1,1]]
Output: 4
Why:    No 0 to flip; the whole grid is already one island.
```

**Constraints:**
- 1 ≤ n ≤ 500 (250k cells), so the solution must be linear in cells.

## Hints
<details><summary>Hint 1</summary>
Try flipping each 0 and flood-filling. Why is that too slow?
</details>
<details><summary>Hint 2</summary>
Each flood is O(n²), giving O(n⁴). Can you compute every island's size once and reuse it?
</details>
<details><summary>Hint 3</summary>
Label each island with an id and store its size. For each 0, sum the sizes of the distinct ids around it, plus 1. Take the max (and the largest existing island, in case there is no 0).
</details>

## Clarifying Questions
- Must you flip a 0? (At most one; with no 0s the answer is n².)
- 4-directional connectivity? (Yes.)
- Size? (n ≤ 500, so recursion depth in DFS can reach 250k: use iterative.)

## Example Walkthrough
Example 1: island ids A = {(0,0)} size 1, B = {(1,1)} size 1. Cell (0,1) touches A and B → 1 + 1 + 1 = 3.

## Approaches

### 1. Flip Each 0 and Flood-fill: O(n⁴) time, O(n²) space
For each 0, set it to 1, measure the island containing it, revert.

### 2. Label Islands, Then Evaluate Each 0 ⭐ Go-to: O(n²) time, O(n²) space
One labelling pass plus one evaluation pass.
**Why it's the go-to:** linear, and the "precompute component sizes" trick is reusable.

## Dry Run (Approach 2)
grid = [[1,0,1],[0,0,0],[1,1,0]]: ids A = {(0,0)} 1, B = {(0,2)} 1, C = {(2,0),(2,1)} 2.

| zero cell | distinct neighbour ids | total |
|-----------|------------------------|-------|
| (0,1) | A, B | 3 |
| (1,0) | A, C | **4** |
| (1,1) | C | 3 |
| (2,2) | C | 3 |

## Edge Case Check
- All 1s → n². ✅
- All 0s → 1. ✅
- An island wrapping around a 0 from two sides → counted once thanks to the id set. ✅

## ⚠️ Pitfalls
- **Double counting the same island** from two neighbours of the 0: dedupe ids.
- **Ids 0 and 1 clash with cell values:** start labels at 2.
- **Recursive flood fill on 250k cells:** stack overflow in Python (and risky in C++). Use an explicit stack/queue.
- **Forgetting the no-zero case:** return the biggest island (n²).

## 🎯 What the Interviewer Wants
- Avoiding repeated flood fills by labelling components once.
- The dedupe detail and the edge cases.

## Follow-ups
- **Largest island without flipping:** [LC 0695 Max Area of Island](../03-0695-max-area-of-island/)
- **Count islands:** [LC 0200 Number of Islands](../02-0200-number-of-islands/)
- **Islands added over time (Union-Find):** [LC 0305 Number of Islands II](../29-0305-number-of-islands-ii/)
