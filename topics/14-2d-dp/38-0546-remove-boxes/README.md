---
number: 546
title: Remove Boxes
difficulty: Hard
topic: 2-D Dynamic Programming
pattern: Interval DP with an extra dimension: (i, j, k) = boxes equal to box i already attached on the left
link: https://leetcode.com/problems/remove-boxes/
lists: [Interview Extras]
followup_of: ["0664 Strange Printer"]
related: ["0664 Strange Printer", "0312 Burst Balloons", "1000 Minimum Cost to Merge Stones"]
---

# 0546. Remove Boxes

## ⚡ 30-Second Summary
**Pattern:** Interval DP whose state carries "what's glued to the left"
**Key insight:** dp(i, j) alone isn't enough: removing a middle part can bring two equal-coloured groups together, and the bigger a group is when removed, the more it scores (k² grows quadratically). So add `k` = how many boxes of colour `boxes[i]` are already waiting to be removed together with box i. Either remove box i with its k friends now (`(k+1)² + dp(i+1, j, 0)`), or clear `i+1..m−1` first so box i joins a later equal box m (`dp(i+1, m−1, 0) + dp(m, j, k+1)`).
**Go-to:** 3-D memo dp(i, j, k), O(n⁴) time, O(n³) space

## Problem
Boxes of different colours sit in a row. Removing a run of k adjacent same-coloured boxes scores k². Repeat until the row is empty; return the maximum score. [LeetCode](https://leetcode.com/problems/remove-boxes/)

**Examples:**
```
Input:  boxes = [1,3,2,2,2,3,4,3,1]
Output: 23
Why:    Remove 2,2,2 (9), then 4 (1), then 3,3,3 (9), then 1,1 (4): 9 + 1 + 9 + 4 = 23.

Input:  boxes = [1,1,1]
Output: 9
Why:    One run of three: 3².

Input:  boxes = [1]
Output: 1
Why:    A single box scores 1.
```

**Constraints:**
- 1 ≤ n ≤ 100; colours 1..100.

## Hints
<details><summary>Hint 1</summary>
Why is removing groups as soon as they form not optimal? Look at the two 1s at the ends of example 1.
</details>
<details><summary>Hint 2</summary>
dp(i, j) can't tell whether box i will later be merged with something. What extra number describes the left context of box i?
</details>
<details><summary>Hint 3</summary>
k = count of boxes equal to boxes[i] glued to its left. Either cash in (k+1)² now and solve i+1..j, or pick a later m with boxes[m] == boxes[i], clear i+1..m−1 first, and carry k+1 into dp(m, j).
</details>

## Clarifying Questions
- Must the removed boxes be adjacent? (Yes, a contiguous run of one colour.)
- Can I remove part of a run? (Allowed, but never better than waiting to remove the whole run.)
- n up to 100: is O(n⁴) acceptable? (Yes with memo; most states are never visited.)

## Example Walkthrough
Example 1: the greedy "remove the biggest run first" removes 2,2,2 (9). Then removing 4 joins the 3s into a run of three (9) instead of scoring them separately, and finally the two 1s meet (4). The DP finds this by letting the first 3 "wait" for the later 3s (k grows) while the parts between them are cleared.

## Approaches

### 1. Brute Force over Board States: exponential time and space
Try removing every maximal run, recurse on the new row, memoise on the whole remaining row. Correct, but the number of rows explodes; useful only to check the DP on small inputs.

### 2. 3-D Memo dp(i, j, k) ⭐ Go-to: O(n⁴) time, O(n³) space
First absorb any run of boxes equal to boxes[i] (moving i right, increasing k), then take the better of "remove now" and "join a later equal box m".
**Why it's the go-to:** it's the standard solution; the absorb step keeps it fast enough in practice.

## Dry Run (Approach 2)
boxes = [1,2,1], call dp(0, 2, 0).

| call | option | value |
|------|--------|------:|
| dp(0,2,0) | remove box 0 now: 1² + dp(1,2,0) | 1 + 2 = 3 |
| dp(1,2,0) | remove 2, then 1 | 1 + 1 = 2 |
| dp(0,2,0) | join box 2 (also colour 1): dp(1,1,0) + dp(2,2,1) | 1 + 4 = 5 |
| dp(2,2,1) | box 2 plus 1 glued box: 2² | 4 |
| result | max(3, 5) | **5** |

## Edge Case Check
- Single box → 1. ✅
- All the same colour → n². ✅
- All different → n (each scores 1). ✅

## ⚠️ Pitfalls
- **Greedy removal** (biggest run first, or immediately): fails whenever clearing a middle part merges two runs.
- **2-D state dp(i, j):** loses the information about glued boxes; you need k.
- **Memo key after absorbing:** store the result under the original (i, k), or memo hits miss.
- **Memory in C++:** 100³ ints is 4 MB as one flat vector; `int memo[100][100][100]` on the stack overflows.

## 🎯 What the Interviewer Wants
- Seeing why dp(i, j) is insufficient and inventing the extra parameter k.
- Clean recurrence with the two choices, plus the absorb optimisation.

## Follow-ups
- **Interval DP where the first char's stroke extends:** [LC 0664 Strange Printer](../36-0664-strange-printer/)
- **Interval DP choosing the last item:** [LC 0312 Burst Balloons](../34-0312-burst-balloons/)
- **Interval DP with k-way merges:** [LC 1000 Minimum Cost to Merge Stones](../37-1000-minimum-cost-to-merge-stones/)
