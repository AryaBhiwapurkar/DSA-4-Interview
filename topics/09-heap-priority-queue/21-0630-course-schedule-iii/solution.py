"""
0630. Course Schedule III  |  Hard  |  Heap / Priority Queue
Link: https://leetcode.com/problems/course-schedule-iii/

Problem: Courses [duration, lastDay], taken one at a time from day 1.
         Return the max number of courses finished by their deadlines.

Examples:
  [[100,200],[200,1300],[1000,1250],[2000,3200]]   -> 3
  [[1,2]]                                          -> 1
  [[3,2],[4,3]]                                    -> 0
  [[5,5],[4,6],[2,6]]                              -> 2
  [[7,17],[3,12],[10,20],[9,10],[5,20],[10,19],[4,18]] -> 4

Approaches:
  1. Sort by deadline + DP over time     O(n * D) time, O(D) space
  2. Sort by deadline + max-heap  ⭐     O(n log n) time, O(n) space   <- go-to
"""

import heapq


# ---------- Approach 1: Sort by Deadline + DP over Time ----------
def schedule_course_dp(courses: list[list[int]]) -> int:
    c = sorted(courses, key=lambda x: x[1])
    dp = [-1] * (c[-1][1] + 1)  # dp[t] = most courses with total duration exactly t
    dp[0] = 0
    for d, last in c:
        for t in range(last, d - 1, -1):  # backwards: each course used once
            if dp[t - d] >= 0:
                dp[t] = max(dp[t], dp[t - d] + 1)
    return max(dp)


# ---------- Approach 2: Sort by Deadline + Max-heap ⭐ ----------
def schedule_course(courses: list[list[int]]) -> int:
    taken: list[int] = []  # negated durations (max-heap)
    time = 0
    for d, last in sorted(courses, key=lambda x: x[1]):
        heapq.heappush(taken, -d)
        time += d
        if time > last:  # late: drop the longest course so far
            time += heapq.heappop(taken)  # popped value is negative
    return len(taken)


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[100, 200], [200, 1300], [1000, 1250], [2000, 3200]], [[1, 2]], [[3, 2], [4, 3]],
             [[5, 5], [4, 6], [2, 6]], [[7, 17], [3, 12], [10, 20], [9, 10], [5, 20], [10, 19], [4, 18]]]
    for c in tests:
        print("dp  :", schedule_course_dp(c))
        print("heap:", schedule_course(c))
        print("---")

"""
Syntax notes (Python):
- heapq + negated values = max-heap; `time += heappop(h)` subtracts the duration.
- range(last, d - 1, -1) walks t from last down to d inclusive.
- sorted(courses, key=lambda x: x[1]) orders by deadline without touching the input.
"""
