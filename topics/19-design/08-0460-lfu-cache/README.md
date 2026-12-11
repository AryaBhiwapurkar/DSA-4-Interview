---
number: 460
title: LFU Cache
difficulty: Hard
topic: Design
pattern: Key map + frequency → recency list buckets + minFreq
link: https://leetcode.com/problems/lfu-cache/
lists: [Interview Extras]
followup_of: ["0146 LRU Cache"]
related: ["0146 LRU Cache", "0716 Max Stack", "0432 All O`one Data Structure"]
---

# 0460. LFU Cache

## ⚡ 30-Second Summary
**Pattern:** LRU lists, one per frequency
**Key insight:** Evict the least frequently used key, and among ties the least recently used. So group keys by frequency, and inside each group keep LRU order (a linked list or an ordered dict). Track `minFreq`. A frequency only ever goes up by 1, so `minFreq` changes in just two ways: it becomes `f + 1` when the last key leaves bucket `minFreq`, and it resets to 1 when a new key is inserted. Every operation is then O(1).
**Go-to:** key → (value, freq) + freq → recency list + minFreq, O(1) per op, O(capacity) space

## Problem
Design a cache with a fixed capacity. `get(key)` returns the value or −1. `put(key, value)` inserts or updates. When the cache is full and a new key arrives, first evict the key with the lowest use count; break ties by least recent use. Both `get` and `put` count as a use. Target O(1) per operation. [LeetCode](https://leetcode.com/problems/lfu-cache/)

**Examples:**
```
Input:  ["LFUCache","put","put","get","put","get","get","put","get","get","get"]
        [[2],[1,1],[2,2],[1],[3,3],[2],[3],[4,4],[1],[3],[4]]
Output: [null,null,null,1,null,-1,3,null,-1,3,4]
Why:    get(1) makes key 1 used twice, so put(3) evicts key 2 (used once).
        Keys 1 and 3 are then both used twice; key 1 was used less recently,
        so put(4) evicts it.
```

**Constraints:**
- 1 ≤ capacity ≤ 10⁴ (LeetCode once allowed 0, so handle it); at most 2·10⁵ calls.

## Hints
<details><summary>Hint 1</summary>
Compare with LRU Cache. What extra information decides who gets evicted?
</details>
<details><summary>Hint 2</summary>
Group keys by their use count. Inside a group, which order do you need? How do you find the lowest non-empty group in O(1)?
</details>
<details><summary>Hint 3</summary>
freq → list in recency order, key → (value, freq, position). On a use: remove from list f, append to list f + 1; if list f was minFreq and is now empty, minFreq = f + 1. On insert of a new key: evict the oldest key in list minFreq, then set minFreq = 1.
</details>

## Clarifying Questions
- Does `put` on an existing key count as a use? (Yes, it bumps the frequency.)
- Tie-break? (Least recently used among the lowest frequency.)
- Capacity 0? (Every put is a no-op.)

## Example Walkthrough
cap 2: put(1), put(2) → both freq 1, minFreq 1. get(1) → key 1 moves to freq 2. put(3): full → evict the oldest in freq 1 → key 2; insert 3 with freq 1, minFreq 1. get(2) → −1. get(3) → freq 2; bucket 1 is now empty, so minFreq = 2. put(4): evict the oldest in freq 2 → key 1 (used before 3). Then 1 → −1, 3 → 3, 4 → 4.

## Approaches

### 1. Map + Use Counter + Timestamp, Scan on Evict: O(1) get, O(n) put when full, O(n) space
Store (value, freq, lastUsed) per key. On eviction, scan for the smallest (freq, lastUsed).

### 2. Frequency Buckets of LRU Lists ⭐ Go-to: O(1) per op, O(capacity) space
**Why it's the go-to:** it's the O(1) design asked for, and it reuses the LRU idea, which interviewers expect you to build on.

## Dry Run (Approach 2)
cap 2, the second half of the example.

| op | buckets (freq: oldest → newest) | minFreq | output |
|----|---------------------------------|---------|--------|
| after put(3) | 1: [3], 2: [1] | 1 | null |
| get(3) | 1: [], 2: [1, 3] | 2 (bucket 1 emptied) | 3 |
| put(4) | evict 1 (oldest in 2) → 1: [4], 2: [3] | 1 | null |
| get(1) | unchanged | 1 | −1 |
| get(3) | 1: [4], 3: [3] | 1 | 3 |
| get(4) | 2: [4], 3: [3] | 2 | 4 |

## Edge Case Check
- Capacity 0 → put does nothing, get → −1. ✅
- put on an existing key → update the value and bump its frequency, no eviction. ✅
- All keys at the same frequency → falls back to LRU. ✅

## ⚠️ Pitfalls
- **Evicting before checking if the key already exists:** an update must never evict.
- **Recomputing minFreq by scanning:** breaks O(1); it only changes by +1 on a use or resets to 1 on an insert.
- **Leaving empty buckets** makes minFreq point at nothing; update minFreq when bucket f empties.
- **C++ `list::iterator` invalidation:** store the iterator and re-take it after `splice`/insert into the new list.
- **Capacity 0:** with the eviction-first order, an unguarded put would try to evict from an empty bucket.

## 🎯 What the Interviewer Wants
- Building on LRU with a clear statement of the eviction rule.
- O(1) argument, especially how minFreq is maintained without scanning.
- Correct handling of updates vs inserts.

## Follow-ups
- **Recency only:** [LC 0146 LRU Cache](../../06-linked-list/27-0146-lru-cache/)
- **Several views with lazy deletion:** [LC 0716 Max Stack](../07-0716-max-stack/)
- **Max and min key by count, O(1):** [LC 0432 All O`one Data Structure](../09-0432-all-oone-data-structure/)
