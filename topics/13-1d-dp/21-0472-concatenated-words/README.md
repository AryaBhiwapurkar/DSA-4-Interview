---
number: 472
title: Concatenated Words
difficulty: Hard
topic: 1-D Dynamic Programming
pattern: Word Break per word against shorter words (sort by length)
link: https://leetcode.com/problems/concatenated-words/
lists: [Interview Extras]
followup_of: ["0139 Word Break"]
related: ["0139 Word Break", "0140 Word Break II", "0208 Implement Trie (Prefix Tree)"]
---

# 0472. Concatenated Words

## ⚡ 30-Second Summary
**Pattern:** Run Word Break on each word
**Key insight:** A concatenated word can only be built from **strictly shorter** words. Sort by length and keep a set of words seen so far. For each word, run Word Break (0139) against that set; if it splits, it's an answer. Then add it to the set either way. Because the set holds only shorter words, a word can never match itself, so "at least two pieces" comes for free.
**Go-to:** Sort by length + Word Break DP, O(n · L³) worst case with substring hashing (L ≤ 30), O(n · L) space

## Problem
Given a list of distinct words, return every word that is the concatenation of at least two (not necessarily distinct) shorter words from the same list. Any order. [LeetCode](https://leetcode.com/problems/concatenated-words/)

**Examples:**
```
Input:  words = ["cat","cats","catsdogcats","dog","dogcatsdog","hippopotamuses","rat","ratcatdogcat"]
Output: ["catsdogcats","dogcatsdog","ratcatdogcat"]
Why:    Each splits into listed words (cats+dog+cats, dog+cats+dog, rat+cat+dog+cat).

Input:  words = ["cat","dog","catdog"]
Output: ["catdog"]
Why:    cat + dog.
```

**Constraints:**
- 1 ≤ words.length ≤ 10⁴; each word has length 1-30; all words are distinct.
- Total characters ≤ 10⁵.

## Hints
<details><summary>Hint 1</summary>
For one word, how would you check whether it splits into words from a set?
</details>
<details><summary>Hint 2</summary>
That's Word Break. Which words can possibly be pieces of a given word?
</details>
<details><summary>Hint 3</summary>
Only shorter ones. Sort by length; for each word run dp[i] = any(dp[j] and w[j:i] in seen); if dp[len] is true, record it. Then add the word to seen.
</details>

## Clarifying Questions
- Are words distinct? (Yes.)
- Do the pieces have to be distinct? (No, "aa" from "a" + "a" counts.)
- Can an empty string appear? (Not in the current constraints; if it could, skip it, or every word would trivially "contain" it.)

## Example Walkthrough
Example 2 sorted by length: "cat" (seen is empty → no), "dog" (no), "catdog": dp splits at "cat" | "dog" → yes.

## Approaches

### 1. Word Break Against All Other Words: O(n · L³) time, O(n · L) space
Put every word in one set. For each word, run Word Break but forbid using the whole word as a single piece (j = 0 with i = len).

### 2. Sort by Length + Word Break ⭐ Go-to: O(n log n + n · L³) time, O(n · L) space
As in the key insight.
**Why it's the go-to:** the "at least two pieces" rule disappears, and the set only holds useful words. (A trie instead of a hash set avoids the substring cost.)

## Dry Run (Approach 2)
Word "catsdogcats", seen ⊇ {cat, cats, dog}.

| i | piece ending at i that makes dp[i] true | dp[i] |
|---|------------------------------------------|-------|
| 3 | "cat" (dp[0]) | T |
| 4 | "cats" (dp[0]) | T |
| 7 | "dog" (dp[4]) | T |
| 10 | "cat" (dp[7]) | T |
| 11 | "cats" (dp[7]) | T → answer |

## Edge Case Check
- A word made of one repeated word ("aa" with "a") → included. ✅
- No word splits → []. ✅
- The shortest words can never be answers. ✅

## ⚠️ Pitfalls
- **Matching a word with itself:** without sorting (or the j = 0, i = len rule), every word "splits" into one piece.
- **Adding the word to the set before testing it:** same bug.
- **Rebuilding the set per word:** O(n²) work; build it incrementally.
- **C++ `substr` in the inner loop:** fine at L ≤ 30, but a trie walk avoids the copies.

## 🎯 What the Interviewer Wants
- Recognising Word Break as the inner routine.
- A clean way to enforce "at least two shorter words".

## Follow-ups
- **The inner routine:** [LC 0139 Word Break](../13-0139-word-break/)
- **Return all splits:** [LC 0140 Word Break II](../20-0140-word-break-ii/)
- **Trie to replace substring lookups:** [LC 0208 Implement Trie (Prefix Tree)](../../08-tries/01-0208-implement-trie-prefix-tree/)
