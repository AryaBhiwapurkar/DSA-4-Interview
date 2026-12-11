# 20. Advanced Data Structures

## Core Idea
Use these when a plain array or hashmap is too slow because data **changes between queries**. A prefix-sum array answers range sums in O(1) but costs O(n) to update. A **Fenwick tree (BIT)** and a **segment tree** both make update and query O(log n). The same structures count "how many seen values are smaller than x" once values are compressed to ranks. **Merge sort** counts cross pairs (inversions and variants) while it merges, because both halves are sorted at that moment. For intervals over a huge coordinate range, keep only the **boundaries** in an ordered map: a difference map (+1 at start, −1 at end) gives overlap depth by sweeping, and a start → end map of disjoint intervals supports add, remove and cover queries.

## When to Use
- Range sum + point update, many interleaved calls: Fenwick or segment tree (0307).
- "For each element, how many later/earlier elements are smaller/larger": BIT over ranks, or merge sort with indices (0315).
- Count pairs (i < j) with a condition comparing a[i] and a[j]: merge sort counting (0493).
- Max overlap / k-booking over coordinates up to 10⁹: difference map sweep, or dynamic segment tree (0732).
- Add / remove / query covered ranges: ordered map of disjoint intervals (0715).

## Templates

### Fenwick tree (1-based, point add, prefix sum)
```cpp
vector<int> t(n + 1, 0);
void add(int i, int d) { for (i++; i <= n; i += i & -i) t[i] += d; }   // i is 0-based
int prefix(int i) { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }   // sum of first i
// range [l, r] = prefix(r + 1) - prefix(l)
```
```python
t = [0] * (n + 1)
def add(i, d):
    i += 1
    while i <= n:
        t[i] += d
        i += i & -i
def prefix(i):                                       # sum of first i elements
    s = 0
    while i > 0:
        s += t[i]
        i -= i & -i
    return s
```

### Iterative segment tree (point set, range sum)
```cpp
vector<int> t(2 * n);                                // leaves at t[n..2n)
for (int i = n - 1; i > 0; i--) t[i] = t[2 * i] + t[2 * i + 1];
void set(int i, int v) { for (t[i += n] = v; i > 1; i >>= 1) t[i >> 1] = t[i] + t[i ^ 1]; }
int query(int l, int r) {                            // [l, r) half-open
    int s = 0;
    for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
        if (l & 1) s += t[l++];
        if (r & 1) s += t[--r];
    }
    return s;
}
```

### Dynamic segment tree with lazy range add + max (no push-down)
```python
mx, lz = defaultdict(int), defaultdict(int)          # node id -> value; children 2i, 2i+1
def add(node, lo, hi, a, b):                         # add 1 on [a, b]
    if b < lo or hi < a:
        return
    if a <= lo and hi <= b:
        mx[node] += 1; lz[node] += 1
        return
    mid = (lo + hi) // 2
    add(2 * node, lo, mid, a, b); add(2 * node + 1, mid + 1, hi, a, b)
    mx[node] = lz[node] + max(mx[2 * node], mx[2 * node + 1])
```

### Merge sort counting cross pairs
```python
def sort_count(a):                                   # returns (sorted a, pair count)
    if len(a) <= 1:
        return a, 0
    L, x = sort_count(a[:len(a) // 2]); R, y = sort_count(a[len(a) // 2:])
    cnt, j = x + y, 0
    for v in L:                                      # both halves sorted: j only moves forward
        while j < len(R) and v > 2 * R[j]:
            j += 1
        cnt += j
    return sorted(L + R), cnt                        # or a real linear merge
```

### Difference map sweep / interval map
```cpp
map<int, int> diff;                                  // +1 at start, -1 at end
diff[s]++; diff[e]--;
int cur = 0, best = 0;
for (auto& [x, d] : diff) best = max(best, cur += d);

map<int, int> iv;                                    // start -> end, disjoint, merged
auto it = iv.upper_bound(l);                         // first interval starting after l
if (it != iv.begin() && prev(it)->second >= l) --it; // previous one may overlap l
```

## Common Variations
- **Count smaller after self:** iterate right to left, query the BIT for ranks below, then insert (0315).
- **Coordinate compression:** map values (or 2 × values) to ranks 1..k before using a BIT (0315, 0493).
- **Modified inversion count:** count with a two-pointer pass between the sorted halves, then merge (0493).
- **k-booking:** difference map sweep is O(n) per booking and enough for n ≤ 400; a dynamic segment tree is O(log C) (0732).
- **Range module:** keep intervals merged (including touching ones) so a cover query checks a single interval (0715).
- **Fenwick vs segment tree:** Fenwick is shorter for sums/counts; a segment tree handles min/max, lazy range updates and custom merges.
- **2-D Fenwick:** nest the column loop inside the row loop; prefix sums plus inclusion-exclusion give rectangles in O(log m · log n) (0308).
- **Subarray sums in a range:** count pairs of prefix sums with P[j] − P[i] in [lower, upper]; in merge sort the valid block per left element is found with two forward-only pointers (0327).

## ⚠️ Pitfalls
- **Off-by-one in Fenwick:** internal indices are 1-based; `i & -i` on 0 loops forever.
- **C++ overflow:** `2 * nums[j]` overflows `int` for values near 2³¹ (0493); use `long long`.
- **Counting equal values as smaller:** merge with `<=` from the left half (0315).
- **C++ `map[]`/`unordered_map[]` inserts** a default entry; harmless in a segment tree, a bug when you only meant to check existence.
- **Half-open intervals:** [start, end) means touching intervals don't overlap but do merge into one covered range.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Fenwick and segment trees for range sums** (Medium): 0307
2. **Fenwick tree in two dimensions** (Hard): 0308
3. **Count ordered pairs with BIT or merge sort** (Hard): 0315, 0493, 0327
4. **Sweep a difference map for max overlap** (Hard): 0732
5. **Maintain disjoint intervals in an ordered map** (Hard): 0715

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0307 | [Range Sum Query - Mutable](01-0307-range-sum-query-mutable/) | Medium | Fenwick tree / segment tree | ✅ |
| 2 | 0308 | [Range Sum Query 2D - Mutable](02-0308-range-sum-query-2d-mutable/) | Hard | 2-D Fenwick tree | ✅ |
| 3 | 0315 | [Count of Smaller Numbers After Self](03-0315-count-of-smaller-numbers-after-self/) | Hard | BIT over ranks / merge sort | ✅ |
| 3 | 0493 | [Reverse Pairs](04-0493-reverse-pairs/) | Hard | Merge sort counting | ✅ |
| 3 | 0327 | [Count of Range Sum](05-0327-count-of-range-sum/) | Hard | Prefix sums + merge-sort counting / BIT | ✅ |
| 4 | 0732 | [My Calendar III](06-0732-my-calendar-iii/) | Hard | Difference map sweep / dynamic segment tree | ✅ |
| 5 | 0715 | [Range Module](07-0715-range-module/) | Hard | Ordered map of disjoint intervals | ✅ |
