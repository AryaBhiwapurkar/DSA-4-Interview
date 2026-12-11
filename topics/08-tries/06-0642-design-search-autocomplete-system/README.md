---
number: 642
title: Design Search Autocomplete System
difficulty: Hard
topic: Tries
pattern: Trie with per-node sentence counts + a moving cursor node
link: https://leetcode.com/problems/design-search-autocomplete-system/
lists: [Interview Extras]
followup_of: ["1268 Search Suggestions System"]
related: ["1268 Search Suggestions System", "0208 Implement Trie (Prefix Tree)", "0692 Top K Frequent Words"]
---

# 0642. Design Search Autocomplete System

## ⚡ 30-Second Summary
**Pattern:** Trie where each node knows the sentences below it, plus a cursor that follows the typed prefix
**Key insight:** Keystrokes arrive one at a time, so keep a **cursor node** and move it one edge per character instead of re-walking the prefix. Each node stores `sentence → count` for every sentence passing through it, so a keystroke's answer is "top 3 of this node's map" by (count desc, text asc). On `#`, add 1 to the sentence's count along its whole path and reset.
**Go-to:** Trie + cursor + per-node counts, O(L) per `#`, O(S log S) per keystroke (S = sentences under the node)

## Problem
(LeetCode Premium.) Build an autocomplete given historical sentences and how often each was typed. `input(c)` receives one character: for a normal character, return the top 3 historical sentences starting with everything typed so far (most frequent first, ties by ASCII order); for `#`, record the typed sentence as typed once more, reset, and return []. [LeetCode](https://leetcode.com/problems/design-search-autocomplete-system/)

**Examples:**
```
Input:  AutocompleteSystem(["i love you","island","iroman","i love leetcode"], [5,3,2,2])
        input('i'), input(' '), input('a'), input('#')
Output: [null, ["i love you","island","i love leetcode"], ["i love you","i love leetcode"], [], []]
Why:    'i' matches all four; the top 3 by count are 5, 3, then a tie at 2 where "i love leetcode" < "iroman"
        (space sorts before 'r'). "i " keeps only the two "i love" ones. "i a" matches nothing.
        '#' stores "i a" with count 1.
```

**Constraints:**
- Up to 100 sentences of length ≤ 100 initially, up to 5000 `input` calls; characters are lowercase letters, space, or `#`.

## Hints
<details><summary>Hint 1</summary>
Each keystroke extends the prefix by one character. How can you avoid walking the trie from the root every time?
</details>
<details><summary>Hint 2</summary>
Keep a pointer to the node for the current prefix. Once it falls off the trie, every later keystroke (until #) returns [].
</details>
<details><summary>Hint 3</summary>
Store a map sentence → count at every node along each sentence's path. A query sorts that node's map by (−count, sentence) and takes 3. On '#', add 1 to the sentence's entry along its path.
</details>

## Clarifying Questions
- Tie-break order? (ASCII, so ' ' < 'a'.)
- Does the sentence typed before `#` join the history even if new? (Yes, with count 1.)
- What does `#` return? (An empty list.)

## Example Walkthrough
After the constructor, the root's child 'i' maps all four sentences. input('i') moves the cursor there and sorts: (5, "i love you"), (3, "island"), (2, "i love leetcode"), (2, "iroman") → first three. input(' ') moves to "i " (two sentences). input('a') finds no child → cursor = dead → []. input('#') inserts "i a" with count 1, resets the cursor to the root.

## Approaches

### 1. Hash Map + Scan: O(N·L + N log N) per keystroke, O(N·L) space
Keep `sentence → count` and the typed prefix; each keystroke filters all sentences by prefix and sorts.

### 2. Trie + Cursor + Per-node Counts ⭐ Go-to: O(1) move + O(S log S) per keystroke, O(L) per `#`
Each node holds the counts of sentences in its subtree; the cursor advances one edge per character.
**Why it's the go-to:** each keystroke only looks at matching sentences, and the cursor avoids re-walking. (To make queries O(1), cache a top-3 list per node and update it on insert.)

## Dry Run (Approach 2)
History {"ab": 2, "ac": 2}; type 'a', '#', 'a'.

| call | cursor | node's map | returns |
|------|--------|------------|---------|
| input('a') | "a" | {ab: 2, ac: 2} | ["ab","ac"] (tie → ASCII) |
| input('#') | reset to root | insert "a": count 1 along "a" | [] |
| input('a') | "a" | {ab: 2, ac: 2, a: 1} | ["ab","ac","a"] |

## Edge Case Check
- Prefix with no matches → [] until `#`. ✅
- Fewer than 3 matches → return what exists. ✅
- Retyping a known sentence → its count rises by 1. ✅

## ⚠️ Pitfalls
- **Re-walking from the root per keystroke:** works but wastes O(prefix) each time; keep the cursor.
- **Forgetting the dead state:** after a missing child, later characters must not "re-find" a path.
- **Wrong tie-break:** sort by (−count, sentence); ' ' sorts before letters.
- **Not resetting the typed buffer on `#`.**

## 🎯 What the Interviewer Wants
- A clean trie design with state across calls (cursor + buffer).
- Discussing the trade-off between sorting per query and caching top-k per node.

## Follow-ups
- **Static version, products by prefix:** [LC 1268 Search Suggestions System](../03-1268-search-suggestions-system/)
- **The basic trie:** [LC 0208 Implement Trie (Prefix Tree)](../01-0208-implement-trie-prefix-tree/)
- **Top-k by count, ties by text:** [LC 0692 Top K Frequent Words](../../09-heap-priority-queue/05-0692-top-k-frequent-words/)
