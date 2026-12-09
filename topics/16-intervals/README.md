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

## ⚠️ Pitfalls
- **`<` vs `<=`** for touching intervals: read the statement carefully.
- **Nested intervals:** merging must take `max(end)`, not the new end.
- **Comparator overflow:** `a[1] - b[1]` breaks near ±2³¹ (0452); compare with `<`.
- **Sentinels:** coordinates can be negative or reach INT_MIN; seed with the first interval.
- **C++ priority_queue is a max-heap** by default.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Scan consecutive runs into ranges** (Easy): 0228
2. **Sort by start, compare neighbours** (Easy): 0252
3. **Sort by start and merge overlaps** (Medium): 0056
4. **Insert in three phases without re-sorting** (Medium): 0057
5. **Two pointers over two sorted lists** (Medium): 0986
6. **Sort by end, greedily keep earliest finishers** (Medium): 0435, 0452, 0646
7. **Count concurrent intervals with sorted ends** (Medium): 0253
8. **Difference array for load over time** (Medium): 1094
9. **Sorted map: check predecessor and successor** (Medium): 0729
10. **Sorted map: merge with neighbours on insert** (Hard): 0352
11. **Offline queries sorted, min-heap of sizes** (Hard): 1851
12. **Sweep edges with a lazy max-heap** (Hard): 0218

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0228 | [Summary Ranges](01-0228-summary-ranges/) | Easy | Linear scan of runs | ✅ |
| 2 | 0252 | [Meeting Rooms](02-0252-meeting-rooms/) | Easy | Sort + check overlap | ✅ |
| 3 | 0056 | [Merge Intervals](03-0056-merge-intervals/) | Medium | Sort by start + merge | ✅ |
| 4 | 0057 | [Insert Interval](04-0057-insert-interval/) | Medium | Merge on the fly | ✅ |
| 5 | 0986 | [Interval List Intersections](05-0986-interval-list-intersections/) | Medium | Two pointers, advance the earlier end | ✅ |
| 6 | 0435 | [Non-overlapping Intervals](06-0435-non-overlapping-intervals/) | Medium | Sort by end, greedy | ✅ |
| 6 | 0452 | [Minimum Number of Arrows to Burst Balloons](07-0452-minimum-number-of-arrows-to-burst-balloons/) | Medium | Sort by end, greedy | ✅ |
| 6 | 0646 | [Maximum Length of Pair Chain](08-0646-maximum-length-of-pair-chain/) | Medium | Sort by end, greedy (strict) | ✅ |
| 7 | 0253 | [Meeting Rooms II](09-0253-meeting-rooms-ii/) | Medium | Sorted starts/ends or min-heap | ✅ |
| 8 | 1094 | [Car Pooling](10-1094-car-pooling/) | Medium | Difference array / sweep line | ✅ |
| 9 | 0729 | [My Calendar I](11-0729-my-calendar-i/) | Medium | Sorted map, check both neighbours | ✅ |
| 10 | 0352 | [Data Stream as Disjoint Intervals](12-0352-data-stream-as-disjoint-intervals/) | Hard | Sorted map, merge with neighbours | ✅ |
| 11 | 1851 | [Minimum Interval to Include Each Query](13-1851-minimum-interval-to-include-each-query/) | Hard | Sort queries + min-heap | ✅ |
| 12 | 0218 | [The Skyline Problem](14-0218-the-skyline-problem/) | Hard | Sweep + max-heap, lazy removal | ✅ |
