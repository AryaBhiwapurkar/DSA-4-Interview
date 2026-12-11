---
number: 1044
title: Longest Duplicate Substring
difficulty: Hard
topic: Binary Search
pattern: Binary search on length + Rabin-Karp rolling hash
link: https://leetcode.com/problems/longest-duplicate-substring/
lists: [Interview Extras]
followup_of: ["0187 Repeated DNA Sequences"]
related: ["0187 Repeated DNA Sequences", "0005 Longest Palindromic Substring", "0028 Find the Index of the First Occurrence in a String"]
---

# 1044. Longest Duplicate Substring

## ⚡ 30-Second Summary
**Pattern:** Binary search on the answer length, with a rolling-hash check
**Key insight:** If some substring of length L appears twice, so does one of length L − 1 (drop its last character). That monotonicity allows binary search on L. Checking one L is "any repeated window of length L?", which a **rolling hash** answers in O(n) by sliding a fingerprint across the string.
**Go-to:** Binary search + Rabin-Karp (verify on hash hits), O(n log n) expected time, O(n) space

## Problem
Return any longest substring that occurs at least twice in `s` (occurrences may overlap), or "" if none. [LeetCode](https://leetcode.com/problems/longest-duplicate-substring/)

**Examples:**
```
Input:  s = "banana"
Output: "ana"
Why:    "ana" starts at 1 and at 3 (the copies overlap); nothing of length 4 repeats.

Input:  s = "abcd"
Output: ""
Why:    All characters differ, so even length 1 never repeats.
```

**Constraints:**
- 2 ≤ n ≤ 3·10⁴, lowercase letters, so O(n²) substring comparisons are too slow.

## Hints
<details><summary>Hint 1</summary>
If a length-L substring repeats, what about length L − 1? What search does that suggest?
</details>
<details><summary>Hint 2</summary>
For a fixed L you need "does any window of length L appear twice?". How can you fingerprint every window in O(n) total?
</details>
<details><summary>Hint 3</summary>
Rolling hash: h = h·B − s[i−1]·B^L + s[i+L−1]. Store hashes → start indices; on a hash hit, compare the actual substrings to rule out collisions. Binary search the largest L that has a hit.
</details>

## Clarifying Questions
- May the two occurrences overlap? (Yes, "ana" in "banana".)
- If several answers have the max length, which one? (Any; this code returns the first one found.)
- Alphabet? (Lowercase letters.)

## Example Walkthrough
"banana": L = 3 → windows ban, ana, nan, ana → "ana" repeats ✓. L = 4 → bana, anan, nana → none ✗. Largest L = 3, answer "ana".

## Approaches

### 1. Brute Force by Length: O(n³) worst time, O(n²) space
For L from n − 1 down to 1, put every window in a set; return the first repeat.

### 2. Binary Search + Rabin-Karp ⭐ Go-to: O(n log n) expected time, O(n) space
Binary search L in [1, n − 1]; each check rolls a hash over all windows, verifying real equality on hash matches.
**Why it's the go-to:** standard tools (answer search + rolling hash), short to write. (A suffix array with LCP is O(n log n) too but much harder to code under pressure.)

## Dry Run (Approach 2)
s = "aaaaa" (overlapping copies everywhere), n = 5.

| lo | hi | mid | repeated window? | action |
|----|----|-----|------------------|--------|
| 1 | 4 | 3 | "aaa" at 0 and 1 ✓ | lo = 3 |
| 3 | 4 | 4 | "aaaa" at 0 and 1 ✓ | lo = 4 |
| 4 | 4 | – | – | answer "aaaa" |

## Edge Case Check
- No repeat at all → "". ✅
- All the same letter → n − 1 letters. ✅
- Two letters "aa" → "a". ✅

## ⚠️ Pitfalls
- **Trusting the hash alone:** collisions give wrong answers; compare substrings on a hit (or use two moduli).
- **Overflow in C++:** either let `unsigned long long` wrap on purpose (and verify hits) or reduce mod a prime with 128-bit multiplication.
- **Off-by-one in the search range:** L goes up to n − 1, and the answer for "no repeat" is length 0.
- **Lower midpoint with `lo = mid`:** use the upper midpoint when searching for the largest feasible L.

## 🎯 What the Interviewer Wants
- Spotting the monotonic "length" property for binary search.
- Writing a correct rolling hash and handling collisions.

## Follow-ups
- **Fixed-length repeats (L = 10):** [LC 0187 Repeated DNA Sequences](../../01-arrays-hashing/41-0187-repeated-dna-sequences/)
- **Rolling hash for one pattern:** [LC 0028 Find the Index of the First Occurrence in a String](../../01-arrays-hashing/14-0028-find-the-index-of-the-first-occurrence-in-a-string/)
- **Another longest-substring search:** [LC 0005 Longest Palindromic Substring](../../13-1d-dp/15-0005-longest-palindromic-substring/)
