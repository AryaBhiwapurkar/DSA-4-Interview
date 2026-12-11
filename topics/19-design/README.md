# 19. Design

## Core Idea
Design problems ask you to build a class whose methods meet target complexities. The work is choosing **which views of the same data** to keep so that every operation is cheap, and keeping those views in sync. Most answers combine a few primitives:
- **Hash map** for O(1) lookup by key.
- **Linked list** (or an ordered dict) for O(1) reordering or removal at a known position.
- **Heap or sorted structure** for "largest/smallest right now".
- **Ring buffer** for a fixed window.
- **Counters** that summarise state so you never rescan it.

When one view deletes something, the others either update immediately (map → list iterator) or skip it later (**lazy deletion** with ids).

Related design problems elsewhere in the repo:
- [0146 LRU Cache](../06-linked-list/27-0146-lru-cache/)
- [0155 Min Stack](../04-stack/07-0155-min-stack/)
- [0380 Insert Delete GetRandom O(1)](../01-arrays-hashing/44-0380-insert-delete-getrandom-o1/)
- [0981 Time Based Key-Value Store](../05-binary-search/10-0981-time-based-key-value-store/)
- [0295 Find Median from Data Stream](../09-heap-priority-queue/15-0295-find-median-from-data-stream/)
- [0355 Design Twitter](../09-heap-priority-queue/09-0355-design-twitter/)

## When to Use
- "Implement class X with O(1) get/put/…": hash map plus an ordering structure (0146, 0460).
- Evict by recency → map + doubly linked list; by frequency then recency → frequency buckets of LRU lists (0460).
- Remove the max/min from the middle of another order → two views + lazy deletion by id (0716).
- Fixed capacity, FIFO, slots reused → ring buffer with head + count (0622).
- "In the last N seconds / calls" → queue of timestamps, or N ring buckets (time, count) (0362).
- "Did this move win?" → per-line running counters instead of rescanning the board (0348).
- Build a hash table yourself → buckets + chaining, prime bucket count (0706).

## Templates

### Ring buffer (head + count)
```cpp
vector<int> a(k); int head = 0, cnt = 0;
bool push(int v) { if (cnt == k) return false; a[(head + cnt) % k] = v; cnt++; return true; }
bool pop()       { if (cnt == 0) return false; head = (head + 1) % k; cnt--; return true; }
int back()       { return cnt ? a[(head + cnt - 1) % k] : -1; }
```
```python
a, head, cnt = [0] * k, 0, 0
a[(head + cnt) % k] = v; cnt += 1            # push
head = (head + 1) % k; cnt -= 1              # pop
back = a[(head + cnt - 1) % k]
```

### Map + recency list (LRU core, reused per frequency in LFU)
```cpp
list<int> order;                                       // most recent at front
unordered_map<int, list<int>::iterator> where;
void touch(int k) { order.erase(where[k]); order.push_front(k); where[k] = order.begin(); }
int evict() { int k = order.back(); order.pop_back(); where.erase(k); return k; }
```
```python
order = OrderedDict()                        # oldest first
order.move_to_end(k)                         # touch
k, _ = order.popitem(last=False)             # evict oldest
```

### Lazy deletion across two views
```python
st.append((x, id)); heapq.heappush(heap, (-x, -id)); id += 1
# removing through one view: removed.add(id)
while st[-1][1] in removed:                  # before reading the other view
    removed.discard(st.pop()[1])
```

## Common Variations
- **Frequency + recency eviction:** buckets freq → LRU list; minFreq rises only when its bucket empties and resets to 1 on insert (0460).
- **Pop the max from inside a stack:** stack + heap share ids; ties go to the larger id (0716).
- **Fixed time window:** queue of timestamps; for huge traffic, 300 ring buckets keyed by t % 300 with a stored time (0362).
- **Win detection:** signed counters per row/column/diagonal, ±1 per player, win at |count| == n (0348).
- **Empty vs full ring:** store count instead of a tail pointer (0622).
- **Own hash table:** chaining with a prime bucket count; resize when the load factor passes ~0.75 (0706).
- **Rate limit per key:** store only the next allowed time; blocked calls change nothing (0359).
- **Most frequent, then most recent:** a value pushed for the k-th time goes on stack k; pop from the highest non-empty stack (0895).
- **Counts change by ±1:** keep a linked list of count buckets; a key only ever moves to a neighbouring bucket, so min/max are the list ends (0432).

## ⚠️ Pitfalls
- **Updates vs inserts:** updating an existing key must never trigger an eviction (0460, 0146).
- **Stale entries:** with lazy deletion, clean before *every* read of that view (0716).
- **Ties:** state the rule (top-most max, least recent among least frequent) and encode it in the ordering key.
- **C++ iterators:** `list` iterators survive other inserts and erases; `vector` iterators don't.
- **C++ negative modulo:** `(i - 1) % k` can be −1; compute from head + count instead (0622).
- **Python `[[]] * n`** shares one inner list; build buckets with a comprehension (0706).

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Hash map of next allowed time** (Easy): 0359
2. **Hash map internals: buckets and chaining** (Easy): 0706
3. **Fixed-size ring buffers and time windows** (Medium): 0622, 0362
4. **O(1) updates with per-line counters** (Medium): 0348
5. **Group by frequency, one stack per level** (Hard): 0895
6. **Two structures in sync, lazy deletion** (Hard): 0716
7. **Nested maps of LRU lists, minFreq** (Hard): 0460
8. **Linked list of count buckets, O(1) min and max** (Hard): 0432

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0359 | [Logger Rate Limiter](01-0359-logger-rate-limiter/) | Easy | Hash map message → next allowed time | ✅ |
| 2 | 0706 | [Design HashMap](02-0706-design-hashmap/) | Easy | Buckets + separate chaining | ✅ |
| 3 | 0622 | [Design Circular Queue](03-0622-design-circular-queue/) | Medium | Ring buffer, head + count | ✅ |
| 3 | 0362 | [Design Hit Counter](04-0362-design-hit-counter/) | Medium | Timestamp queue / ring buckets | ✅ |
| 4 | 0348 | [Design Tic-Tac-Toe](05-0348-design-tic-tac-toe/) | Medium | Per-line ±1 counters | ✅ |
| 5 | 0895 | [Maximum Frequency Stack](06-0895-maximum-frequency-stack/) | Hard | Freq map + one stack per frequency | ✅ |
| 6 | 0716 | [Max Stack](07-0716-max-stack/) | Hard | Stack + heap, lazy deletion by id | ✅ |
| 7 | 0460 | [LFU Cache](08-0460-lfu-cache/) | Hard | Freq buckets of LRU lists + minFreq | ✅ |
| 8 | 0432 | [All O`one Data Structure](09-0432-all-oone-data-structure/) | Hard | Linked list of count buckets | ✅ |
