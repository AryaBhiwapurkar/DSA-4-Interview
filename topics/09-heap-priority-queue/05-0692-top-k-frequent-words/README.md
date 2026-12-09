---
number: 692
title: Top K Frequent Words
difficulty: Medium
topic: Heap / Priority Queue
pattern: Count + size-k min-heap with an inverted tie-break
link: https://leetcode.com/problems/top-k-frequent-words/
lists: [Interview Extras]
followup_of: ["0347 Top K Frequent Elements"]
related: ["0347 Top K Frequent Elements", "0215 Kth Largest Element in an Array", "0973 K Closest Points to Origin"]
---

# 0692. Top K Frequent Words

## ⚡ 30-Second Summary
**Pattern:** Hash map counts + a heap of size k
**Key insight:** The result order is (frequency desc, word asc). A size-k **min**-heap must keep the *worst* of the current top k on top. That is the lowest frequency, and among equal frequencies the lexicographically **larger** word. That inverted tie-break is the whole trick. Pop the k survivors and reverse them.
**Go-to:** Count + size-k heap, O(n log k) time, O(n) space

## Problem
Return the k most frequent words, sorted by frequency (highest first); words with equal frequency are sorted alphabetically. [LeetCode](https://leetcode.com/problems/top-k-frequent-words/)

**Examples:**
```
Input:  words = ["i","love","leetcode","i","love","coding"], k = 2
Output: ["i","love"]
Why:    "i" and "love" both appear twice; "i" comes first alphabetically.

Input:  words = ["the","day","is","sunny","the","the","the","sunny","is","is"], k = 4
Output: ["the","is","sunny","day"]
Why:    Counts 4, 3, 2, 1.
```

**Constraints:**
- 1 ≤ n ≤ 500; word length ≤ 10; k ≤ number of distinct words.
- Follow-up: O(n log k) time.

## Hints
<details><summary>Hint 1</summary>
First count. Then it's "top k by a custom order". What's the simple O(n log n) way?
</details>
<details><summary>Hint 2</summary>
Sort by (−count, word). For O(n log k), keep only k candidates. Which one must be on top of the heap to be evicted?
</details>
<details><summary>Hint 3</summary>
The worst candidate: smallest count, and on equal counts the alphabetically larger word. Push each word, pop when size > k, then pop everything and reverse.
</details>

## Clarifying Questions
- Tie order? (Alphabetical, ascending.)
- Is k always valid? (Yes, 1 ≤ k ≤ distinct words.)
- Case-sensitive? (Lowercase only.)

## Example Walkthrough
Example 1: counts i 2, love 2, leetcode 1, coding 1. Keep the 2 best: (2, i), (2, love). Order: higher count first, then alphabetical → [i, love].

## Approaches

### 1. Count + Sort: O(n log n) time, O(n) space
Sort the distinct words by (−count, word), take the first k.

### 2. Count + Size-k Heap ⭐ Go-to: O(n log k) time, O(n) space
Min-heap ordered by "worse first": (count asc, word desc).
**Why it's the go-to:** it meets the follow-up, and getting the comparator right is exactly what this problem tests. (Bucket sort by count, with each bucket sorted, is another option.)

## Dry Run (Approach 2)
Example 2, k = 4, counts the 4, is 3, sunny 2, day 1. Distinct words pushed in first-seen order.

| push | heap (worst on top) | size > k? |
|------|---------------------|-----------|
| the(4) | the | no |
| day(1) | day, the | no |
| is(3) | day, is, the | no |
| sunny(2) | day, sunny, is, the | no |

Pop all: day, sunny, is, the → reverse → **[the, is, sunny, day]**.

## Edge Case Check
- All words tie → alphabetical order, the first k. ✅
- k = number of distinct words → everything, ordered. ✅
- One word → [word]. ✅

## ⚠️ Pitfalls
- **Same tie direction in the heap as in the output:** evicts the alphabetically smaller word, which is wrong. The heap's tie-break must be inverted.
- **Forgetting to reverse** after popping a min-heap.
- **Python: `heapq` with (count, word)** compares words ascending; you need descending for ties. Use a wrapper with `__lt__`, or push (count, inverted-word key).
- **C++ comparator semantics:** `priority_queue` puts the "largest" by the comparator on top; write `cmp(a, b)` = "a is better than b".

## 🎯 What the Interviewer Wants
- Counting plus a heap of size k, and justifying O(n log k).
- A correct custom comparator, especially the inverted tie.

## Follow-ups
- **Numbers, no tie rule:** [LC 0347 Top K Frequent Elements](../../01-arrays-hashing/19-0347-top-k-frequent-elements/)
- **Size-k heap basics:** [LC 0215 Kth Largest Element in an Array](../03-0215-kth-largest-element-in-an-array/)
- **Size-k max-heap with a distance key:** [LC 0973 K Closest Points to Origin](../04-0973-k-closest-points-to-origin/)
