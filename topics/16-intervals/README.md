# 16. Intervals

## Core Idea
Almost every interval problem starts with a **sort**, and the choice of key decides the algorithm. Sort by **start** to merge or insert (overlaps become neighbours). Sort by **end** to keep the most disjoint intervals or to stab them with the fewest points (the earliest end leaves the most room). For "how many at once" questions, sweep over time with +1/−1 events or a min-heap of end times. Decide up front whether touching intervals ([1,2], [2,3]) overlap; that single `<` vs `<=` is the most common bug.

## When to Use
- Combine overlapping ranges: sort by start, extend the last one (0056).
- Insert into a sorted disjoint list: before / overlap / after phases (0057).
- Any two overlap? Sort, compare neighbours (0252).
- Max simultaneous intervals / rooms: min-heap of ends or a sweep line (0253).
- Remove fewest to make disjoint, or fewest points to stab all: sort by end, greedy (0435, 0452).
- Many point queries over intervals: sort queries offline, sweep with a heap (1851).
- Compress a sorted list into runs: scan while next == cur + 1 (0228).

## Templates

### Merge (sort by start)
```cpp
sort(iv.begin(), iv.end());
vector<vector<int>> res;
for (auto& x : iv)
    if (!res.empty() && x[0] <= res.back()[1]) res.back()[1] = max(res.back()[1], x[1]);
    else res.push_back(x);
```
```python
res = []
for s, e in sorted(intervals):
    if res and s <= res[-1][1]:
        res[-1][1] = max(res[-1][1], e)
    else:
        res.append([s, e])
```

### Greedy by end (max disjoint / min arrows)
```python
count, end = 0, float("-inf")
for s, e in sorted(intervals, key=lambda iv: iv[1]):
    if s >= end:              # 0452 uses s > end: touching balloons share an arrow
        count += 1
        end = e
```

### Rooms: min-heap of end times
```python
ends = []
for s, e in sorted(intervals):
    if ends and ends[0] <= s:
        heapq.heapreplace(ends, e)
    else:
        heapq.heappush(ends, e)
return len(ends)
```

### Offline queries + heap
```python
i = 0                                             # pointer into intervals sorted by left
for q, qi in sorted((q, k) for k, q in enumerate(queries)):
    while i < n and iv[i][0] <= q:
        heappush(h, (iv[i][1] - iv[i][0] + 1, iv[i][1])); i += 1
    while h and h[0][1] < q: heappop(h)
    res[qi] = h[0][0] if h else -1
```

## Common Variations
- **Touching counts as overlap?** 0056/0057 merge touching intervals; 0252/0253/0435 treat them as fine; 0452 lets one arrow hit both.
- **Sweep line with weights:** passengers, flowers in bloom, calendar bookings.
- **Intervals hidden in data:** first/last occurrence of letters (0763).
- **Sorted input given:** use it for O(n) (0057) instead of re-sorting.
- **Intersect two sorted lists:** overlap = `[max starts, min ends]`; advance whichever interval ends first (0986).
- **Max load or overlap over time:** difference array for small coordinates, else sorted events with ends before starts on ties (1094); max height instead of count → max-heap with lazy removal (0218).
- **Online intervals:** sorted map start → end; check or merge only the predecessor and successor (0729, 0352).
- **Gaps instead of runs:** scan (lower − 1, nums..., upper + 1) and emit [prev + 1, cur − 1] whenever cur − prev ≥ 2 (0163).
- **At most k overlapping bookings:** k = 2 → keep the double-booked overlaps and reject anything hitting one (0731); general k → difference-map sweep (0732).
- **2-D union area:** sweep x; each strip adds width × union length of the active y-intervals (0850).

## ⚠️ Pitfalls
- **`<` vs `<=`** for touching intervals: read the statement carefully.
- **Nested intervals:** merging must take `max(end)`, not the new end.
- **Comparator overflow:** `a[1] - b[1]` breaks near ±2³¹ (0452); compare with `<`.
- **Sentinels:** coordinates can be negative or reach INT_MIN; seed with the first interval.
- **C++ priority_queue is a max-heap** by default.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Scan sorted values into runs and gaps** (Easy): 0228, 0163
2. **Sort by start, compare neighbours** (Easy): 0252
3. **Sort by start and merge overlaps** (Medium): 0056
4. **Insert in three phases without re-sorting** (Medium): 0057
5. **Two pointers over two sorted lists** (Medium): 0986
6. **Sort by end, greedily keep earliest finishers** (Medium): 0435, 0452, 0646
7. **Count concurrent intervals with sorted ends** (Medium): 0253
8. **Difference array: range updates, then prefix sum** (Medium): 0370, 1094
9. **Sorted map: check predecessor and successor** (Medium): 0729
10. **Keep double-booked overlaps to reject triples** (Medium): 0731
11. **Sorted map: merge with neighbours on insert** (Hard): 0352
12. **Offline queries sorted, min-heap of sizes** (Hard): 1851
13. **Sweep edges with a lazy max-heap** (Hard): 0218
14. **Sweep x, union of active y-intervals** (Hard): 0850

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0228 | [Summary Ranges](01-0228-summary-ranges/) | Easy | Linear scan of runs | ✅ |
| 1 | 0163 | [Missing Ranges](02-0163-missing-ranges/) | Easy | Gap scan with sentinels | ✅ |
| 2 | 0252 | [Meeting Rooms](03-0252-meeting-rooms/) | Easy | Sort + check overlap | ✅ |
| 3 | 0056 | [Merge Intervals](04-0056-merge-intervals/) | Medium | Sort by start + merge | ✅ |
| 4 | 0057 | [Insert Interval](05-0057-insert-interval/) | Medium | Merge on the fly | ✅ |
| 5 | 0986 | [Interval List Intersections](06-0986-interval-list-intersections/) | Medium | Two pointers, advance the earlier end | ✅ |
| 6 | 0435 | [Non-overlapping Intervals](07-0435-non-overlapping-intervals/) | Medium | Sort by end, greedy | ✅ |
| 6 | 0452 | [Minimum Number of Arrows to Burst Balloons](08-0452-minimum-number-of-arrows-to-burst-balloons/) | Medium | Sort by end, greedy | ✅ |
| 6 | 0646 | [Maximum Length of Pair Chain](09-0646-maximum-length-of-pair-chain/) | Medium | Sort by end, greedy (strict) | ✅ |
| 7 | 0253 | [Meeting Rooms II](10-0253-meeting-rooms-ii/) | Medium | Sorted starts/ends or min-heap | ✅ |
| 8 | 0370 | [Range Addition](11-0370-range-addition/) | Medium | Difference array + prefix sum | ✅ |
| 8 | 1094 | [Car Pooling](12-1094-car-pooling/) | Medium | Difference array / sweep line | ✅ |
| 9 | 0729 | [My Calendar I](13-0729-my-calendar-i/) | Medium | Sorted map, check both neighbours | ✅ |
| 10 | 0731 | [My Calendar II](14-0731-my-calendar-ii/) | Medium | Bookings + double-booked overlaps | ✅ |
| 11 | 0352 | [Data Stream as Disjoint Intervals](15-0352-data-stream-as-disjoint-intervals/) | Hard | Sorted map, merge with neighbours | ✅ |
| 12 | 1851 | [Minimum Interval to Include Each Query](16-1851-minimum-interval-to-include-each-query/) | Hard | Sort queries + min-heap | ✅ |
| 13 | 0218 | [The Skyline Problem](17-0218-the-skyline-problem/) | Hard | Sweep + max-heap, lazy removal | ✅ |
| 14 | 0850 | [Rectangle Area II](18-0850-rectangle-area-ii/) | Hard | Sweep x, union of active y-intervals | ✅ |
