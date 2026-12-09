"""
1094. Car Pooling  |  Medium  |  Intervals
Link: https://leetcode.com/problems/car-pooling/

Problem: Trips [num, from, to] on an eastbound car; can it serve all of them
         without exceeding capacity? Passengers leave at `to`.

Examples:
  [[2,1,5],[3,3,7]], cap=4             -> false
  [[2,1,5],[3,3,7]], cap=5             -> true
  [[2,1,5],[3,5,7]], cap=3             -> true    (drop-off before pick-up at 5)
  [[3,2,7],[3,7,9],[8,3,9]], cap=11    -> true

Approaches:
  1. Simulate every location     O(n * L) time, O(L) space
  2. Sorted events               O(n log n) time, O(n) space
  3. Difference array  ⭐        O(n + L) time, O(L) space   <- go-to
"""

from itertools import accumulate


# ---------- Approach 1: Simulate Every Location ----------
def car_pooling_simulate(trips: list[list[int]], capacity: int) -> bool:
    load = [0] * 1001
    for num, start, end in trips:
        for x in range(start, end):  # half-open [from, to)
            load[x] += num
    return max(load) <= capacity


# ---------- Approach 2: Sorted Events ----------
def car_pooling_events(trips: list[list[int]], capacity: int) -> bool:
    events = sorted([(s, n) for n, s, _ in trips] + [(e, -n) for n, _, e in trips])  # drop-offs sort first on ties
    return all(load <= capacity for load in accumulate(d for _, d in events))


# ---------- Approach 3: Difference Array ⭐ ----------
def car_pooling(trips: list[list[int]], capacity: int) -> bool:
    delta = [0] * 1001
    for num, start, end in trips:
        delta[start] += num  # pick up
        delta[end] -= num  # drop off
    load = 0
    for d in delta:
        load += d  # running sum = people on board
        if load > capacity:
            return False
    return True


# ---------- Driver ----------
if __name__ == "__main__":
    tests = [([[2, 1, 5], [3, 3, 7]], 4), ([[2, 1, 5], [3, 3, 7]], 5), ([[2, 1, 5], [3, 5, 7]], 3),
             ([[3, 2, 7], [3, 7, 9], [8, 3, 9]], 11)]
    for t, c in tests:
        print("simulate:", str(car_pooling_simulate(t, c)).lower())
        print("events  :", str(car_pooling_events(t, c)).lower())
        print("diff    :", str(car_pooling(t, c)).lower())
        print("---")

"""
Syntax notes (Python):
- for num, start, end in trips unpacks each 3-element trip.
- accumulate(changes) yields running sums lazily; all(...) stops at the first overload.
- Tuples sort by position, then by change, so (5, -2) comes before (5, 3).
"""
