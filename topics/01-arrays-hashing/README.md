# 01. Arrays & Hashing

## Core Idea
Trade memory for time. A hashmap/set answers "have I seen X?" or "how many X?" in O(1) average, turning nested-loop O(n²) scans into one O(n) pass. For fixed small alphabets (a–z, ASCII) a plain count array does the same job with O(1) space. Prefix/suffix accumulations precompute "everything to the left/right of i" so each index is answered in O(1).

## When to Use
- "Find a pair / complement summing to target" in an **unsorted** array.
- "Contains duplicate", "first unique", "is it seen before".
- "Anagram", "same letters", "permutation of", "group by" → frequency count or canonical key.
- "Most frequent / top k" → count, then bucket or heap.
- "Product/sum of everything except i", "range sum" → prefix/suffix arrays.
- O(n) required on unsorted data (sorting would be O(n log n)).
- Bijection between two sequences ("isomorphic", "pattern") → two maps.
- "Count / longest subarray with sum k (or divisible by k)", negatives allowed → prefix sum + hashmap.
- "Smallest missing positive", "values in 1..n", O(1) space → use the array itself as the hash (index = value − 1).

## Templates

### Frequency count
```cpp
array<int, 26> cnt{};                       // fixed lowercase alphabet
for (char c : s) cnt[c - 'a']++;
unordered_map<int, int> freq;               // arbitrary values
for (int x : nums) freq[x]++;
```
```python
cnt = [0] * 26
for c in s:
    cnt[ord(c) - ord("a")] += 1
freq = Counter(nums)                        # from collections import Counter
```
```go
var cnt [26]int
for i := 0; i < len(s); i++ {
	cnt[s[i]-'a']++
}
freq := make(map[int]int)
for _, x := range nums {
	freq[x]++
}
```

### Seen-before lookup (check, then insert)
```cpp
unordered_map<int, int> seen;               // value -> index
for (int i = 0; i < (int)nums.size(); i++) {
    auto it = seen.find(target - nums[i]);  // find, never seen[...] for lookups
    if (it != seen.end()) return {it->second, i};
    seen[nums[i]] = i;
}
```
```python
seen: dict[int, int] = {}
for i, x in enumerate(nums):
    if target - x in seen:
        return [seen[target - x], i]
    seen[x] = i
```
```go
seen := make(map[int]int)
for i, x := range nums {
	if j, ok := seen[target-x]; ok { // comma-ok: 0 is a valid index
		return []int{j, i}
	}
	seen[x] = i
}
```

### Group by canonical key
```cpp
unordered_map<string, vector<string>> groups;
for (auto& s : strs) { string k = s; sort(k.begin(), k.end()); groups[k].push_back(s); }
```
```python
groups: defaultdict[str, list[str]] = defaultdict(list)
for s in strs:
    groups["".join(sorted(s))].append(s)
```
```go
groups := make(map[[26]int][]string) // arrays are valid map keys
for _, s := range strs {
	var k [26]int
	for i := 0; i < len(s); i++ {
		k[s[i]-'a']++
	}
	groups[k] = append(groups[k], s)
}
```

### Prefix / suffix pass
```cpp
vector<int> ans(n, 1);
for (int i = 1; i < n; i++) ans[i] = ans[i - 1] * nums[i - 1];   // left of i
for (int i = n - 1, suf = 1; i >= 0; i--) { ans[i] *= suf; suf *= nums[i]; }
```
```python
ans = [1] * n
for i in range(1, n):
    ans[i] = ans[i - 1] * nums[i - 1]
suf = 1
for i in range(n - 1, -1, -1):
    ans[i] *= suf
    suf *= nums[i]
```
```go
ans := make([]int, n)
ans[0] = 1
for i := 1; i < n; i++ {
	ans[i] = ans[i-1] * nums[i-1]
}
for i, suf := n-1, 1; i >= 0; i-- {
	ans[i] *= suf
	suf *= nums[i]
}
```

### Prefix sum + hashmap (subarray sums)
```cpp
unordered_map<int, int> seen{{0, 1}};       // prefix -> count; {0: -1} as prefix -> first index for "longest"
int prefix = 0, count = 0;
for (int x : nums) {
    prefix += x;
    auto it = seen.find(prefix - k);        // earlier prefix P with prefix - P == k
    if (it != seen.end()) count += it->second;
    seen[prefix]++;
}
```
```python
seen = {0: 1}
prefix = count = 0
for x in nums:
    prefix += x
    count += seen.get(prefix - k, 0)
    seen[prefix] = seen.get(prefix, 0) + 1
```

## Common Variations
- **Count array vs hashmap:** fixed alphabet → array (O(1) space); arbitrary values → map.
- **Bucket by frequency:** counts are ≤ n, so `buckets[count]` gives an O(n) "sort by frequency" (0347, 0274).
- **Start-of-run trick:** with a set, only start counting from x when x-1 is absent (0128).
- **Two maps for a bijection:** forward and reverse mapping (0205, 0290).
- **Swap-with-last delete:** map + array for O(1) remove and random access (0380).
- **Voting / cancellation:** O(1)-space majority (0169).
- **String building:** split/join or a builder; in-place reversal tricks (0151, 0189, 0557).
- **Prefix sums:** range queries in O(1) (0303, 0304); count with a map (0560), remainders (0974), longest with first index (0525).
- **Index as hash:** cyclic placement (0041) or sign marking (0448) when values fit in 1..n.
- **String periodicity:** KMP prefix function gives the period (0459) and the longest palindromic prefix (0214).
- **Meet in the middle:** split k arrays into two halves, count one half's sums in a map, look up the other half (0454).
- **Linear-time sorting ideas:** counting sort over a small alphabet (0791); pigeonhole buckets keep only min/max, because the max gap is never inside a bucket (0164).
- **Parsing / validation:** split keeping empty parts, check the part count, then check each part's characters before converting (0468); chunk numbers by thousands (0273).

## ⚠️ Pitfalls
- **C++ `map[key]` inserts** a default on read; use `find`/`count` for lookups.
- **Go map zero value:** a missing key returns 0/""/false, which may be valid data; use comma-ok.
- **Python unhashable keys:** lists can't be dict keys; use tuples or strings.
- **Insert-before-check** lets an element match itself (Two Sum style).
- **Hashing is average O(1)**; mention worst case if asked, and prefer arrays for small fixed domains.
- **Iteration order:** C++ `unordered_map` and Go maps are unordered (Go is randomized); sort before printing or comparing.

## Problems

Solve in this order: Easy → Medium → Hard, and within each level from genuinely easier to harder. Problems in the same step are about the same level; do them in any order.

1. **Hash set membership and frequency counting basics** (Easy): 0217, 0242, 0383
2. **Hashmap complement lookup in one pass** (Easy): 0001
3. **Two-way character mappings** (Easy): 0205, 0290
4. **Simple string scans** (Easy): 0058, 0014, 0557
5. **Table lookup with a look-ahead rule** (Easy): 0013
6. **Boyer-Moore majority voting** (Easy): 0169
7. **Prefix sums for O(1) range queries** (Easy): 0303
8. **Use the array itself as a hash** (Easy): 0448
9. **Substring matching and string periods** (Easy): 0028, 0459
10. **Bijection check with two maps** (Medium): 0890
11. **Sign marking finds duplicates in place** (Medium): 0442
12. **Canonical keys to group strings** (Medium): 0049, 0249
13. **Counting sort and bucket sort** (Medium): 0791, 0347, 0274
14. **Meet in the middle with pair-sum counts** (Medium): 0454
15. **Hash sets for validation and runs** (Medium): 0036, 0128
16. **String simulation and parsing rules** (Medium): 0012, 0006, 0151, 0468
17. **In-place reversal tricks and next permutation** (Medium): 0189, 0031, 0556
18. **Prefix/suffix products and 2-D prefix sums** (Medium): 0238, 0304
19. **Prefix sum plus hashmap of counts or remainders** (Medium): 0560, 0974, 0523
20. **Prefix sum plus first-index map for longest** (Medium): 0525, 0325
21. **Write merge sort and heap sort yourself** (Medium): 0912
22. **String hashing and encoding** (Medium): 0187, 0271
23. **Boyer-Moore with two candidates** (Medium): 0229
24. **Hashmap plus array for O(1) operations** (Medium): 0380
25. **Pointer over a joined sentence** (Medium): 0418
26. **Pigeonhole buckets for a linear-time gap** (Medium): 0164
27. **Cyclic placement, index as hash** (Hard): 0041
28. **KMP failure function on s + # + reverse** (Hard): 0214
29. **Chunk numbers by thousands with word tables** (Hard): 0273
30. **Greedy line packing with careful spacing** (Hard): 0068

| Step | # | Problem | Difficulty | Pattern | Status |
|-----:|---|---------|------------|---------|--------|
| 1 | 0217 | [Contains Duplicate](01-0217-contains-duplicate/) | Easy | Hash set | ✅ |
| 1 | 0242 | [Valid Anagram](02-0242-valid-anagram/) | Easy | Frequency count | ✅ |
| 1 | 0383 | [Ransom Note](03-0383-ransom-note/) | Easy | Frequency count | ✅ |
| 2 | 0001 | [Two Sum](04-0001-two-sum/) | Easy | Hashmap complement lookup | ✅ |
| 3 | 0205 | [Isomorphic Strings](05-0205-isomorphic-strings/) | Easy | Two-way mapping | ✅ |
| 3 | 0290 | [Word Pattern](06-0290-word-pattern/) | Easy | Two-way mapping | ✅ |
| 4 | 0058 | [Length of Last Word](07-0058-length-of-last-word/) | Easy | Reverse scan | ✅ |
| 4 | 0014 | [Longest Common Prefix](08-0014-longest-common-prefix/) | Easy | Vertical scan | ✅ |
| 4 | 0557 | [Reverse Words in a String III](09-0557-reverse-words-in-a-string-iii/) | Easy | Reverse each word in place | ✅ |
| 5 | 0013 | [Roman to Integer](10-0013-roman-to-integer/) | Easy | Hashmap, subtractive rule | ✅ |
| 6 | 0169 | [Majority Element](11-0169-majority-element/) | Easy | Boyer-Moore voting | ✅ |
| 7 | 0303 | [Range Sum Query - Immutable](12-0303-range-sum-query-immutable/) | Easy | Prefix sums | ✅ |
| 8 | 0448 | [Find All Numbers Disappeared in an Array](13-0448-find-all-numbers-disappeared-in-an-array/) | Easy | Sign marking (index as hash) | ✅ |
| 9 | 0028 | [Find the Index of the First Occurrence in a String](14-0028-find-the-index-of-the-first-occurrence-in-a-string/) | Easy | String matching (KMP optional) | ✅ |
| 9 | 0459 | [Repeated Substring Pattern](15-0459-repeated-substring-pattern/) | Easy | Divisor check / KMP period | ✅ |
| 10 | 0890 | [Find and Replace Pattern](16-0890-find-and-replace-pattern/) | Medium | Bijection, two maps | ✅ |
| 11 | 0442 | [Find All Duplicates in an Array](17-0442-find-all-duplicates-in-an-array/) | Medium | Index as hash (sign marking) | ✅ |
| 12 | 0049 | [Group Anagrams](18-0049-group-anagrams/) | Medium | Hashmap with canonical key | ✅ |
| 12 | 0249 | [Group Shifted Strings](19-0249-group-shifted-strings/) | Medium | Canonical gap key | ✅ |
| 13 | 0791 | [Custom Sort String](20-0791-custom-sort-string/) | Medium | Count letters, emit in custom order | ✅ |
| 13 | 0347 | [Top K Frequent Elements](21-0347-top-k-frequent-elements/) | Medium | Bucket sort / heap | ✅ |
| 13 | 0274 | [H-Index](22-0274-h-index/) | Medium | Sort / counting | ✅ |
| 14 | 0454 | [4Sum II](23-0454-4sum-ii/) | Medium | Meet in the middle: pair-sum hashmap | ✅ |
| 15 | 0036 | [Valid Sudoku](24-0036-valid-sudoku/) | Medium | Hash sets per row/col/box | ✅ |
| 15 | 0128 | [Longest Consecutive Sequence](25-0128-longest-consecutive-sequence/) | Medium | Hash set, start-of-run | ✅ |
| 16 | 0012 | [Integer to Roman](26-0012-integer-to-roman/) | Medium | Greedy over value table | ✅ |
| 16 | 0006 | [Zigzag Conversion](27-0006-zigzag-conversion/) | Medium | Row simulation | ✅ |
| 16 | 0151 | [Reverse Words in a String](28-0151-reverse-words-in-a-string/) | Medium | Split + reverse | ✅ |
| 16 | 0468 | [Validate IP Address](29-0468-validate-ip-address/) | Medium | Split keeping empties, validate each part | ✅ |
| 17 | 0189 | [Rotate Array](30-0189-rotate-array/) | Medium | Reverse in place | ✅ |
| 17 | 0031 | [Next Permutation](31-0031-next-permutation/) | Medium | Pivot, swap, reverse suffix | ✅ |
| 17 | 0556 | [Next Greater Element III](32-0556-next-greater-element-iii/) | Medium | Next permutation on digits + INT_MAX check | ✅ |
| 18 | 0238 | [Product of Array Except Self](33-0238-product-of-array-except-self/) | Medium | Prefix & suffix products | ✅ |
| 18 | 0304 | [Range Sum Query 2D - Immutable](34-0304-range-sum-query-2d-immutable/) | Medium | 2-D prefix sums | ✅ |
| 19 | 0560 | [Subarray Sum Equals K](35-0560-subarray-sum-equals-k/) | Medium | Prefix sum + count map | ✅ |
| 19 | 0974 | [Subarray Sums Divisible by K](36-0974-subarray-sums-divisible-by-k/) | Medium | Prefix remainder counts | ✅ |
| 19 | 0523 | [Continuous Subarray Sum](37-0523-continuous-subarray-sum/) | Medium | Prefix sum mod k + first-index map | ✅ |
| 20 | 0525 | [Contiguous Array](38-0525-contiguous-array/) | Medium | Prefix balance + first-index map | ✅ |
| 20 | 0325 | [Maximum Size Subarray Sum Equals k](39-0325-maximum-size-subarray-sum-equals-k/) | Medium | Prefix sum + first-index map | ✅ |
| 21 | 0912 | [Sort an Array](40-0912-sort-an-array/) | Medium | Merge sort / heap sort from scratch | ✅ |
| 22 | 0187 | [Repeated DNA Sequences](41-0187-repeated-dna-sequences/) | Medium | Fixed window + set / 2-bit rolling | ✅ |
| 22 | 0271 | [Encode and Decode Strings](42-0271-encode-and-decode-strings/) | Medium | Length-prefix encoding | ✅ |
| 23 | 0229 | [Majority Element II](43-0229-majority-element-ii/) | Medium | Boyer-Moore, two candidates | ✅ |
| 24 | 0380 | [Insert Delete GetRandom O(1)](44-0380-insert-delete-getrandom-o1/) | Medium | Hashmap + array, swap-delete | ✅ |
| 25 | 0418 | [Sentence Screen Fitting](45-0418-sentence-screen-fitting/) | Medium | Joined-sentence pointer | ✅ |
| 26 | 0164 | [Maximum Gap](46-0164-maximum-gap/) | Medium | Pigeonhole buckets (min/max per bucket) | ✅ |
| 27 | 0041 | [First Missing Positive](47-0041-first-missing-positive/) | Hard | Cyclic placement (index as hash) | ✅ |
| 28 | 0214 | [Shortest Palindrome](48-0214-shortest-palindrome/) | Hard | KMP on s + # + reverse(s) | ✅ |
| 29 | 0273 | [Integer to English Words](49-0273-integer-to-english-words/) | Hard | Chunk by thousands + word tables | ✅ |
| 30 | 0068 | [Text Justification](50-0068-text-justification/) | Hard | Greedy line packing | ✅ |
