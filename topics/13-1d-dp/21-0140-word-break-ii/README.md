---
number: 140
title: Word Break II
difficulty: Hard
topic: 1-D Dynamic Programming
pattern: Memoized DFS returning all segmentations of each suffix
link: https://leetcode.com/problems/word-break-ii/
lists: [Interview Extras]
followup_of: ["0139 Word Break"]
related: ["0139 Word Break", "0472 Concatenated Words", "0131 Palindrome Partitioning"]
---

# 0140. Word Break II

## ⚡ 30-Second Summary
**Pattern:** DFS + memo on the start index, where the memo stores lists of sentences
**Key insight:** The sentences for `s[i:]` depend only on `i`. Try every dictionary word that is a prefix of `s[i:]`, then prepend it to every sentence of the rest. Memoising on `i` stops the same suffix from being re-solved, which matters for inputs like "aaaa…". The output itself can be exponential, so no algorithm beats output size.
**Go-to:** Memoized DFS on the index, O(n² + output) for the splits, plus output size

## Problem
Given a string and a dictionary, return every way to insert spaces so that each piece is a dictionary word (words can be reused). Any order. [LeetCode](https://leetcode.com/problems/word-break-ii/)

**Examples:**
```
Input:  s = "catsanddog", wordDict = ["cat","cats","and","sand","dog"]
Output: ["cats and dog","cat sand dog"]
Why:    Split after "cat" or "cats"; each leaves a valid tail.

Input:  s = "pineapplepenapple", wordDict = ["apple","pen","applepen","pine","pineapple"]
Output: ["pine apple pen apple","pineapple pen apple","pine applepen apple"]
Why:    "pine"+"apple" and "pineapple" both work, and so do "pen apple" and "applepen".

Input:  s = "catsandog", wordDict = ["cats","dog","sand","and","cat"]
Output: []
Why:    Every split leaves "og" or "sandog" pieces that aren't words.
```

**Constraints:**
- 1 ≤ s.length ≤ 20; up to 1000 dictionary words of length ≤ 10.
- The answer has at most 10⁵ sentences.

## Hints
<details><summary>Hint 1</summary>
Word Break (0139) answers "is it possible?". What changes when you need every split?
</details>
<details><summary>Hint 2</summary>
The sentences for the suffix starting at i don't depend on how you reached i. What should you cache?
</details>
<details><summary>Hint 3</summary>
solve(i) = for each word w with s.startswith(w, i): for each sentence t in solve(i + len(w)): w + " " + t. solve(n) = [""]. Memoise solve.
</details>

## Clarifying Questions
- Can a word be reused? (Yes.)
- Output order? (Any.)
- Are dictionary words unique? (Yes.)

## Example Walkthrough
"catsanddog": solve(0) tries "cat" → solve(3) = "sand dog"; and "cats" → solve(4) = "and dog". Result: "cat sand dog", "cats and dog".

## Approaches

### 1. Plain Backtracking: O(2ⁿ · n) worst case, O(n) extra space
Grow a path of words left to right; at the end of the string, join the path. Re-explores the same suffixes repeatedly.

### 2. Memoized DFS on the Index ⭐ Go-to: O(n² + output) splits, O(output) space
Cache the list of sentences for each start index.
**Why it's the go-to:** same code as backtracking plus one cache, and shared suffixes are built once.

## Dry Run (Approach 2)
s = "catsanddog".

| call | prefixes in dict | sub-results | returns |
|------|------------------|-------------|---------|
| solve(7) | "dog" | solve(10) = [""] | ["dog"] |
| solve(4) | "and" | solve(7) | ["and dog"] |
| solve(3) | "sand" | solve(7) (cached) | ["sand dog"] |
| solve(0) | "cat", "cats" | solve(3), solve(4) | ["cat sand dog", "cats and dog"] |

## Edge Case Check
- No segmentation → []. ✅
- Whole string is one word → [s]. ✅
- "aaaaaaa" with ["a","aa","aaa"] → many sentences; the memo keeps the splits polynomial. ✅

## ⚠️ Pitfalls
- **Base case `[]` instead of `[""]`:** the end of the string must contribute one empty sentence, or nothing is ever built.
- **Trailing space:** join `w + " " + t` only when t is non-empty.
- **No memo on adversarial inputs:** "aaaa…ab" with ["a","aa",…] explodes without caching failures too.
- **C++ copying vectors:** return the memo entry by reference where you can.

## 🎯 What the Interviewer Wants
- Reusing the Word Break structure, with memoisation of lists instead of booleans.
- Awareness that the output can be exponential.

## Follow-ups
- **Just yes/no:** [LC 0139 Word Break](../13-0139-word-break/)
- **Which words are built from other words:** [LC 0472 Concatenated Words](../22-0472-concatenated-words/)
- **All partitions into palindromes:** [LC 0131 Palindrome Partitioning](../../10-backtracking/11-0131-palindrome-partitioning/)
