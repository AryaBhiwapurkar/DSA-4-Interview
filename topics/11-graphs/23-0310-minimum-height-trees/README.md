---
number: 310
title: Minimum Height Trees
difficulty: Medium
topic: Graphs
pattern: Peel leaves layer by layer (topological trimming) to find the centre
link: https://leetcode.com/problems/minimum-height-trees/
lists: [Interview Extras]
followup_of: []
related: ["0207 Course Schedule", "0261 Graph Valid Tree", "0543 Diameter of Binary Tree"]
---

# 0310. Minimum Height Trees

## ⚡ 30-Second Summary
**Pattern:** Kahn-style BFS on leaves (degree 1) of an undirected tree
**Key insight:** The best roots are the centre of the tree, i.e. the middle of its longest path. There are always 1 or 2 of them. Remove all current leaves at once, which may turn their neighbours into new leaves, and repeat until ≤ 2 nodes remain. Those are the answers. It works like burning the tree from the outside in.
**Go-to:** Leaf trimming, O(n) time, O(n) space

## Problem
Given a tree of n nodes (as an edge list), return every node that, when chosen as the root, gives the minimum possible tree height. [LeetCode](https://leetcode.com/problems/minimum-height-trees/)

**Examples:**
```
Input:  n = 4, edges = [[1,0],[1,2],[1,3]]
Output: [1]
Why:    Rooted at the hub 1, the height is 1; any other root gives height 2.

Input:  n = 6, edges = [[3,0],[3,1],[3,2],[3,4],[5,4]]
Output: [3,4]
Why:    The longest path 0-3-4-5 has two middle nodes, 3 and 4.
```

**Constraints:**
- 1 ≤ n ≤ 2·10⁴; the input is a valid tree (n − 1 edges, connected).

## Hints
<details><summary>Hint 1</summary>
Trying every root with BFS is O(n²). Where on the longest path should a good root sit?
</details>
<details><summary>Hint 2</summary>
In the middle. How many middle nodes can a path have?
</details>
<details><summary>Hint 3</summary>
One or two. Repeatedly delete all leaves (degree-1 nodes), updating neighbour degrees, until at most 2 nodes remain; they are the answers.
</details>

## Clarifying Questions
- Is it guaranteed to be a tree? (Yes.)
- n = 1? (Answer [0]; there are no edges.)
- Output order? (Any.)

## Example Walkthrough
Example 2: leaves 0, 1, 2, 5 → remove them (remaining 2 nodes: 3 and 4) → answer [3, 4].

## Approaches

### 1. BFS from Every Node: O(n²) time, O(n) space
Compute the height for each root; keep the minimum. Too slow at 2·10⁴ only in the worst case, but a fine baseline.

### 2. Leaf Trimming ⭐ Go-to: O(n) time, O(n) space
Degree array + queue of leaves; peel layers while remaining > 2.
**Why it's the go-to:** linear, and the same queue mechanics as topological sort.

## Dry Run (Approach 2)
n = 6, edges [[3,0],[3,1],[3,2],[3,4],[5,4]]. Degrees: 3 → 4, 4 → 2, others → 1.

| remaining | leaves removed | degree updates | new leaves |
|-----------|----------------|----------------|------------|
| 6 | 0, 1, 2, 5 | 3: 4 → 1, 4: 2 → 1 | 3, 4 |
| 2 | stop | – | **[3, 4]** |

## Edge Case Check
- n = 1 → [0]. ✅
- n = 2 → both nodes. ✅
- A star → its hub. ✅
- A path of even length → two middle nodes. ✅

## ⚠️ Pitfalls
- **Stopping when the queue holds ≤ 2 nodes** instead of when the **remaining count** ≤ 2: wrong for stars.
- **Forgetting n = 1** (no leaves with degree 1).
- **Removing leaves one at a time** without layering: you must peel a whole layer before deciding to stop.

## 🎯 What the Interviewer Wants
- The centre-of-tree insight (at most 2 answers).
- Leaf-trimming BFS in O(n).

## Follow-ups
- **The same queue mechanics on a DAG:** [LC 0207 Course Schedule](../20-0207-course-schedule/)
- **Check that the input is a tree:** [LC 0261 Graph Valid Tree](../27-0261-graph-valid-tree/)
- **Longest path in a tree:** [LC 0543 Diameter of Binary Tree](../../07-trees/12-0543-diameter-of-binary-tree/)
