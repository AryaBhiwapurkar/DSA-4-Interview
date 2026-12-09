---
number: 648
title: Replace Words
difficulty: Medium
topic: Tries
pattern: Trie of roots; walk each word until the first end-of-root mark
link: https://leetcode.com/problems/replace-words/
lists: [Interview Extras]
followup_of: ["0208 Implement Trie (Prefix Tree)"]
related: ["0208 Implement Trie (Prefix Tree)", "0211 Design Add and Search Words Data Structure", "1268 Search Suggestions System"]
---

# 0648. Replace Words

## ⚡ 30-Second Summary
**Pattern:** Trie of the dictionary, shortest-prefix lookup
**Key insight:** For each word you need its **shortest** prefix that is a root. Walking the word down a trie of roots finds it on the first node marked "end of root"; if a letter is missing first, no root matches and the word stays. Each word costs at most its own length.
**Go-to:** Trie, O(D + S) time where D = dictionary chars and S = sentence chars

## Problem
Given a dictionary of roots and a sentence, replace every word that starts with some root by the shortest such root. Words with no matching root stay as they are. [LeetCode](https://leetcode.com/problems/replace-words/)

**Examples:**
```
Input:  dictionary = ["cat","bat","rat"], sentence = "the cattle was rattled by the battery"
Output: "the cat was rat by the bat"
Why:    cattle, rattled and battery start with cat, rat and bat; the other words have no root.

Input:  dictionary = ["a","b","c"], sentence = "aadsfasf absbs bbab cadsfafs"
Output: "a a b c"
Why:    Every word starts with one of the one-letter roots.
```

**Constraints:**
- Up to 1000 roots of length ≤ 100; sentence length up to 10⁶.
- Words are separated by single spaces; lowercase letters only.

## Hints
<details><summary>Hint 1</summary>
For one word, which prefixes do you need to test, and in what order?
</details>
<details><summary>Hint 2</summary>
Shortest first, stopping at the first root. Testing each prefix in a hash set costs O(L) per prefix. Can you check all prefixes of a word in one pass?
</details>
<details><summary>Hint 3</summary>
Put the roots in a trie and mark where each ends. Walk the word letter by letter: on a marked node, output the prefix so far; on a missing child, output the whole word.
</details>

## Clarifying Questions
- Several roots match? (Use the shortest.)
- Can roots be prefixes of each other ("a", "aa")? (Yes; the shortest wins, so "aa" never applies.)
- Single spaces only, no punctuation? (Yes.)

## Example Walkthrough
Trie holds cat, bat, rat. "cattle": c → a → t (marked) → output "cat". "the": t is not a child of the root → keep "the". "battery": b → a → t (marked) → "bat".

## Approaches

### 1. Hash Set of Roots, Test Each Prefix: O(Σ L·min(L, R)) time, O(D) space
For each word, test prefixes of length 1..min(len, maxRootLen) in a set; the first hit wins. Each test hashes a substring, so the cost per word is quadratic.

### 2. Trie ⭐ Go-to: O(D + S) time, O(D) space
One walk per word, stopping at the first end mark.
**Why it's the go-to:** linear in the input, and it is the textbook use of a trie (shortest-prefix lookup).

## Dry Run (Approach 2)
Roots: a, aa, aaa. Sentence "aaaa aa".

| word | walk | first end mark | output |
|------|------|----------------|--------|
| aaaa | a (end) | after 1 letter | a |
| aa | a (end) | after 1 letter | a |

Result **"a a"**: the shortest root wins even though longer roots match.

## Edge Case Check
- A word shorter than every matching root (word "ca", root "cat") → the walk ends without a mark → keep "ca". ✅
- A word equal to a root → replaced by itself. ✅
- Nested roots → the shortest wins. ✅

## ⚠️ Pitfalls
- **Taking the longest matching root:** keep walking only until the first end mark.
- **Building the output with `+=` in a loop in Python:** quadratic in the worst case; collect words in a list and `" ".join`.
- **Forgetting the "missing child" exit:** you'd read past the trie and crash or replace wrongly.

## 🎯 What the Interviewer Wants
- Recognising shortest-prefix lookup as a trie problem.
- Correct handling of nested roots and partial matches.

## Follow-ups
- **The trie itself:** [LC 0208 Implement Trie (Prefix Tree)](../01-0208-implement-trie-prefix-tree/)
- **Wildcard search in a trie:** [LC 0211 Design Add and Search Words Data Structure](../04-0211-design-add-and-search-words-data-structure/)
- **Prefix suggestions:** [LC 1268 Search Suggestions System](../03-1268-search-suggestions-system/)
