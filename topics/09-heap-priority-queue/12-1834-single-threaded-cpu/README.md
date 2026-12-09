---
number: 1834
title: Single-Threaded CPU
difficulty: Medium
topic: Heap / Priority Queue
pattern: Sort by arrival + min-heap of available jobs (event simulation)
link: https://leetcode.com/problems/single-threaded-cpu/
lists: [Interview Extras]
followup_of: []
related: ["0621 Task Scheduler", "0502 IPO", "0253 Meeting Rooms II"]
---

# 1834. Single-Threaded CPU

## ⚡ 30-Second Summary
**Pattern:** Simulation with two queues: sorted arrivals + a min-heap of ready jobs
**Key insight:** Sort task indices by enqueue time. Keep a clock. Move every task that has arrived (`enqueue ≤ time`) into a min-heap keyed by (processing time, index), then run the top. If the heap is empty, jump the clock to the next arrival instead of ticking.
**Go-to:** Sort + min-heap, O(n log n) time, O(n) space

## Problem
Tasks have `[enqueueTime, processingTime]`. A single CPU, whenever idle, picks the available task with the shortest processing time (ties: smallest index) and runs it to completion. If nothing is available it waits. Return the order in which the tasks are processed. [LeetCode](https://leetcode.com/problems/single-threaded-cpu/)

**Examples:**
```
Input:  tasks = [[1,2],[2,4],[3,2],[4,1]]
Output: [0,2,3,1]
Why:    Task 0 runs at t=1..3; then tasks 1 and 2 are waiting, and 2 is shorter; at t=5 task 3 (1 unit) beats 1.

Input:  tasks = [[7,10],[7,12],[7,5],[7,4],[7,2]]
Output: [4,3,2,0,1]
Why:    Everything arrives together, so they run shortest first.
```

**Constraints:**
- 1 ≤ n ≤ 10⁵; times up to 10⁹, so the clock can reach ~10¹⁴ (needs 64-bit).

## Hints
<details><summary>Hint 1</summary>
At any moment, which tasks are candidates, and which one is chosen?
</details>
<details><summary>Hint 2</summary>
Those already enqueued; the one with the smallest (processing time, index). Which data structure gives that minimum quickly while tasks keep arriving?
</details>
<details><summary>Hint 3</summary>
Sort indices by enqueue time. Loop: if the heap is empty, jump time to the next arrival. Push all arrivals with enqueue ≤ time. Pop, append the index, add its processing time to the clock.
</details>

## Clarifying Questions
- Tie-break? (Shorter processing time, then smaller index.)
- Is a task that arrives exactly when the CPU frees up available? (Yes: enqueue ≤ time.)
- Can the CPU stay idle? (Yes, until the next arrival.)

## Example Walkthrough
Example 1: t = 0, nothing ready → jump to 1. Run 0 → t = 3. Ready: 1 (4), 2 (2) → run 2 → t = 5. Ready: 1 (4), 3 (1) → run 3 → t = 6. Run 1 → t = 10.

## Approaches

### 1. Scan for the Best Task Each Step: O(n²) time, O(n) space
Each round, scan all unfinished tasks for the best available one; if none, jump to the earliest unfinished arrival.

### 2. Sort + Min-heap ⭐ Go-to: O(n log n) time, O(n) space
Every task enters and leaves the heap once.
**Why it's the go-to:** this is the standard "arrivals + ready queue" simulation and shows up in many scheduling problems.

## Dry Run (Approach 2)
tasks = [[1,2],[2,4],[3,2],[4,1]], arrival order 0, 1, 2, 3.

| time | push (proc, idx) | heap | run | new time |
|------|------------------|------|-----|----------|
| 0 → 1 (jump) | (2,0) | (2,0) | 0 | 3 |
| 3 | (4,1), (2,2) | (2,2), (4,1) | 2 | 5 |
| 5 | (1,3) | (1,3), (4,1) | 3 | 6 |
| 6 | – | (4,1) | 1 | 10 → **[0,2,3,1]** |

## Edge Case Check
- One task → [0]. ✅
- Idle gap between tasks ([[5,2],[1,1]]) → jump, not tick by tick. ✅
- Clock beyond 2³¹ ([[1,10⁹],[1,10⁹],[2,1]]) → 64-bit time. ✅
- All arrive together → pure shortest-job-first by (proc, idx). ✅

## ⚠️ Pitfalls
- **Ticking the clock by 1 when idle:** with times up to 10⁹, that times out. Jump to the next arrival.
- **int clock in C++:** the sum of processing times overflows; use `long long`.
- **Sorting the tasks themselves:** you lose the original indices. Sort an index array (or attach the index).
- **Heap key without the index:** ties on processing time must go to the smaller index.

## 🎯 What the Interviewer Wants
- A clean event simulation: arrivals pointer + ready heap + clock jumps.
- Correct tie-breaking and overflow awareness.

## Follow-ups
- **Cooldown scheduling:** [LC 0621 Task Scheduler](../10-0621-task-scheduler/)
- **Unlock by threshold, pick the best from a heap:** [LC 0502 IPO](../16-0502-ipo/)
- **Many machines (rooms) instead of one:** [LC 0253 Meeting Rooms II](../../16-intervals/09-0253-meeting-rooms-ii/)
