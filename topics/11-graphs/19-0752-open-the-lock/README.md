---
number: 752
title: Open the Lock
difficulty: Medium
topic: Graphs
pattern: BFS over an implicit state graph (10⁴ lock states)
link: https://leetcode.com/problems/open-the-lock/
lists: [Interview Extras]
followup_of: []
related: ["0127 Word Ladder", "0433 Minimum Genetic Mutation", "0773 Sliding Puzzle"]
---

# 0752. Open the Lock

## ⚡ 30-Second Summary
**Pattern:** Shortest path in an unweighted implicit graph → BFS
**Key insight:** Each 4-digit combination is a node (10⁴ of them). Each node has 8 neighbours: turn one of 4 wheels up or down, wrapping 9 ↔ 0. Deadends are blocked nodes. BFS from "0000" gives the minimum number of turns to reach the target. Put the deadends into the visited set up front.
**Go-to:** BFS, O(10⁴ · 8 · 4) time, O(10⁴) space

## Problem
A lock has 4 wheels with digits 0–9 and starts at "0000". One move turns one wheel by one slot (9 → 0 and 0 → 9 wrap). Return the minimum number of moves to reach `target` without ever passing through a deadend, or −1. [LeetCode](https://leetcode.com/problems/open-the-lock/)

**Examples:**
```
Input:  deadends = ["0201","0101","0102","1212","2002"], target = "0202"
Output: 6
Why:    The direct 4-move paths go through deadends; a 6-move detour (0000 → 1000 → 1100 → 1200 → 1201 → 1202 → 0202) avoids them.

Input:  deadends = ["8888"], target = "0009"
Output: 1
Why:    Turn the last wheel down once: 0 → 9.

Input:  deadends = ["8887","8889","8878","8898","8788","8988","7888","9888"], target = "8888"
Output: -1
Why:    Every neighbour of 8888 is a deadend.
```

**Constraints:**
- Up to 500 deadends; all strings have 4 digits.

## Hints
<details><summary>Hint 1</summary>
Think of every combination as a node. What are its neighbours?
</details>
<details><summary>Hint 2</summary>
8 neighbours: each wheel ±1 with wraparound. All moves cost 1, so which search finds the fewest moves?
</details>
<details><summary>Hint 3</summary>
BFS from "0000". Seed visited with the deadends (if "0000" is one, answer −1). Count levels until the target is popped.
</details>

## Clarifying Questions
- Can "0000" itself be a deadend? (Yes → −1.)
- Target equal to "0000"? (Answer 0, unless it's a deadend.)
- Wraparound both ways? (Yes.)

## Example Walkthrough
Example 2: neighbours of 0000 include 0009 (last wheel down) → found at depth 1.

## Approaches

### 1. BFS ⭐ Go-to: O(10⁴ · 8 · 4) time, O(10⁴) space
Level-by-level BFS with a visited set that includes the deadends.
**Why it's the go-to:** standard unweighted shortest path; the state space is tiny.

### 2. Bidirectional BFS: same worst case, usually far fewer states
Expand the smaller of two frontiers (from start and from target); stop when they meet. A good follow-up answer.

## Dry Run (Approach 1)
deadends = ["8888"], target = "0009".

| depth | frontier (partial) | target? |
|-------|--------------------|---------|
| 0 | 0000 | no |
| 1 | 1000, 9000, 0100, 0900, 0010, 0090, 0001, **0009** | **yes → 1** |

## Edge Case Check
- Start is a deadend → −1. ✅
- Target is a deadend → never reached → −1. ✅
- Target "0000" → 0. ✅
- Target walled off by deadends (example 3) → −1. ✅

## ⚠️ Pitfalls
- **Wraparound:** `(d + 1) % 10` and `(d + 9) % 10`, not `d − 1` (which goes negative).
- **Checking deadends only on pop:** works, but pushing them wastes work. Seed visited instead.
- **Forgetting the start-is-deadend check.**

## 🎯 What the Interviewer Wants
- Modelling states as graph nodes and BFS for the minimum moves.
- Clean neighbour generation; bidirectional BFS as an optimisation.

## Follow-ups
- **Words as states:** [LC 0127 Word Ladder](../31-0127-word-ladder/)
- **Gene strings as states:** [LC 0433 Minimum Genetic Mutation](../18-0433-minimum-genetic-mutation/)
- **Board configurations as states:** [LC 0773 Sliding Puzzle](../34-0773-sliding-puzzle/)
