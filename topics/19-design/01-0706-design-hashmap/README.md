---
number: 706
title: Design HashMap
difficulty: Easy
topic: Design
pattern: Bucket array + separate chaining
link: https://leetcode.com/problems/design-hashmap/
lists: [Interview Extras]
followup_of: []
related: ["0705 Design HashSet", "0146 LRU Cache", "0380 Insert Delete GetRandom O(1)"]
---

# 0706. Design HashMap

## ⚡ 30-Second Summary
**Pattern:** Hash function → bucket → short list
**Key insight:** A hash map is an array of buckets. `hash(key) % B` picks a bucket, and each bucket holds a small list of (key, value) pairs that collided there. With a prime B and keys spread out, buckets stay short, so every operation is O(1) on average. The trick answer (an array of size 10⁶ + 1) works only because the keys are bounded.
**Go-to:** Separate chaining, O(1) average per operation, O(B + n) space

## Problem
Build a hash map from scratch (no built-in hash tables) with `put(key, value)` (insert or overwrite), `get(key)` (value or −1) and `remove(key)`. [LeetCode](https://leetcode.com/problems/design-hashmap/)

**Examples:**
```
Input:  ["MyHashMap","put","put","get","get","put","get","remove","get"]
        [[],[1,1],[2,2],[1],[3],[2,1],[2],[2],[2]]
Output: [null,null,null,1,-1,null,1,null,-1]
Why:    get(3) misses, put(2,1) overwrites the old 2, and after remove(2)
        the key is gone again.
```

**Constraints:**
- 0 ≤ key, value ≤ 10⁶; at most 10⁴ calls.

## Hints
<details><summary>Hint 1</summary>
The keys are bounded. What's the laziest structure that gives O(1)? Why might an interviewer not accept it?
</details>
<details><summary>Hint 2</summary>
Use a fixed number of buckets and map each key to one with `key % B`. What happens when two keys land in the same bucket?
</details>
<details><summary>Hint 3</summary>
Each bucket is a list of (key, value). put: scan the bucket, overwrite if found, else append. get/remove: scan the bucket. Pick B prime, around 1000.
</details>

## Clarifying Questions
- Key and value range? (0..10⁶, so −1 is a safe "missing" marker.)
- Expected number of keys? (Up to 10⁴; that sizes the bucket count.)
- Need resizing? (Not here; mention it as the follow-up.)

## Example Walkthrough
With B = 1009: put(1,1) and put(2,2) go to buckets 1 and 2. get(1) scans bucket 1 → 1. get(3) scans empty bucket 3 → −1. put(2,1) finds key 2 in bucket 2 and overwrites. remove(2) deletes it, so get(2) → −1.

## Approaches

### 1. Direct-address Array: O(1) per op, O(U) space (U = 10⁶ + 1)
`data[key] = value`, with −1 meaning empty. Only possible because keys are small integers.

### 2. Separate Chaining ⭐ Go-to: O(1) average per op (O(n / B) worst bucket), O(B + n) space
Array of B buckets, each a list of pairs.
**Why it's the go-to:** it's the real hash-map design the question is testing, and it's short to code.

## Dry Run (Approach 2)
B = 1009, keys 5 and 1014 collide (both ≡ 5).

| op | bucket 5 after | output |
|----|----------------|--------|
| put(5, 50) | [(5,50)] | null |
| put(1014, 7) | [(5,50), (1014,7)] | null |
| get(1014) | unchanged | 7 |
| remove(5) | [(1014,7)] | null |
| get(5) | unchanged | −1 |
| get(1014) | unchanged | 7 |

## Edge Case Check
- Overwrite an existing key → no duplicate pair. ✅
- Remove a missing key → no-op. ✅
- Colliding keys → both kept in one bucket. ✅
- Key 0 → bucket 0, treated like any other. ✅

## ⚠️ Pitfalls
- **put appending without checking** for the key first creates duplicates, so get may return a stale value.
- **Non-prime or tiny bucket count:** patterned keys pile into a few buckets.
- **C++ erasing while iterating** a bucket: erase and return immediately, or use the returned iterator.
- **Python `[[]] * B`** makes B references to the same list; use a comprehension.

## 🎯 What the Interviewer Wants
- Hash → bucket → collision handling, explained in plain words.
- Load factor and resizing (rehash into 2B when n / B grows) as the follow-up.
- Awareness of open addressing (linear probing) as the alternative to chaining.

## Follow-ups
- **Keys only:** LC 0705 Design HashSet (not added yet)
- **Add recency eviction on top of a map:** [LC 0146 LRU Cache](../../06-linked-list/24-0146-lru-cache/)
- **Map + array for O(1) random pick:** [LC 0380 Insert Delete GetRandom O(1)](../../01-arrays-hashing/36-0380-insert-delete-getrandom-o1/)
- **Resizing:** double B and rehash every entry when n / B passes ~0.75.
