---
number: 990
title: Satisfiability of Equality Equations
difficulty: Medium
topic: Graphs
pattern: Union-Find: merge on ==, then verify every != crosses groups
link: https://leetcode.com/problems/satisfiability-of-equality-equations/
lists: [Interview Extras]
followup_of: []
related: ["0547 Number of Provinces", "0684 Redundant Connection", "0721 Accounts Merge"]
---

# 0990. Satisfiability of Equality Equations

## ⚡ 30-Second Summary
**Pattern:** Two-pass Union-Find
**Key insight:** Equalities are transitive, so they partition the 26 variables into groups. Pass 1: union the two sides of every `==`. Pass 2: every `!=` must join variables in **different** groups; if both sides share a root, the system is contradictory. The order matters: process all `==` first, because a later equality can merge groups that an earlier `!=` checked.
**Go-to:** Union-Find, two passes, O(n · α(26)) time, O(26) space

## Problem
Given equations like "a==b" and "b!=c" over lowercase single-letter variables, return whether integers can be assigned to the variables so that all equations hold. [LeetCode](https://leetcode.com/problems/satisfiability-of-equality-equations/)

**Examples:**
```
Input:  equations = ["a==b","b!=a"]
Output: false
Why:    a equals b and differs from b at the same time.

Input:  equations = ["b==a","a==b"]
Output: true
Why:    Give a and b the same value.
```

**Constraints:**
- 1 ≤ equations.length ≤ 500; each is 4 characters: letter, "==" or "!=", letter.

## Hints
<details><summary>Hint 1</summary>
What property of "==" lets you group variables together?
</details>
<details><summary>Hint 2</summary>
Transitivity: a == b and b == c imply a == c, so equalities form connected groups. When is a "!=" impossible?
</details>
<details><summary>Hint 3</summary>
When both sides are in the same group. Union all "==" first, then check each "!=" with find().
</details>

## Clarifying Questions
- Variables limited to 'a'–'z'? (Yes, 26 nodes.)
- Can an equation compare a variable with itself? (Yes: "a!=a" is immediately false.)
- Order of equations matters? (No for the answer; yes for the algorithm: do all "==" first.)

## Example Walkthrough
["a==b","b!=c","c==a"]: union a-b, union c-a → {a, b, c}. Check b != c: same root → false.

## Approaches

### 1. Graph + DFS Components: O(n + 26) time, O(n) space
Build an undirected graph from "==" edges, label components by DFS, then check every "!=".

### 2. Union-Find ⭐ Go-to: O(n · α(26)) time, O(26) space
A 26-element parent array.
**Why it's the go-to:** the canonical tool for "merge groups, then ask same-group?"; very little code.

## Dry Run (Approach 2)
["a==b","b!=c","c==a"]

| pass | equation | action | groups |
|------|----------|--------|--------|
| 1 | a==b | union | {a,b} |
| 1 | c==a | union | {a,b,c} |
| 2 | b!=c | find(b) == find(c) | **false** |

## Edge Case Check
- "a!=a" → false. ✅
- Only "!=" equations between distinct letters → true. ✅
- "c==c" alone → true. ✅

## ⚠️ Pitfalls
- **Single pass in input order:** "b!=c" checked before "c==a" would wrongly pass.
- **Forgetting self-inequality** ("a!=a"): the find check catches it automatically.
- **Index math:** `eq[0] − 'a'` and `eq[3] − 'a'`; the operator is `eq[1]`.

## 🎯 What the Interviewer Wants
- Spotting transitivity → Union-Find.
- The two-pass order and why it's required.

## Follow-ups
- **Union-Find on a matrix:** [LC 0547 Number of Provinces](../09-0547-number-of-provinces/)
- **Union-Find detecting a cycle edge:** [LC 0684 Redundant Connection](../26-0684-redundant-connection/)
- **Union by shared strings:** [LC 0721 Accounts Merge](../29-0721-accounts-merge/)
