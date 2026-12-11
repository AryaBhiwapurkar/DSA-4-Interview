---
number: 895
title: Maximum Frequency Stack
difficulty: Hard
topic: Design
pattern: Frequency map + one stack per frequency level
link: https://leetcode.com/problems/maximum-frequency-stack/
lists: [Interview Extras]
followup_of: []
related: ["0716 Max Stack", "0460 LFU Cache", "0155 Min Stack"]
---

# 0895. Maximum Frequency Stack

## ⚡ 30-Second Summary
**Pattern:** Bucket by frequency, each bucket a stack
**Key insight:** When x is pushed for the k-th time, put it on stack `group[k]`. A value with frequency f then sits in **every** group 1..f, and the top of the highest non-empty group is exactly "most frequent, most recent". Pop from `group[maxFreq]`, decrement that value's count, and lower maxFreq when the group empties. No heap, no searching.
**Go-to:** freq map + group stacks, O(1) push and pop, O(n) space

## Problem
Design a stack where `push(x)` adds x and `pop()` removes and returns the most frequent element; ties go to the one pushed most recently. [LeetCode](https://leetcode.com/problems/maximum-frequency-stack/)

**Examples:**
```
Input:  ["FreqStack","push","push","push","push","push","push","pop","pop","pop","pop"]
        [[],[5],[7],[5],[7],[4],[5],[],[],[],[]]
Output: [null,null,null,null,null,null,null,5,7,5,4]
Why:    5 has count 3, so it pops first. Then 5 and 7 tie at 2 and 7 is more
        recent. Then 5 (still at 2) pops. Finally all are at 1 and 4 is the
        most recently pushed.
```

**Constraints:**
- Values up to 10⁹; up to 2·10⁴ calls; pop is only called on a non-empty stack.

## Hints
<details><summary>Hint 1</summary>
A heap keyed by (frequency, push time) works in O(log n). Can you avoid the log?
</details>
<details><summary>Hint 2</summary>
Frequencies only change by ±1 per operation. What if you group elements by "the count they reached when pushed"?
</details>
<details><summary>Hint 3</summary>
group[k] is a stack of values pushed for their k-th time. Pop from group[maxFreq]; if it empties, maxFreq decreases by one.
</details>

## Clarifying Questions
- Tie-break? (Most recently pushed among the most frequent.)
- Does pop lower the element's frequency? (Yes, by one.)
- Pop on empty? (Never called.)

## Example Walkthrough
After the six pushes: group[1] = [5,7,4], group[2] = [5,7], group[3] = [5], maxFreq = 3. Pops: 5 (group 3 empties → maxFreq 2), 7, 5 (group 2 empties → maxFreq 1), 4.

## Approaches

### 1. Max-heap of (freq, pushIndex, value): O(log n) per op, O(n) space
Each push adds `(freq[x], index, x)`. Pop takes the heap top (highest freq, then latest index) and decrements freq[x]. Old entries stay valid because each records the frequency at that push.

### 2. Frequency Map + Group Stacks ⭐ Go-to: O(1) per op, O(n) space
**Why it's the go-to:** constant time with two plain hash maps of stacks, and it's what interviewers are hoping to see.

## Dry Run (Approach 2)
| op | freq after | group stacks | maxFreq | returns |
|----|-----------|--------------|---------|---------|
| push 5,7,5,7,4,5 | 5:3 7:2 4:1 | 1:[5,7,4] 2:[5,7] 3:[5] | 3 | – |
| pop | 5:2 | 3:[] | 2 | 5 |
| pop | 7:1 | 2:[5] | 2 | 7 |
| pop | 5:1 | 2:[] | 1 | 5 |
| pop | 4:0 | 1:[5,7] | 1 | 4 |

## Edge Case Check
- All distinct values → behaves like a normal stack. ✅
- One value pushed repeatedly → pops it back repeatedly. ✅
- Interleaved push/pop → maxFreq can rise again after falling. ✅

## ⚠️ Pitfalls
- **Removing x from lower groups on pop:** don't; x at frequency f must stay in groups 1..f−1.
- **Recomputing maxFreq by scanning:** it only ever drops by one, when group[maxFreq] empties.
- **Python heap version:** heapq is a min-heap; push `(-freq, -index, x)`.

## 🎯 What the Interviewer Wants
- The insight that a value lives in every group up to its frequency.
- O(1) operations, with the heap as a stepping stone.

## Follow-ups
- **Remove the max value instead of the most frequent:** [LC 0716 Max Stack](../07-0716-max-stack/)
- **Evict least frequent, then least recent:** [LC 0460 LFU Cache](../08-0460-lfu-cache/)
- **Track the minimum alongside the stack:** [LC 0155 Min Stack](../../04-stack/07-0155-min-stack/)
