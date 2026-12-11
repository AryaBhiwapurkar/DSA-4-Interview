---
number: 721
title: Accounts Merge
difficulty: Medium
topic: Graphs
pattern: Union-Find (or DFS) over accounts linked by shared emails
link: https://leetcode.com/problems/accounts-merge/
lists: [Interview Extras]
followup_of: ["0547 Number of Provinces"]
related: ["0547 Number of Provinces", "0990 Satisfiability of Equality Equations", "0737 Sentence Similarity II"]
---

# 0721. Accounts Merge

## ⚡ 30-Second Summary
**Pattern:** Connected components where the edges are shared keys
**Key insight:** Two accounts belong to the same person iff they are linked by a chain of shared emails. Map each email to the **first account** that owned it; when a later account contains the same email, union the two accounts. Afterwards, group every email under its account's root, sort, and prepend the name.
**Go-to:** Union-Find over account indices, O(E log E) time (sorting dominates), O(E) space

## Problem
Each account is a name followed by emails. Accounts that share at least one email belong to the same person (same name doesn't imply same person). Merge them and return each person as [name, sorted emails...], in any order. [LeetCode](https://leetcode.com/problems/accounts-merge/)

**Examples:**
```
Input:  accounts = [["John","johnsmith@mail.com","john_newyork@mail.com"],["John","johnsmith@mail.com","john00@mail.com"],["Mary","mary@mail.com"],["John","johnnybravo@mail.com"]]
Output: [["John","john00@mail.com","john_newyork@mail.com","johnsmith@mail.com"],["Mary","mary@mail.com"],["John","johnnybravo@mail.com"]]
Why:    The first two Johns share johnsmith@mail.com; the third John shares nothing, so he stays separate.

Input:  accounts = [["Gabe","Gabe0@m.co","Gabe3@m.co","Gabe1@m.co"],["Kevin","Kevin3@m.co","Kevin5@m.co","Kevin0@m.co"],["Ethan","Ethan5@m.co","Ethan4@m.co","Ethan0@m.co"],["Hanzo","Hanzo3@m.co","Hanzo1@m.co","Hanzo0@m.co"],["Fern","Fern5@m.co","Fern1@m.co","Fern0@m.co"]]
Output: [["Ethan","Ethan0@m.co","Ethan4@m.co","Ethan5@m.co"],["Gabe","Gabe0@m.co","Gabe1@m.co","Gabe3@m.co"],["Hanzo","Hanzo0@m.co","Hanzo1@m.co","Hanzo3@m.co"],["Kevin","Kevin0@m.co","Kevin3@m.co","Kevin5@m.co"],["Fern","Fern0@m.co","Fern1@m.co","Fern5@m.co"]]
Why:    No emails are shared, so each account only gets its emails sorted.
```

**Constraints:**
- Up to 1000 accounts, each with up to 10 emails of length ≤ 30.
- All accounts of one person have the same name.

## Hints
<details><summary>Hint 1</summary>
Think of accounts as nodes. When should two of them be connected?
</details>
<details><summary>Hint 2</summary>
When they share an email, and merging is transitive (A–B share one email, B–C another). What structure answers "same group?" incrementally?
</details>
<details><summary>Hint 3</summary>
Union-Find on account indices. Keep email → first owner; on a repeat, union the owner with the current account. Then bucket emails by find(owner), sort each bucket, prepend the name.
</details>

## Clarifying Questions
- Does the same name mean the same person? (No, only shared emails link accounts.)
- Output order? (Any order of accounts; emails inside one account must be sorted.)
- Can an account list the same email twice? (Possible; the set/map handles it.)

## Example Walkthrough
Example 1: email → owner: johnsmith→0, john_newyork→0. Account 1 has johnsmith (owner 0) → union(0, 1); john00 → 1. Mary → 2, johnnybravo → 3. Groups: root 0 gets {johnsmith, john_newyork, john00}; 2 and 3 stay alone. Sort each group.

## Approaches

### 1. DFS on the Email Graph: O(E log E) time, O(E) space
Connect every account's first email to its other emails (undirected). Each connected component of emails is one person; DFS it, sort, and prepend the name stored for any of its emails.

### 2. Union-Find over Accounts ⭐ Go-to: O(E log E) time, O(E) space
Email → first owner; union on repeats; bucket emails by root.
**Why it's the go-to:** no explicit graph to build, iterative (no recursion depth issues), and the union step mirrors the problem statement directly.

## Dry Run (Approach 2)
accounts = [["A","a","b"],["A","c","d"],["A","b","c"]]

| account | email | owner seen? | action | parents |
|---------|-------|-------------|--------|---------|
| 0 | a, b | new | owner[a]=owner[b]=0 | [0,1,2] |
| 1 | c, d | new | owner[c]=owner[d]=1 | [0,1,2] |
| 2 | b | owner 0 | union(0,2) | [0,1,0] |
| 2 | c | owner 1 | union(1,2) → union roots 1 and 0 | [0,0,0] |

All emails share root 0 → [["A","a","b","c","d"]].

## Edge Case Check
- An account with a single email → stays as is. ✅
- A chain that only connects through a third account → merged by transitivity. ✅
- Two different people with the same name and no shared email → kept apart. ✅

## ⚠️ Pitfalls
- **Merging by name:** names are not unique identifiers.
- **Unioning emails pairwise inside an account (O(k²))** instead of linking each email to the account.
- **Forgetting to sort emails** within each merged account.
- **C++ `map[]` inserting:** checking `owner[email]` with `[]` creates an entry with owner 0 (a real index). Use `find`/`count`, or `emplace` and inspect the result.

## 🎯 What the Interviewer Wants
- Modelling: accounts are nodes, shared emails are edges, people are components.
- A clean Union-Find with path compression, and an explanation of why sorting dominates the cost.

## Follow-ups
- **Components from an adjacency matrix:** [LC 0547 Number of Provinces](../09-0547-number-of-provinces/)
- **Union-Find on equality constraints:** [LC 0990 Satisfiability of Equality Equations](../28-0990-satisfiability-of-equality-equations/)
- **Transitive word similarity:** LC 0737 Sentence Similarity II (not added yet)
