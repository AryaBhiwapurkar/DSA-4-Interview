---
number: 1268
title: Search Suggestions System
difficulty: Medium
topic: Tries
pattern: Sort + binary search on each prefix (or a trie with top-3 per node)
link: https://leetcode.com/problems/search-suggestions-system/
lists: [Interview Extras]
followup_of: []
related: ["0208 Implement Trie (Prefix Tree)", "0642 Design Search Autocomplete System", "0035 Search Insert Position"]
---

# 1268. Search Suggestions System

## ⚡ 30-Second Summary
**Pattern:** Sorted array + `lower_bound(prefix)`
**Key insight:** In a sorted list, all words that start with a prefix sit together in one contiguous block, and the block begins at `lower_bound(prefix)`. The suggestions are the first ≤ 3 words from there that still start with the prefix. A trie that stores the 3 smallest words at each node gives the same answer with more code.
**Go-to:** Sort + binary search per prefix, O(n log n · L + m · L log n) time, O(1) extra space

## Problem
Given a list of unique product names and a search word, after each typed character return up to 3 products that start with the typed prefix, lexicographically smallest first. [LeetCode](https://leetcode.com/problems/search-suggestions-system/)

**Examples:**
```
Input:  products = ["mobile","mouse","moneypot","monitor","mousepad"], searchWord = "mouse"
Output: [["mobile","moneypot","monitor"],["mobile","moneypot","monitor"],["mouse","mousepad"],["mouse","mousepad"],["mouse","mousepad"]]
Why:    "m" and "mo" match all five, so show the 3 smallest; from "mou" on only mouse and mousepad match.

Input:  products = ["havana"], searchWord = "havana"
Output: [["havana"],["havana"],["havana"],["havana"],["havana"],["havana"]]
Why:    The single product matches every prefix.
```

**Constraints:**
- 1 ≤ products.length ≤ 1000; total characters ≤ 2·10⁴; products are unique.
- 1 ≤ searchWord.length ≤ 1000; lowercase letters only.

## Hints
<details><summary>Hint 1</summary>
If the products were sorted, where would all words with a given prefix be?
</details>
<details><summary>Hint 2</summary>
In one contiguous block. How do you find where the block starts without scanning?
</details>
<details><summary>Hint 3</summary>
Binary search: lower_bound(prefix) is the first word ≥ prefix. Take up to 3 words from there, stopping at the first one that doesn't start with the prefix.
</details>

## Clarifying Questions
- Fewer than 3 matches? (Return what exists, possibly an empty list.)
- Products unique? (Yes.)
- Is the products list fixed while typing? (Yes; if it changed often, a trie with insertion would win.)

## Example Walkthrough
Sorted: mobile, moneypot, monitor, mouse, mousepad. Prefix "mou": lower_bound lands on mouse (index 3). mouse ✓, mousepad ✓, then the list ends → [mouse, mousepad].

## Approaches

### 1. Sort + Scan Per Prefix: O(n log n · L + m · n · L) time, O(1) extra space
For every prefix, scan all sorted products and keep the first 3 matches.

### 2. Trie with Top-3 per Node: O(n log n · L + total chars) build, O(m) query, O(total chars) space
Insert products in sorted order; each node keeps the first 3 words that pass through it. Walk the search word; after a missing character, every later answer is empty.

### 3. Sort + Binary Search ⭐ Go-to: O(n log n · L + m · L log n) time, O(1) extra space
`lower_bound(prefix)`, then check at most 3 words.
**Why it's the go-to:** about 8 lines with no custom structure. If the interviewer asks for a trie, approach 2 is the answer they want.

## Dry Run (Approach 3)
Sorted: [mobile, moneypot, monitor, mouse, mousepad], searchWord "mouse".

| prefix | lower_bound | candidates checked | result |
|--------|-------------|--------------------|--------|
| m | 0 | mobile ✓ moneypot ✓ monitor ✓ | 3 words |
| mo | 0 | mobile ✓ moneypot ✓ monitor ✓ | 3 words |
| mou | 3 | mouse ✓ mousepad ✓ (end) | [mouse, mousepad] |
| mous | 3 | same | [mouse, mousepad] |
| mouse | 3 | mouse ✓ mousepad ✓ | [mouse, mousepad] |

## Edge Case Check
- No product matches a prefix → an empty list for that prefix and every later one. ✅
- A product equals the prefix → lower_bound lands on it (equal counts as ≥). ✅
- Search word longer than every product → trailing empty lists. ✅

## ⚠️ Pitfalls
- **Forgetting to sort first:** both binary search and "first 3 seen" in the trie depend on sorted order.
- **Taking 3 words after lower_bound without checking the prefix:** the block can be shorter than 3.
- **C++ `s.compare(0, p.size(), p)` vs `substr`:** substr allocates; compare or `rfind(p, 0) == 0` does not.
- **Stopping at the first empty answer:** you still need one (empty) list per typed character.

## 🎯 What the Interviewer Wants
- The observation that sorted order makes prefix matches contiguous.
- A trie with cached top-k per node as the follow-up, and the trade-off (memory vs query speed).

## Follow-ups
- **Plain trie:** [LC 0208 Implement Trie (Prefix Tree)](../01-0208-implement-trie-prefix-tree/)
- **Ranked by frequency, with live updates:** [LC 0642 Design Search Autocomplete System](../06-0642-design-search-autocomplete-system/)
- **lower_bound itself:** [LC 0035 Search Insert Position](../../05-binary-search/02-0035-search-insert-position/)
