# 02. Two Pointers

## Core Idea
Use two indices that move through the data in a coordinated way so each step rules out work you'd otherwise repeat. Three shapes cover almost everything: **converging** (one at each end, move inward based on a comparison), **read/write** (a fast reader and a slow writer compacting in place), and **two sequences** (one pointer per array/string, advancing like a merge). Each pointer only moves forward, so the scan is O(n) with O(1) extra space.

## When to Use
- Input is **sorted** (or you can sort it) and you need a pair/triplet with a target sum.
- "In place", "O(1) extra space", "remove/dedupe and return the new length".
- Palindrome checks, reversing, comparing from both ends.
- Merging two sorted sequences; checking if one sequence is a subsequence of another.
- "Maximize area/water between two boundaries".

## Templates

### Converging pointers (sorted pair sum)
```cpp
int l = 0, r = a.size() - 1;
while (l < r) {
    int s = a[l] + a[r];
    if (s == target) return {l, r};
    if (s < target) l++; else r--;
}
```
```python
l, r = 0, len(a) - 1
while l < r:
    s = a[l] + a[r]
    if s == target:
        return [l, r]
    if s < target:
        l += 1
    else:
        r -= 1
```
```go
l, r := 0, len(a)-1
for l < r {
	s := a[l] + a[r]
	if s == target {
		return []int{l, r}
	}
	if s < target {
		l++
	} else {
		r--
	}
}
```

### Read/write (in-place filter)
```cpp
int k = 0;
for (int x : nums) if (keep(x)) nums[k++] = x;   // nums[0..k) is the result
```
```python
k = 0
for x in nums:
    if keep(x):
        nums[k] = x
        k += 1
```
```go
k := 0
for _, x := range nums {
	if keep(x) {
		nums[k] = x
		k++
	}
}
```

### Two sequences (merge / subsequence)
```cpp
int i = 0, j = 0;
while (i < a.size() && j < b.size()) {
    if (a[i] <= b[j]) out.push_back(a[i++]); else out.push_back(b[j++]);
}
// append leftovers of a and b
```
```python
i = j = 0
while i < len(a) and j < len(b):
    if a[i] <= b[j]:
        out.append(a[i]); i += 1
    else:
        out.append(b[j]); j += 1
out += a[i:] + b[j:]
```
```go
i, j := 0, 0
for i < len(a) && j < len(b) {
	if a[i] <= b[j] {
		out = append(out, a[i])
		i++
	} else {
		out = append(out, b[j])
		j++
	}
}
out = append(append(out, a[i:]...), b[j:]...)
```

## Common Variations
- **Fix one, two-pointer the rest:** 3Sum / 4Sum after sorting (0015). Skip duplicates by comparing with the previous value.
- **Move the bottleneck:** shorter wall (0011) or smaller running max (0042).
- **Fill from the back:** when the free space is at the end (0088).
- **Keep at most m copies:** compare with `nums[k-m]` (0026, 0080).
- **Skip junk while converging:** non-alphanumerics in palindromes (0125).
- **Swap with end:** O(1) removal when order doesn't matter (0027).
- **Three-way partition:** lo/mid/hi Dutch flag; don't advance mid after swapping with hi (0075).
- **Closest instead of exact:** same pointer moves, track the best distance (0016).
- **One allowed mistake:** at the first mismatch, branch both ways once (0680).
- **Many subsequence queries:** advance all words together with per-char buckets (0792).
- **Count instead of list:** when the sum at (l, r) fits, every r' in (l, r] fits too, so add `r − l` and move l (0259).
- **Converge over a value range, not an array:** a = 0, b = ⌊√c⌋; each comparison discards one candidate (0633).
- **Transform with extremes at the ends:** for a parabola, the larger values sit at both ends; fill the result from the back (a ≥ 0) or front (0360).

## ⚠️ Pitfalls
- **Sortedness is required** for converging pair sums; sorting loses original indices unless you keep (value, index) pairs.
- **Inner skip loops** must re-check `l < r` or they run past each other.
- **Duplicate skipping:** compare with the *previous* element (`a[i] == a[i-1]`), not the next, or valid answers get skipped.
- **Compare with the output, not the input,** in read/write (slots behind the reader may already be overwritten).
- **C++ `size_t` underflow:** `a.size() - 1` on an empty vector wraps; use `int`.
- **Make sure every loop iteration moves at least one pointer** (e.g. after recording a 3Sum hit, move both).

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Read/write pointer basics** (Easy): 0027, 0283, 0026
2. **Converging pointers on strings** (Easy): 0125, 0680
3. **One pointer per string** (Easy): 0392
4. **Fill the result from the back** (Easy): 0977, 0088
5. **Converging pointers on a sorted range** (Medium): 0167, 0633
6. **Read/write variant and three-way partition** (Medium): 0080, 0075
7. **Merge inward from both ends by extreme values** (Medium): 0360
8. **Greedy pointer moves: drop the shorter side** (Medium): 0011
9. **Walk two strings to the first mismatch** (Medium): 0161
10. **Subsequence scans: best word, fewest passes** (Medium): 0524, 1055
11. **Fix one element, then two pointers** (Medium): 0015, 0016, 0259
12. **Fix two elements, then two pointers** (Medium): 0018
13. **Waiting buckets per next character** (Medium): 0792
14. **Two pointers with running maxima** (Hard): 0042

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0027 | [Remove Element](01-0027-remove-element/) | Easy | Read/write pointers | ✅ |
| 1 | 0283 | [Move Zeroes](02-0283-move-zeroes/) | Easy | Read/write pointers | ✅ |
| 1 | 0026 | [Remove Duplicates from Sorted Array](03-0026-remove-duplicates-from-sorted-array/) | Easy | Read/write pointers | ✅ |
| 2 | 0125 | [Valid Palindrome](04-0125-valid-palindrome/) | Easy | Converging pointers | ✅ |
| 2 | 0680 | [Valid Palindrome II](05-0680-valid-palindrome-ii/) | Easy | Converging, one skip | ✅ |
| 3 | 0392 | [Is Subsequence](06-0392-is-subsequence/) | Easy | Two pointers on two strings | ✅ |
| 4 | 0977 | [Squares of a Sorted Array](07-0977-squares-of-a-sorted-array/) | Easy | Converging, fill from back | ✅ |
| 4 | 0088 | [Merge Sorted Array](08-0088-merge-sorted-array/) | Easy | Merge from the back | ✅ |
| 5 | 0167 | [Two Sum II - Input Array Is Sorted](09-0167-two-sum-ii-input-array-is-sorted/) | Medium | Converging pointers on sorted | ✅ |
| 5 | 0633 | [Sum of Square Numbers](10-0633-sum-of-square-numbers/) | Medium | Converging pointers over 0..√c | ✅ |
| 6 | 0080 | [Remove Duplicates from Sorted Array II](11-0080-remove-duplicates-from-sorted-array-ii/) | Medium | Read/write, compare k back | ✅ |
| 6 | 0075 | [Sort Colors](12-0075-sort-colors/) | Medium | Dutch national flag | ✅ |
| 7 | 0360 | [Sort Transformed Array](13-0360-sort-transformed-array/) | Medium | Parabola extremes at the ends, merge inward | ✅ |
| 8 | 0011 | [Container With Most Water](14-0011-container-with-most-water/) | Medium | Converging, move shorter side | ✅ |
| 9 | 0161 | [One Edit Distance](15-0161-one-edit-distance/) | Medium | First mismatch, then compare the rest | ✅ |
| 10 | 0524 | [Longest Word in Dictionary through Deleting](16-0524-longest-word-in-dictionary-through-deleting/) | Medium | Subsequence check per word | ✅ |
| 10 | 1055 | [Shortest Way to Form String](17-1055-shortest-way-to-form-string/) | Medium | Greedy passes over source | ✅ |
| 11 | 0015 | [3Sum](18-0015-3sum/) | Medium | Sort + fix one + two pointers | ✅ |
| 11 | 0016 | [3Sum Closest](19-0016-3sum-closest/) | Medium | Sort + fix one + two pointers | ✅ |
| 11 | 0259 | [3Sum Smaller](20-0259-3sum-smaller/) | Medium | Sort + fix one, count r − l at once | ✅ |
| 12 | 0018 | [4Sum](21-0018-4sum/) | Medium | Sort + fix two + two pointers | ✅ |
| 13 | 0792 | [Number of Matching Subsequences](22-0792-number-of-matching-subsequences/) | Medium | Waiting buckets per next char | ✅ |
| 14 | 0042 | [Trapping Rain Water](23-0042-trapping-rain-water/) | Hard | Two pointers with running max | ✅ |
