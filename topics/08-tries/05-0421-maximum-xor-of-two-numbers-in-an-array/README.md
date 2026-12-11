---
number: 421
title: Maximum XOR of Two Numbers in an Array
difficulty: Medium
topic: Tries
pattern: Binary trie, greedy opposite bit from the top
link: https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/
lists: [Interview Extras]
followup_of: []
related: ["0208 Implement Trie (Prefix Tree)", "1707 Maximum XOR With an Element From Array", "0136 Single Number"]
---

# 0421. Maximum XOR of Two Numbers in an Array

## ⚡ 30-Second Summary
**Pattern:** Binary trie over the bits, most significant first
**Key insight:** A high bit is worth more than all the lower bits together, so decide greedily from the top: at each bit, try to go to the child with the **opposite** bit (that bit of the XOR becomes 1). Store all numbers in a binary trie; for each number, walk the trie this way to find its best partner.
**Go-to:** Binary trie, O(31·n) time, O(31·n) space

## Problem
Return the maximum of `nums[i] XOR nums[j]` over all pairs i, j (i may equal j, which gives 0). [LeetCode](https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/)

**Examples:**
```
Input:  nums = [3,10,5,25,2,8]
Output: 28
Why:    5 XOR 25 = 00101 XOR 11001 = 11100 = 28; no pair gets the top two bits plus more.

Input:  nums = [14,70,53,83,49,91,36,80,92,51,66,70]
Output: 127
Why:    Some pair differs in all 7 low bits (e.g. 36 XOR 91 = 0100100 XOR 1011011 = 1111111).
```

**Constraints:**
- 1 ≤ n ≤ 2·10⁵, so O(n²) is too slow.
- 0 ≤ nums[i] ≤ 2³¹ − 1: 31 bits suffice.

## Hints
<details><summary>Hint 1</summary>
Which matters more: getting bit 30 of the XOR to be 1, or getting all of bits 0–29 to be 1?
</details>
<details><summary>Hint 2</summary>
Bit 30. So for a fixed number, you want a partner that differs from it at the highest possible bit, then the next one, and so on. What structure lets you follow bits from the top?
</details>
<details><summary>Hint 3</summary>
A binary trie of all numbers (bit 30 down to bit 0). For each number, walk down, preferring the child with the opposite bit; each time you get it, add that bit to the XOR. Take the max over all numbers.
</details>

## Clarifying Questions
- Can the same element pair with itself? (Yes, giving 0; so a single element answers 0.)
- Negative numbers? (No; all values are 0 ≤ x < 2³¹.)
- Only the value, not the pair? (Yes.)

## Example Walkthrough
All values in example 1 are < 32, so 5 bits are enough. Query 5 = 00101 against the trie: the best path follows 25 = 11001 and gives 11100 = 28.

## Approaches

### 1. All Pairs: O(n²) time, O(1) space
Two loops. Too slow for 2·10⁵.

### 2. Binary Trie ⭐ Go-to: O(31·n) time, O(31·n) space
Insert every number, then query each one greedily.
**Why it's the go-to:** the trie makes the greedy choice explicit and extends to the follow-ups (LC 1707: queries with limits).

### 3. Prefix Set, Bit by Bit: O(31·n) time, O(n) space
Build the answer from the top bit. At bit b, collect the set of every `num` masked to bits 30..b. Let `cand = best | 1 << b`. If some prefix `p` has `p ^ cand` in the set, two numbers achieve `cand`, so keep it. This uses the same greedy idea, without nodes.

## Dry Run (Approach 2)
Query 5 = `00101` (5 bits shown), trie holds 3, 10, 5, 25, 2, 8.

| bit | 5's bit | want | exists? | XOR so far |
|-----|---------|------|---------|------------|
| 4 | 0 | 1 | yes (25) | 10000 |
| 3 | 0 | 1 | yes (25 = 11…) | 11000 |
| 2 | 1 | 0 | yes (25 = 110…) | 11100 |
| 1 | 0 | 1 | no (only 25 left: 1100…) | 11100 |
| 0 | 1 | 0 | no (25 ends in 1) | **11100 = 28** |

## Edge Case Check
- A single number → 0. ✅
- All equal → 0. ✅
- Values using bit 30 (e.g. 2³⁰ and 0) → 2³⁰; the walk starts at bit 30. ✅

## ⚠️ Pitfalls
- **Starting at bit 31 or 32:** harmless for nonnegative ints, but starting at bit 0 (least significant) breaks the greedy.
- **Querying before inserting anything:** query on an empty trie dereferences null. Insert all first, or insert before querying.
- **C++ `1 << 31` on int:** undefined behaviour; values fit in 31 bits, so loop from bit 30.
- **Pointer-based nodes in C++:** 6·10⁶ `new` calls are slow; a flat `vector<array<int, 2>>` is faster.

## 🎯 What the Interviewer Wants
- The greedy argument (a high bit beats all lower bits).
- A binary trie, built and queried in O(31·n).
- The prefix-set alternative, as a bonus.

## Follow-ups
- **Queries with an upper limit (offline, sort + trie):** [LC 1707 Maximum XOR With an Element From Array](../07-1707-maximum-xor-with-an-element-from-array/)
- **The trie itself:** [LC 0208 Implement Trie (Prefix Tree)](../01-0208-implement-trie-prefix-tree/)
- **XOR basics:** [LC 0136 Single Number](../../18-bit-manipulation/01-0136-single-number/)
