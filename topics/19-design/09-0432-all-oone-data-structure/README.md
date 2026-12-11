---
number: 432
title: All O`one Data Structure
difficulty: Hard
topic: Design
pattern: Doubly linked list of count buckets + key -> bucket map
link: https://leetcode.com/problems/all-oone-data-structure/
lists: [Interview Extras]
followup_of: ["0460 LFU Cache"]
related: ["0460 LFU Cache", "0146 LRU Cache", "0895 Maximum Frequency Stack"]
---

# 0432. All O`one Data Structure

## ⚡ 30-Second Summary
**Pattern:** Sorted list of buckets that only ever moves keys to a neighbour
**Key insight:** Counts change by exactly ±1, so a key always moves to the **adjacent** count. Keep a doubly linked list of buckets `(count, set of keys)` in increasing count order, plus `key → its bucket`. inc/dec move the key to the next/previous bucket, creating it if that count doesn't exist yet and deleting the old bucket if it empties. Min key = any key in the first bucket, max key = any key in the last.
**Go-to:** Bucket linked list, O(1) for all four operations, O(n) space

## Problem
Design a structure of string counts with `inc(key)` (add 1, inserting the key with count 1 if new), `dec(key)` (subtract 1, removing the key at 0; the key is guaranteed to exist), `getMaxKey()` and `getMinKey()` (any key with the max / min count, or "" if empty). All operations should be O(1) on average. [LeetCode](https://leetcode.com/problems/all-oone-data-structure/)

**Examples:**
```
Input:  ["AllOne","inc","inc","getMaxKey","getMinKey","inc","getMaxKey","getMinKey"]
        [[],["hello"],["hello"],[],[],["leet"],[],[]]
Output: [null,null,null,"hello","hello",null,"hello","leet"]
Why:    hello reaches 2 and is both max and min; leet joins at 1 and becomes the min.
```

**Constraints:**
- Keys are lowercase, length ≤ 10; up to 5·10⁴ calls; dec is only called on existing keys.

## Hints
<details><summary>Hint 1</summary>
A count map plus scanning gives O(n) for getMax/getMin. What property of inc/dec could keep things sorted cheaply?
</details>
<details><summary>Hint 2</summary>
Counts only change by 1, so a key moves to a neighbouring count. Which structure keeps groups sorted and allows O(1) insert/delete next to a known node?
</details>
<details><summary>Hint 3</summary>
A doubly linked list of buckets (count, keys) sorted by count, and a map key → bucket node. Move the key to the next/previous bucket, creating or deleting buckets as needed.
</details>

## Clarifying Questions
- Which key if several share the max/min? (Any one.)
- Can dec be called on a missing key? (No, guaranteed to exist.)
- What do the getters return when empty? ("".)

## Example Walkthrough
inc hello → bucket list [1:{hello}]. inc hello → [2:{hello}] (bucket 1 emptied and removed). Max = min = hello. inc leet → [1:{leet}] ↔ [2:{hello}]. Max hello (last bucket), min leet (first bucket).

## Approaches

### 1. Count Map + Scan: O(1) inc/dec, O(n) getMax/getMin, O(n) space
Plain `key → count`; the getters scan every key. Simple, but fails the O(1) requirement.

### 2. Doubly Linked List of Count Buckets ⭐ Go-to: O(1) everything, O(n) space
**Why it's the go-to:** it meets the required O(1) bound and reuses the LRU/LFU linked-list skills. (A sorted map count → keys gives O(log n), a fine stepping stone.)

## Dry Run (Approach 2)
inc x, inc y, inc y, inc z ×3, then dec z ×3.

| op | bucket list after |
|----|-------------------|
| inc x | [1:{x}] |
| inc y, inc y | [1:{x}] [2:{y}] |
| inc z ×3 | [1:{x}] [2:{y}] [3:{z}] → max z, min x |
| dec z | [1:{x}] [2:{y,z}] |
| dec z | [1:{x,z}] [2:{y}] |
| dec z | [1:{x}] [2:{y}] → max y, min x |

## Edge Case Check
- Empty structure → both getters return "". ✅
- dec to 0 → key removed entirely; bucket deleted if empty. ✅
- Single key → it is both max and min. ✅

## ⚠️ Pitfalls
- **Inserting the new bucket on the wrong side:** inc creates count + 1 right **after** the current bucket; dec creates count − 1 right **before** it.
- **Deleting the old bucket too early:** create/link the neighbour first, then remove the emptied bucket (otherwise you lose your position).
- **C++ list iterators:** `std::list` iterators stay valid across other inserts/erases, which is what makes storing them in the map safe; a `vector` would not work.

## 🎯 What the Interviewer Wants
- Exploiting the ±1 changes to keep buckets sorted for free.
- Clean linked-list surgery with a key → node map, like LRU/LFU.

## Follow-ups
- **Frequency buckets with eviction:** [LC 0460 LFU Cache](../08-0460-lfu-cache/)
- **The base pattern (map + linked list):** [LC 0146 LRU Cache](../../06-linked-list/27-0146-lru-cache/)
- **Group by frequency as stacks:** [LC 0895 Maximum Frequency Stack](../06-0895-maximum-frequency-stack/)
