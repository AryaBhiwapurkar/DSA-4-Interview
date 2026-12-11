---
number: 126
title: Word Ladder II
difficulty: Hard
topic: Graphs
pattern: Level BFS building a parents map, then DFS backtrack all shortest paths
link: https://leetcode.com/problems/word-ladder-ii/
lists: [Interview Extras]
followup_of: ["0127 Word Ladder"]
related: ["0127 Word Ladder", "0433 Minimum Genetic Mutation", "0752 Open the Lock"]
---

# 0126. Word Ladder II

## ⚡ 30-Second Summary
**Pattern:** BFS for shortest distance + parent links, then DFS to list every shortest path
**Key insight:** Don't carry whole paths in the BFS queue (memory explodes). Run BFS **level by level**. Delete a level's words from the dictionary only after the whole level is expanded, so a word in the next level can collect **several parents**. Stop after the level that reaches `endWord`. Then DFS backwards from `endWord` through the parents map to rebuild every shortest path.
**Go-to:** Level BFS + parents map + backtracking, O(N · L · 26 + output) time, O(N · L) space

## Problem
Given `beginWord`, `endWord` and a word list, return **all** shortest transformation sequences from `beginWord` to `endWord`. Each step changes exactly one letter, and every intermediate word must be in the list. Return `[]` if there is none. [LeetCode](https://leetcode.com/problems/word-ladder-ii/)

**Examples:**
```
Input:  beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log","cog"]
Output: [["hit","hot","dot","dog","cog"],["hit","hot","lot","log","cog"]]
Why:    Both routes take 4 steps; they split after "hot" and meet again at "cog".

Input:  beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log"]
Output: []
Why:    "cog" is not in the list, so it can never be reached.
```

**Constraints:**
- 1 ≤ word length ≤ 5; up to 500 words; all words same length, lowercase.
- beginWord ≠ endWord; the number of shortest paths is guaranteed to fit in memory (≤ 10⁵ total length).

## Hints
<details><summary>Hint 1</summary>
Shortest path in an unweighted graph means BFS. How do you remember every way of reaching a word at its shortest distance?
</details>
<details><summary>Hint 2</summary>
Record parents instead of paths. A word can have several parents, all from the previous level. When must you remove words from the dictionary so you don't lose any of them?
</details>
<details><summary>Hint 3</summary>
Process a whole level, collecting next-level words and their parents; only then delete the next level's words from the dictionary. Stop once endWord appears. DFS from endWord back to beginWord over the parents map, reversing each path.
</details>

## Clarifying Questions
- Is endWord guaranteed to be in the list? (No; return [] if it isn't.)
- Is beginWord in the list? (Maybe; it never matters, it's the start.)
- Order of the output paths? (Any; the code sorts them for printing.)
- Only shortest paths, or all paths? (Only the shortest.)

## Example Walkthrough
Example 1, level by level:
- Level 0: {hit}. Neighbours in the dictionary: hot. parents[hot] = [hit].
- Level 1: {hot} → dot, lot. parents[dot] = [hot], parents[lot] = [hot].
- Level 2: {dot, lot} → dog (from dot), log (from lot).
- Level 3: {dog, log} → cog from both: parents[cog] = [dog, log]. endWord reached, stop.

Backtrack from cog: cog ← dog ← dot ← hot ← hit, and cog ← log ← lot ← hot ← hit.

## Approaches

### 1. BFS of Whole Paths: O(N · L · 26 · P) time, O(P · L) space
Queue holds full paths. At each level, extend every path by each neighbour still in the dictionary, then remove the level's used words. Stop at the first level that produces endWord. Correct, but every partial path is copied (P = number of partial paths), so memory blows up on dense inputs.

### 2. Level BFS + Parents Map + Backtracking ⭐ Go-to: O(N · L · 26 + output) time, O(N · L) space
BFS stores each word once plus its parent list; the paths are built only at the end by DFS.
**Why it's the go-to:** it's the version that passes LeetCode's large tests, and the two phases (distances, then paths) are easy to explain.

## Dry Run (Approach 2)
Example 1, showing the dictionary removal timing that keeps both parents of "cog".

| level | words expanded | removed from dict before expanding | new parent links |
|-------|----------------|------------------------------------|------------------|
| 0 | hit | hit | hot ← hit |
| 1 | hot | hot | dot ← hot, lot ← hot |
| 2 | dot, lot | dot, lot | dog ← dot, log ← lot |
| 3 | dog, log | dog, log | cog ← dog, cog ← log (found) |

"cog" is still in the dictionary while both dog and log expand, so it gets **two** parents. DFS from cog yields the 2 paths.

## Edge Case Check
- endWord not in the list → []. ✅
- endWord one letter away from beginWord → [[begin, end]]. ✅
- No route at all → BFS empties without finding endWord → []. ✅

## ⚠️ Pitfalls
- **Deleting a word from the dictionary as soon as it's discovered:** a second parent on the same level is lost, and so is a shortest path.
- **Not stopping after the level that reaches endWord:** you start adding longer paths.
- **Storing whole paths in the queue:** memory limit exceeded on big inputs.
- **Building paths from begin forwards with a children map** without pruning: explores dead ends that never reach endWord; backtracking from endWord only walks useful words.

## 🎯 What the Interviewer Wants
- Reuse Word Ladder's BFS, then explain why "all shortest paths" needs parent lists and level-wise deletion.
- Clean two-phase structure: BFS for structure, DFS for enumeration.

## Follow-ups
- **Just the length:** [LC 0127 Word Ladder](../31-0127-word-ladder/)
- **Same BFS on gene strings:** [LC 0433 Minimum Genetic Mutation](../18-0433-minimum-genetic-mutation/)
- **Shortest path over puzzle states:** [LC 0773 Sliding Puzzle](../34-0773-sliding-puzzle/)
