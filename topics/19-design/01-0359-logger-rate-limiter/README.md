---
number: 359
title: Logger Rate Limiter
difficulty: Easy
topic: Design
pattern: Hash map message -> next allowed timestamp
link: https://leetcode.com/problems/logger-rate-limiter/
lists: [Interview Extras]
followup_of: []
related: ["0362 Design Hit Counter", "0706 Design HashMap", "0933 Number of Recent Calls"]
---

# 0359. Logger Rate Limiter

## ⚡ 30-Second Summary
**Pattern:** Hash map of per-key state
**Key insight:** Each message only needs one number: the earliest time it may be printed again. On a call at time t, print iff `t ≥ next[msg]` (or msg is new), and then set `next[msg] = t + 10`. Calls that don't print change nothing. Timestamps arrive in non-decreasing order.
**Go-to:** Hash map, O(1) per call, O(m) space for m distinct messages

## Problem
(LeetCode Premium.) Messages arrive with timestamps (seconds, non-decreasing). A message may be printed only if the same message wasn't printed in the previous 10 seconds. Design `shouldPrintMessage(timestamp, message)` returning whether to print it. [LeetCode](https://leetcode.com/problems/logger-rate-limiter/)

**Examples:**
```
Input:  ["Logger","shouldPrintMessage" x6]
        [[],[1,"foo"],[2,"bar"],[3,"foo"],[8,"bar"],[10,"foo"],[11,"foo"]]
Output: [null,true,true,false,false,false,true]
Why:    "foo" printed at 1 is blocked until 11; "bar" printed at 2 is blocked until 12.
```

**Constraints:**
- 0 ≤ timestamp ≤ 10⁹, non-decreasing; up to 10⁴ calls.

## Hints
<details><summary>Hint 1</summary>
For one message, what single number decides whether it can print now?
</details>
<details><summary>Hint 2</summary>
Store, per message, the time it becomes printable again. What happens to it on a blocked call?
</details>
<details><summary>Hint 3</summary>
Map message → next allowed time. Print iff the message is absent or t ≥ stored time; only then store t + 10.
</details>

## Clarifying Questions
- Is the window exactly 10 seconds, with t + 10 allowed? (Yes: printed at 1, allowed again at 11.)
- Do blocked calls reset the timer? (No.)
- Are timestamps sorted? (Non-decreasing, which enables the queue cleanup.)

## Example Walkthrough
foo@1 → new → print, next[foo] = 11. bar@2 → print, next[bar] = 12. foo@3 < 11 → no. bar@8 < 12 → no. foo@10 < 11 → no. foo@11 ≥ 11 → print, next[foo] = 21.

## Approaches

### 1. Queue + Set of Recent Messages: O(1) amortized per call, O(recent) space
Keep a queue of (time, msg) printed in the last 10 seconds and a set of those messages. Before each call, pop entries older than t − 10 and remove them from the set; print iff msg isn't in the set. Memory stays bounded by recent traffic.

### 2. Hash Map of Next Allowed Time ⭐ Go-to: O(1) per call, O(m) space
**Why it's the go-to:** two lines. Mention approach 1 if asked about memory for millions of distinct messages.

## Dry Run (Approach 2)
| call | next[msg] before | print? | next after |
|------|------------------|--------|------------|
| 1 foo | – | true | 11 |
| 2 bar | – | true | 12 |
| 3 foo | 11 | false | 11 |
| 8 bar | 12 | false | 12 |
| 10 foo | 11 | false | 11 |
| 11 foo | 11 | **true** | 21 |

## Edge Case Check
- Same message twice at the same timestamp → second is false. ✅
- Gap of exactly 10 → allowed. ✅
- Many distinct messages → map grows (see approach 1 / cleanup follow-up). ✅

## ⚠️ Pitfalls
- **Updating the time on blocked calls:** that extends the block and gives wrong answers.
- **Off-by-one on the window:** printable again at `t + 10`, so compare with `≥`.
- **C++ `map[msg]` on lookup** inserts 0 for new messages; with timestamp 0 that's still correct here (0 ≥ 0), but use `find` to be explicit.

## 🎯 What the Interviewer Wants
- The minimal state per key and an O(1) solution.
- Discussing memory growth, cleanup, and concurrency (locks per key) as follow-ups.

## Follow-ups
- **Count hits in a sliding window:** [LC 0362 Design Hit Counter](../04-0362-design-hit-counter/)
- **Recent calls in the last 3000 ms (queue):** LC 0933 Number of Recent Calls (not added yet)
- **Build the hash map yourself:** [LC 0706 Design HashMap](../02-0706-design-hashmap/)
