---
number: 630
title: Course Schedule III
difficulty: Hard
topic: Heap / Priority Queue
pattern: Sort by deadline, max-heap of durations, swap out the longest when late
link: https://leetcode.com/problems/course-schedule-iii/
lists: [Interview Extras]
followup_of: []
related: ["0435 Non-overlapping Intervals", "0502 IPO", "1383 Maximum Performance of a Team"]
---

# 0630. Course Schedule III

## ⚡ 30-Second Summary
**Pattern:** Greedy with regret (exchange argument)
**Key insight:** Take courses in deadline order and add each one to the schedule. If the total time now passes the current deadline, drop the **longest** course taken so far (max-heap). Dropping the longest keeps the count the same as before this course while freeing the most time, so the schedule stays as "cheap" as possible for later courses.
**Go-to:** Sort + max-heap, O(n log n) time, O(n) space

## Problem
Each course has a duration and a last day by which it must be finished. You take courses one at a time, starting on day 1, with no overlap. Return the maximum number of courses you can complete. [LeetCode](https://leetcode.com/problems/course-schedule-iii/)

**Examples:**
```
Input:  courses = [[100,200],[200,1300],[1000,1250],[2000,3200]]
Output: 3
Why:    Take 100 (ends day 100), 1000 (ends 1100), 200 (ends 1300). The 2000-day
        course would end on day 3300, past its 3200 deadline.

Input:  courses = [[1,2]]
Output: 1
Why:    It finishes on day 1, before day 2.

Input:  courses = [[3,2],[4,3]]
Output: 0
Why:    Each course is longer than its own deadline.
```

**Constraints:**
- 1 ≤ n ≤ 10⁴; duration, lastDay ≤ 10⁴.

## Hints
<details><summary>Hint 1</summary>
If you've chosen a set of courses, in what order should you take them to give each the best chance of meeting its deadline?
</details>
<details><summary>Hint 2</summary>
Earliest deadline first. So process courses by deadline. When adding one makes you late, you must drop something. Which course is the best to drop?
</details>
<details><summary>Hint 3</summary>
The longest one taken so far (it might be the new one). Keep the durations in a max-heap and the total time; if total > current deadline, pop the max and subtract it. The answer is the heap size.
</details>

## Clarifying Questions
- Can a course with duration > lastDay ever be taken? (No.)
- Do courses have to be taken in the input order? (No, any order.)
- Can two courses run in parallel? (No.)

## Example Walkthrough
Example 1 sorted by deadline: (100,200), (1000,1250), (200,1300), (2000,3200).
Time goes 100 → 1100 → 1300, all on time. Adding 2000 gives 3300 > 3200, so pop the longest (2000 itself) → 3 courses.

## Approaches

### 1. Sort by Deadline + DP over Time: O(n · D) time, O(D) space
`dp[t]` = most courses whose total duration is exactly t (all deadlines met). For each course in deadline order, update `dp[t] = max(dp[t], dp[t − d] + 1)` for t from lastDay down to d (0/1 knapsack). D = max deadline.

### 2. Sort by Deadline + Max-heap ⭐ Go-to: O(n log n) time, O(n) space
As above.
**Why it's the go-to:** O(n log n) regardless of the day range, and a few lines of code; the exchange argument is the interview talking point.

## Dry Run (Approach 2)
courses = [[5,5],[4,6],[2,6]] (already in deadline order).

| course | push | time | late? | pop | heap |
|--------|------|------|-------|-----|------|
| (5,5) | 5 | 5 | no | – | {5} |
| (4,6) | 4 | 9 | 9 > 6 | 5 → time 4 | {4} |
| (2,6) | 2 | 6 | no | – | {4, 2} |

Answer **2** (the 4-day and 2-day courses).

## Edge Case Check
- A course longer than its deadline → pushed, then popped immediately. ✅
- Equal deadlines → any order among them works. ✅
- All courses fit → nothing is popped; answer n. ✅

## ⚠️ Pitfalls
- **Sorting by duration** (shortest first) fails: a short course with a late deadline can push out urgent ones.
- **Popping only when the new course is the longest:** always pop the overall max; it may be an earlier course.
- **Using `while` vs `if`:** one pop is enough, since the popped course is at least as long as the new one.
- **Python `heapq` is a min-heap:** push `-duration`.

## 🎯 What the Interviewer Wants
- Earliest-deadline-first ordering, plus the "replace the longest" exchange argument.
- Knowing the DP alternative and why the heap is faster.

## Follow-ups
- **Max non-overlapping intervals (sort by end):** [LC 0435 Non-overlapping Intervals](../../16-intervals/07-0435-non-overlapping-intervals/)
- **Sort + heap greedy:** [LC 0502 IPO](../18-0502-ipo/)
- **Sort by one key, heap the other:** [LC 1383 Maximum Performance of a Team](../20-1383-maximum-performance-of-a-team/)
