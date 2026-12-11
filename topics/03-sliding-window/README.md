# 03. Sliding Window

## Core Idea
A window is a contiguous range [l, r] that moves left to right. Instead of recomputing each subarray/substring from scratch, update a running state (sum, counts, set, deque) as r adds an element and l removes one. Each index enters and leaves the window at most once, so the whole scan is O(n). Two flavours: **fixed size** (r - l + 1 == k, slide both together) and **variable size** (grow r, shrink l while the window is invalid, or while it's still valid when looking for the shortest).

## When to Use
- "Longest / shortest / count of **contiguous** subarray or substring" with a constraint.
- "At most k distinct / at most k replacements / no repeats".
- "Window of size k": max, average, anagram/permutation check, duplicates within distance k.
- "Minimum window containing all of X".
- Running best-so-far over a prefix (e.g. min price before today).
- **Not** for non-contiguous picks (that's DP/backtracking), and the variable window needs monotonicity: e.g. sums only work with non-negative numbers.

## Templates

### Variable window, longest valid
```cpp
int l = 0, best = 0;
for (int r = 0; r < n; r++) {
    add(a[r]);
    while (!valid()) remove(a[l++]);
    best = max(best, r - l + 1);
}
```
```python
l = best = 0
for r, x in enumerate(a):
    add(x)
    while not valid():
        remove(a[l])
        l += 1
    best = max(best, r - l + 1)
```
```go
l, best := 0, 0
for r, x := range a {
	add(x)
	for !valid() {
		remove(a[l])
		l++
	}
	best = max(best, r-l+1)
}
```

### Variable window, shortest valid
```cpp
int l = 0, best = INT_MAX;
for (int r = 0; r < n; r++) {
    add(a[r]);
    while (valid()) { best = min(best, r - l + 1); remove(a[l++]); }
}
return best == INT_MAX ? 0 : best;
```
```python
l, best = 0, float("inf")
for r, x in enumerate(a):
    add(x)
    while valid():
        best = min(best, r - l + 1)
        remove(a[l])
        l += 1
return 0 if best == float("inf") else best
```
```go
l, best := 0, math.MaxInt
for r, x := range a {
	add(x)
	for valid() {
		best = min(best, r-l+1)
		remove(a[l])
		l++
	}
}
if best == math.MaxInt {
	best = 0
}
```

### Fixed window of size k
```cpp
for (int r = 0; r < n; r++) {
    add(a[r]);
    if (r >= k) remove(a[r - k]);
    if (r >= k - 1) record();          // window is a[r-k+1..r]
}
```
```python
for r, x in enumerate(a):
    add(x)
    if r >= k:
        remove(a[r - k])
    if r >= k - 1:
        record()
```
```go
for r, x := range a {
	add(x)
	if r >= k {
		remove(a[r-k])
	}
	if r >= k-1 {
		record()
	}
}
```

### Monotonic deque (window max)
```cpp
deque<int> dq;                                     // indices, values decreasing
for (int i = 0; i < n; i++) {
    if (!dq.empty() && dq.front() <= i - k) dq.pop_front();
    while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
    dq.push_back(i);
    if (i >= k - 1) out.push_back(a[dq.front()]);
}
```
```python
dq = deque()
for i, x in enumerate(a):
    if dq and dq[0] <= i - k:
        dq.popleft()
    while dq and a[dq[-1]] <= x:
        dq.pop()
    dq.append(i)
    if i >= k - 1:
        out.append(a[dq[0]])
```
```go
dq := []int{}
for i, x := range a {
	if len(dq) > 0 && dq[0] <= i-k {
		dq = dq[1:]
	}
	for len(dq) > 0 && a[dq[len(dq)-1]] <= x {
		dq = dq[:len(dq)-1]
	}
	dq = append(dq, i)
	if i >= k-1 {
		out = append(out, a[dq[0]])
	}
}
```

## Common Variations
- **Validity via counts:** 26/128 array for letters, hashmap otherwise (0567, 0076).
- **have/need counter:** O(1) validity check instead of comparing whole count arrays (0076).
- **Stale max frequency:** `len - maxFreq ≤ k` with a never-decreasing maxFreq (0424).
- **Jump instead of shrink:** last-seen index lets l jump in one step; use `max(l, last+1)` (0003).
- **Window of words:** tokenize by fixed word length and run one window per offset (0030).
- **Running min/max as a degenerate window:** best trade so far (0121).
- **Window + set for "within distance k"** (0219).
- **Count subarrays, not length:** every valid window [l, r] adds r − l + 1 subarrays ending at r (0713).
- **Exactly k = atMost(k) − atMost(k − 1):** when "exactly" isn't monotone (0992).
- **At most k distinct / k bad elements:** count map with erase-at-zero, or a zero counter (0340, 0904, 1004).
- **Negatives + "sum ≥ k":** prefix sums with a monotonic deque of start indices (0862).
- **Value proximity inside an index window:** buckets of width t + 1, or an ordered set (0220).
- **Order matters (subsequence):** forward scan to match, backward scan to tighten (0727).
- **Mandatory deletion:** longest window with at most one zero, minus 1; the −1 also covers the all-ones case (1493).
- **Map to a binary array first:** parity (1248) or 0/1 values (0930) turn "exactly k" counting into a binary-sum window; atMost(−1) = 0.

## ⚠️ Pitfalls
- **Negative numbers break sum windows:** shrinking may increase the sum; use prefix sums (+ hashmap/deque) instead.
- **Record at the right time:** longest → after shrinking to valid; shortest → inside the shrink loop while valid.
- **Off-by-one on the fixed window:** remove `a[r - k]` when adding `a[r]`; first full window at `r = k - 1`.
- **Storing values instead of indices** in a deque: you can't expire them.
- **`if` vs `while` when shrinking:** most templates need `while`; the 0424 trick is the deliberate exception.
- **Slicing substrings inside the loop** costs O(len) each time; track (start, length) and slice once.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Running minimum over a scan** (Easy): 0121
2. **Fixed-size window with a set** (Easy): 0219
3. **Variable window with a last-seen map** (Medium): 0003
4. **Shrink while the window is invalid** (Medium): 0209, 0713
5. **Window with a budget of mistakes** (Medium): 1493, 1004, 0424
6. **At most k distinct in the window** (Medium): 0904, 0340
7. **Fixed window with matching counts** (Medium): 0567, 0438
8. **Count windows: exactly k = atMost(k) − atMost(k−1)** (Medium): 0930, 1248
9. **Minimum window covering a target** (Hard): 0076, 0727
10. **Fixed window per offset, word counts** (Hard): 0030
11. **atMost trick with distinct-value counts** (Hard): 0992
12. **Monotonic deque for window extremes** (Hard): 0239, 0862
13. **Bucketing values inside a window** (Hard): 0220

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0121 | [Best Time to Buy and Sell Stock](01-0121-best-time-to-buy-and-sell-stock/) | Easy | Running min | ✅ |
| 2 | 0219 | [Contains Duplicate II](02-0219-contains-duplicate-ii/) | Easy | Fixed window + set | ✅ |
| 3 | 0003 | [Longest Substring Without Repeating Characters](03-0003-longest-substring-without-repeating-characters/) | Medium | Variable window + last-seen map | ✅ |
| 4 | 0209 | [Minimum Size Subarray Sum](04-0209-minimum-size-subarray-sum/) | Medium | Variable window, shrink while valid | ✅ |
| 4 | 0713 | [Subarray Product Less Than K](05-0713-subarray-product-less-than-k/) | Medium | Window, count ending at r | ✅ |
| 5 | 1493 | [Longest Subarray of 1's After Deleting One Element](06-1493-longest-subarray-of-1s-after-deleting-one-element/) | Medium | Window with ≤ 1 zero, length − 1 | ✅ |
| 5 | 1004 | [Max Consecutive Ones III](07-1004-max-consecutive-ones-iii/) | Medium | Window with at most k zeros | ✅ |
| 5 | 0424 | [Longest Repeating Character Replacement](08-0424-longest-repeating-character-replacement/) | Medium | Variable window + max freq | ✅ |
| 6 | 0904 | [Fruit Into Baskets](09-0904-fruit-into-baskets/) | Medium | Window, at most 2 distinct | ✅ |
| 6 | 0340 | [Longest Substring with At Most K Distinct Characters](10-0340-longest-substring-with-at-most-k-distinct-characters/) | Medium | Window + char counts | ✅ |
| 7 | 0567 | [Permutation in String](11-0567-permutation-in-string/) | Medium | Fixed window + counts | ✅ |
| 7 | 0438 | [Find All Anagrams in a String](12-0438-find-all-anagrams-in-a-string/) | Medium | Fixed window + count match | ✅ |
| 8 | 0930 | [Binary Subarrays With Sum](13-0930-binary-subarrays-with-sum/) | Medium | atMost(goal) − atMost(goal − 1) | ✅ |
| 8 | 1248 | [Count Number of Nice Subarrays](14-1248-count-number-of-nice-subarrays/) | Medium | atMost(k) − atMost(k − 1) on parity | ✅ |
| 9 | 0076 | [Minimum Window Substring](15-0076-minimum-window-substring/) | Hard | Variable window + need/have | ✅ |
| 9 | 0727 | [Minimum Window Subsequence](16-0727-minimum-window-subsequence/) | Hard | Forward scan + backward shrink | ✅ |
| 10 | 0030 | [Substring with Concatenation of All Words](17-0030-substring-with-concatenation-of-all-words/) | Hard | Fixed window per offset + counts | ✅ |
| 11 | 0992 | [Subarrays with K Different Integers](18-0992-subarrays-with-k-different-integers/) | Hard | atMost(k) - atMost(k-1) | ✅ |
| 12 | 0239 | [Sliding Window Maximum](19-0239-sliding-window-maximum/) | Hard | Monotonic deque | ✅ |
| 12 | 0862 | [Shortest Subarray with Sum at Least K](20-0862-shortest-subarray-with-sum-at-least-k/) | Hard | Prefix sums + monotonic deque | ✅ |
| 13 | 0220 | [Contains Duplicate III](21-0220-contains-duplicate-iii/) | Hard | Window + buckets / ordered set | ✅ |
