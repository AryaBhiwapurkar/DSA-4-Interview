---
number: 362
title: Design Hit Counter
difficulty: Medium
topic: Design
pattern: Queue of timestamps (sliding time window); 300 ring buckets for heavy traffic
link: https://leetcode.com/problems/design-hit-counter/
lists: [Interview Extras]
followup_of: []
related: ["0933 Number of Recent Calls", "0622 Design Circular Queue", "0359 Logger Rate Limiter"]
---

# 0362. Design Hit Counter

## ⚡ 30-Second Summary
**Pattern:** Sliding window over time
**Key insight:** Timestamps arrive in non-decreasing order, so old hits always sit at the front. Keep a queue of hit times; on `getHits(t)`, pop everything with time ≤ t − 300 and return the queue size. Each hit is pushed and popped once, so it's O(1) amortized. If there can be millions of hits per second, switch to 300 ring buckets (time, count): memory is fixed and getHits is O(300).
**Go-to:** Queue of timestamps, O(1) amortized per call, O(hits in window) space

## Problem
(LeetCode Premium.) Count hits received in the past 5 minutes. `hit(timestamp)` records a hit, and `getHits(timestamp)` returns the number of hits in the window (timestamp − 300, timestamp]. Timestamps are in seconds and never decrease across calls. [LeetCode](https://leetcode.com/problems/design-hit-counter/)

**Examples:**
```
Input:  ["HitCounter","hit","hit","hit","getHits","hit","getHits","getHits"]
        [[],[1],[2],[3],[4],[300],[300],[301]]
Output: [null,null,null,null,3,null,4,3]
Why:    At 300 all four hits (1, 2, 3, 300) are inside the window. At 301
        the hit at time 1 is exactly 300 seconds old, so it has expired.
```

**Constraints:**
- 1 ≤ timestamp ≤ 2·10⁹; calls arrive in chronological order; at most 300 calls.
- Follow-up: what if the number of hits per second is huge?

## Hints
<details><summary>Hint 1</summary>
Calls come in time order. Where are the hits that expire first?
</details>
<details><summary>Hint 2</summary>
At the front of a queue. Pop while the front is too old. Exactly which age counts as too old?
</details>
<details><summary>Hint 3</summary>
Expired means front ≤ t − 300. For the follow-up, keep 300 slots indexed by t % 300, each storing (time, count); a slot whose time is stale is reset on hit and ignored in getHits.
</details>

## Clarifying Questions
- Is the window inclusive? (Hits in (t − 300, t], so a hit exactly 300 s old has expired.)
- Are timestamps monotonic? (Yes, non-decreasing.)
- Many hits in the same second? (Yes, that's the follow-up.)

## Example Walkthrough
Queue after hits 1, 2, 3: [1, 2, 3]. getHits(4): nothing ≤ −296 → 3. hit(300) → [1, 2, 3, 300]. getHits(300): nothing ≤ 0 → 4. getHits(301): pop 1 (≤ 1) → 3.

## Approaches

### 1. Queue of Timestamps ⭐ Go-to: O(1) amortized per call, O(hits in window) space
**Why it's the go-to:** the simplest correct design, and it's the sliding-window idea interviewers expect first.

### 2. 300 Ring Buckets: O(1) hit, O(300) getHits, O(300) space
`times[t % 300]` and `counts[t % 300]`. On hit, reset the slot if its time differs, then increment. getHits sums counts whose `t − times[i] < 300`.
This is the follow-up answer: memory doesn't grow with traffic.

## Dry Run (Approach 1)
Hits at 1, 1, 1, then getHits(300), getHits(301): the window boundary and repeated seconds.

| op | pop while front ≤ t − 300 | queue after | output |
|----|---------------------------|-------------|--------|
| hit(1) ×3 | – | [1, 1, 1] | null ×3 |
| getHits(300) | 1 ≤ 0? no | [1, 1, 1] | 3 |
| getHits(301) | 1 ≤ 1? yes ×3 | [] | 0 |

(Buckets give the same answers: slot 1 holds (1, 3); at 301, 301 − 1 = 300 is not < 300, so it's skipped.)

## Edge Case Check
- A hit exactly 300 s old → expired. ✅
- Many hits in one second → queue grows (approach 1) but buckets don't. ✅
- getHits before any hit → 0. ✅

## ⚠️ Pitfalls
- **Off-by-one on the window:** keep `> t − 300`; a hit at t − 300 doesn't count.
- **Buckets without a time stamp:** a slot reused 300 s later would add old counts.
- **Unbounded queue under heavy traffic:** that's why the follow-up asks for buckets (or a queue of (time, count) pairs).
- **Concurrency:** real counters need a lock or atomic counters per bucket.

## 🎯 What the Interviewer Wants
- The queue solution with the right window boundary.
- The memory problem at scale and the ring-bucket fix.
- Discussion of distributed counters (shard per server, then sum).

## Follow-ups
- **Same queue, one method:** LC 0933 Number of Recent Calls (not added yet)
- **Ring buffer basics:** [LC 0622 Design Circular Queue](../03-0622-design-circular-queue/)
- **Rate limit per message:** [LC 0359 Logger Rate Limiter](../01-0359-logger-rate-limiter/)
