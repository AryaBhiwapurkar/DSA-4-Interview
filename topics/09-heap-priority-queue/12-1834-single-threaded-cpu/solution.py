"""
1834. Single-Threaded CPU  |  Medium  |  Heap / Priority Queue
Link: https://leetcode.com/problems/single-threaded-cpu/

Problem: Tasks [enqueue, processing]. An idle CPU runs the available task
         with the shortest processing time (tie: smallest index). Return the
         processing order.

Examples:
  [[1,2],[2,4],[3,2],[4,1]]                       -> [0,2,3,1]
  [[7,10],[7,12],[7,5],[7,4],[7,2]]               -> [4,3,2,0,1]
  [[5,2],[1,1]]                                   -> [1,0]
  [[1,1000000000],[1,1000000000],[2,1]]           -> [0,2,1]

Approaches:
  1. Scan for the best task each step   O(n^2) time, O(n) space
  2. Sort + min-heap  ⭐                O(n log n) time, O(n) space   <- go-to
"""

import heapq


# ---------- Approach 1: Scan for the Best Task Each Step ----------
def get_order_scan(tasks: list[list[int]]) -> list[int]:
    n, done, res, time = len(tasks), [False] * len(tasks), [], 0
    while len(res) < n:
        avail = [(p, i) for i, (e, p) in enumerate(tasks) if not done[i] and e <= time]
        if not avail:  # idle: jump
            time = min(e for i, (e, _) in enumerate(tasks) if not done[i])
            continue
        p, i = min(avail)
        done[i] = True
        res.append(i)
        time += p
    return res


# ---------- Approach 2: Sort + Min-heap ⭐ ----------
def get_order(tasks: list[list[int]]) -> list[int]:
    order = sorted(range(len(tasks)), key=lambda i: tasks[i][0])
    ready: list[tuple[int, int]] = []  # (processing, index)
    res, time, i, n = [], 0, 0, len(tasks)
    while len(res) < n:
        if not ready and time < tasks[order[i]][0]:  # idle: jump
            time = tasks[order[i]][0]
        while i < n and tasks[order[i]][0] <= time:
            heapq.heappush(ready, (tasks[order[i]][1], order[i]))
            i += 1
        proc, idx = heapq.heappop(ready)
        res.append(idx)
        time += proc
    return res


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [[[1, 2], [2, 4], [3, 2], [4, 1]], [[7, 10], [7, 12], [7, 5], [7, 4], [7, 2]], [[5, 2], [1, 1]],
             [[1, 1000000000], [1, 1000000000], [2, 1]]]
    for t in tests:
        print("scan:", get_order_scan(t))
        print("heap:", get_order(t))
        print("---")

"""
Syntax notes (Python):
- sorted(range(n), key=lambda i: tasks[i][0]) sorts indices by enqueue time.
- Tuples (processing, index) give the tie-break for free in heapq.
- min(list_of_tuples) also compares lexicographically.
"""
