# DSA-4-Interview

Personal DSA interview revision repo. Each problem has an interview-style README plus C++ and Python solutions (Go too for older problems). See [CLAUDE.md](CLAUDE.md) for conventions.

## Progress

| Topics | Problems | Easy | Medium | Hard | Done |
|-------:|---------:|-----:|-------:|-----:|-----:|
| 20 | 408 | 79 | 253 | 76 | 408 |

Includes all of NeetCode 150 and LeetCode Top Interview 150 (77 problems are in both), tagged NC150 / TI150 in the Lists column.

Cheatsheets: [patterns](cheatsheets/patterns.md) · [syntax](cheatsheets/syntax.md)

## Topics

| Topic | Problems | Easy | Medium | Hard | Done |
|-------|---------:|-----:|-------:|-----:|-----:|
| [01. Arrays & Hashing](topics/01-arrays-hashing/) | 40 | 15 | 22 | 3 | 40 |
| [02. Two Pointers](topics/02-two-pointers/) | 17 | 8 | 8 | 1 | 17 |
| [03. Sliding Window](topics/03-sliding-window/) | 18 | 2 | 9 | 7 | 18 |
| [04. Stack](topics/04-stack/) | 21 | 2 | 14 | 5 | 21 |
| [05. Binary Search](topics/05-binary-search/) | 23 | 5 | 14 | 4 | 23 |
| [06. Linked List](topics/06-linked-list/) | 26 | 7 | 17 | 2 | 26 |
| [07. Trees](topics/07-trees/) | 53 | 17 | 33 | 3 | 53 |
| [08. Tries](topics/08-tries/) | 6 | 0 | 5 | 1 | 6 |
| [09. Heap / Priority Queue](topics/09-heap-priority-queue/) | 19 | 2 | 10 | 7 | 19 |
| [10. Backtracking](topics/10-backtracking/) | 19 | 0 | 14 | 5 | 19 |
| [11. Graphs](topics/11-graphs/) | 29 | 1 | 24 | 4 | 29 |
| [12. Advanced Graphs](topics/12-advanced-graphs/) | 10 | 1 | 5 | 4 | 10 |
| [13. 1-D Dynamic Programming](topics/13-1d-dp/) | 23 | 2 | 16 | 5 | 23 |
| [14. 2-D Dynamic Programming](topics/14-2d-dp/) | 30 | 0 | 17 | 13 | 30 |
| [15. Greedy](topics/15-greedy/) | 15 | 0 | 13 | 2 | 15 |
| [16. Intervals](topics/16-intervals/) | 14 | 2 | 9 | 3 | 14 |
| [17. Math & Geometry](topics/17-math-geometry/) | 20 | 6 | 13 | 1 | 20 |
| [18. Bit Manipulation](topics/18-bit-manipulation/) | 14 | 8 | 6 | 0 | 14 |
| [19. Design](topics/19-design/) | 6 | 1 | 3 | 2 | 6 |
| [20. Advanced Data Structures](topics/20-advanced-data-structures/) | 5 | 0 | 1 | 4 | 5 |

Status: ✅ done · ⬜ not added yet. Each table is in learning order: Easy → Medium → Hard, and within each level from genuinely easier to harder; a step groups problems of about the same level. Each topic README says what every step teaches.

## 01. Arrays & Hashing

**40/40 done** · 15 Easy · 22 Medium · 3 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0217 | [Contains Duplicate](topics/01-arrays-hashing/01-0217-contains-duplicate/) | Easy | Hash set | NC150 | ✅ |
| 1 | 0242 | [Valid Anagram](topics/01-arrays-hashing/02-0242-valid-anagram/) | Easy | Frequency count | NC150, TI150 | ✅ |
| 1 | 0383 | [Ransom Note](topics/01-arrays-hashing/03-0383-ransom-note/) | Easy | Frequency count | TI150 | ✅ |
| 2 | 0001 | [Two Sum](topics/01-arrays-hashing/04-0001-two-sum/) | Easy | Hashmap complement lookup | NC150, TI150 | ✅ |
| 3 | 0205 | [Isomorphic Strings](topics/01-arrays-hashing/05-0205-isomorphic-strings/) | Easy | Two-way mapping | TI150 | ✅ |
| 3 | 0290 | [Word Pattern](topics/01-arrays-hashing/06-0290-word-pattern/) | Easy | Two-way mapping | TI150 | ✅ |
| 4 | 0058 | [Length of Last Word](topics/01-arrays-hashing/07-0058-length-of-last-word/) | Easy | Reverse scan | TI150 | ✅ |
| 4 | 0014 | [Longest Common Prefix](topics/01-arrays-hashing/08-0014-longest-common-prefix/) | Easy | Vertical scan | TI150 | ✅ |
| 4 | 0557 | [Reverse Words in a String III](topics/01-arrays-hashing/09-0557-reverse-words-in-a-string-iii/) | Easy | Reverse each word in place |  | ✅ |
| 5 | 0013 | [Roman to Integer](topics/01-arrays-hashing/10-0013-roman-to-integer/) | Easy | Hashmap, subtractive rule | TI150 | ✅ |
| 6 | 0169 | [Majority Element](topics/01-arrays-hashing/11-0169-majority-element/) | Easy | Boyer-Moore voting | TI150 | ✅ |
| 7 | 0303 | [Range Sum Query - Immutable](topics/01-arrays-hashing/12-0303-range-sum-query-immutable/) | Easy | Prefix sums |  | ✅ |
| 8 | 0448 | [Find All Numbers Disappeared in an Array](topics/01-arrays-hashing/13-0448-find-all-numbers-disappeared-in-an-array/) | Easy | Sign marking (index as hash) |  | ✅ |
| 9 | 0028 | [Find the Index of the First Occurrence in a String](topics/01-arrays-hashing/14-0028-find-the-index-of-the-first-occurrence-in-a-string/) | Easy | String matching (KMP optional) | TI150 | ✅ |
| 9 | 0459 | [Repeated Substring Pattern](topics/01-arrays-hashing/15-0459-repeated-substring-pattern/) | Easy | Divisor check / KMP period |  | ✅ |
| 10 | 0890 | [Find and Replace Pattern](topics/01-arrays-hashing/16-0890-find-and-replace-pattern/) | Medium | Bijection, two maps |  | ✅ |
| 11 | 0049 | [Group Anagrams](topics/01-arrays-hashing/17-0049-group-anagrams/) | Medium | Hashmap with canonical key | NC150, TI150 | ✅ |
| 11 | 0249 | [Group Shifted Strings](topics/01-arrays-hashing/18-0249-group-shifted-strings/) | Medium | Canonical gap key |  | ✅ |
| 12 | 0347 | [Top K Frequent Elements](topics/01-arrays-hashing/19-0347-top-k-frequent-elements/) | Medium | Bucket sort / heap | NC150 | ✅ |
| 12 | 0274 | [H-Index](topics/01-arrays-hashing/20-0274-h-index/) | Medium | Sort / counting | TI150 | ✅ |
| 13 | 0036 | [Valid Sudoku](topics/01-arrays-hashing/21-0036-valid-sudoku/) | Medium | Hash sets per row/col/box | NC150, TI150 | ✅ |
| 13 | 0128 | [Longest Consecutive Sequence](topics/01-arrays-hashing/22-0128-longest-consecutive-sequence/) | Medium | Hash set, start-of-run | NC150, TI150 | ✅ |
| 14 | 0012 | [Integer to Roman](topics/01-arrays-hashing/23-0012-integer-to-roman/) | Medium | Greedy over value table | TI150 | ✅ |
| 14 | 0006 | [Zigzag Conversion](topics/01-arrays-hashing/24-0006-zigzag-conversion/) | Medium | Row simulation | TI150 | ✅ |
| 14 | 0151 | [Reverse Words in a String](topics/01-arrays-hashing/25-0151-reverse-words-in-a-string/) | Medium | Split + reverse | TI150 | ✅ |
| 15 | 0189 | [Rotate Array](topics/01-arrays-hashing/26-0189-rotate-array/) | Medium | Reverse in place | TI150 | ✅ |
| 15 | 0031 | [Next Permutation](topics/01-arrays-hashing/27-0031-next-permutation/) | Medium | Pivot, swap, reverse suffix |  | ✅ |
| 16 | 0238 | [Product of Array Except Self](topics/01-arrays-hashing/28-0238-product-of-array-except-self/) | Medium | Prefix & suffix products | NC150, TI150 | ✅ |
| 16 | 0304 | [Range Sum Query 2D - Immutable](topics/01-arrays-hashing/29-0304-range-sum-query-2d-immutable/) | Medium | 2-D prefix sums |  | ✅ |
| 17 | 0560 | [Subarray Sum Equals K](topics/01-arrays-hashing/30-0560-subarray-sum-equals-k/) | Medium | Prefix sum + count map |  | ✅ |
| 17 | 0974 | [Subarray Sums Divisible by K](topics/01-arrays-hashing/31-0974-subarray-sums-divisible-by-k/) | Medium | Prefix remainder counts |  | ✅ |
| 17 | 0525 | [Contiguous Array](topics/01-arrays-hashing/32-0525-contiguous-array/) | Medium | Prefix balance + first-index map |  | ✅ |
| 18 | 0187 | [Repeated DNA Sequences](topics/01-arrays-hashing/33-0187-repeated-dna-sequences/) | Medium | Fixed window + set / 2-bit rolling |  | ✅ |
| 18 | 0271 | [Encode and Decode Strings](topics/01-arrays-hashing/34-0271-encode-and-decode-strings/) | Medium | Length-prefix encoding | NC150 | ✅ |
| 19 | 0229 | [Majority Element II](topics/01-arrays-hashing/35-0229-majority-element-ii/) | Medium | Boyer-Moore, two candidates |  | ✅ |
| 20 | 0380 | [Insert Delete GetRandom O(1)](topics/01-arrays-hashing/36-0380-insert-delete-getrandom-o1/) | Medium | Hashmap + array, swap-delete | TI150 | ✅ |
| 21 | 0418 | [Sentence Screen Fitting](topics/01-arrays-hashing/37-0418-sentence-screen-fitting/) | Medium | Joined-sentence pointer |  | ✅ |
| 22 | 0041 | [First Missing Positive](topics/01-arrays-hashing/38-0041-first-missing-positive/) | Hard | Cyclic placement (index as hash) |  | ✅ |
| 23 | 0214 | [Shortest Palindrome](topics/01-arrays-hashing/39-0214-shortest-palindrome/) | Hard | KMP on s + # + reverse(s) |  | ✅ |
| 24 | 0068 | [Text Justification](topics/01-arrays-hashing/40-0068-text-justification/) | Hard | Greedy line packing | TI150 | ✅ |

## 02. Two Pointers

**17/17 done** · 8 Easy · 8 Medium · 1 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0027 | [Remove Element](topics/02-two-pointers/01-0027-remove-element/) | Easy | Read/write pointers | TI150 | ✅ |
| 1 | 0283 | [Move Zeroes](topics/02-two-pointers/02-0283-move-zeroes/) | Easy | Read/write pointers |  | ✅ |
| 1 | 0026 | [Remove Duplicates from Sorted Array](topics/02-two-pointers/03-0026-remove-duplicates-from-sorted-array/) | Easy | Read/write pointers | TI150 | ✅ |
| 2 | 0125 | [Valid Palindrome](topics/02-two-pointers/04-0125-valid-palindrome/) | Easy | Converging pointers | NC150, TI150 | ✅ |
| 2 | 0680 | [Valid Palindrome II](topics/02-two-pointers/05-0680-valid-palindrome-ii/) | Easy | Converging, one skip |  | ✅ |
| 3 | 0392 | [Is Subsequence](topics/02-two-pointers/06-0392-is-subsequence/) | Easy | Two pointers on two strings | TI150 | ✅ |
| 4 | 0977 | [Squares of a Sorted Array](topics/02-two-pointers/07-0977-squares-of-a-sorted-array/) | Easy | Converging, fill from back |  | ✅ |
| 4 | 0088 | [Merge Sorted Array](topics/02-two-pointers/08-0088-merge-sorted-array/) | Easy | Merge from the back | TI150 | ✅ |
| 5 | 0167 | [Two Sum II - Input Array Is Sorted](topics/02-two-pointers/09-0167-two-sum-ii-input-array-is-sorted/) | Medium | Converging pointers on sorted | NC150, TI150 | ✅ |
| 6 | 0080 | [Remove Duplicates from Sorted Array II](topics/02-two-pointers/10-0080-remove-duplicates-from-sorted-array-ii/) | Medium | Read/write, compare k back | TI150 | ✅ |
| 6 | 0075 | [Sort Colors](topics/02-two-pointers/11-0075-sort-colors/) | Medium | Dutch national flag |  | ✅ |
| 7 | 0011 | [Container With Most Water](topics/02-two-pointers/12-0011-container-with-most-water/) | Medium | Converging, move shorter side | NC150, TI150 | ✅ |
| 8 | 0015 | [3Sum](topics/02-two-pointers/13-0015-3sum/) | Medium | Sort + fix one + two pointers | NC150, TI150 | ✅ |
| 8 | 0016 | [3Sum Closest](topics/02-two-pointers/14-0016-3sum-closest/) | Medium | Sort + fix one + two pointers |  | ✅ |
| 9 | 0018 | [4Sum](topics/02-two-pointers/15-0018-4sum/) | Medium | Sort + fix two + two pointers |  | ✅ |
| 10 | 0792 | [Number of Matching Subsequences](topics/02-two-pointers/16-0792-number-of-matching-subsequences/) | Medium | Waiting buckets per next char |  | ✅ |
| 11 | 0042 | [Trapping Rain Water](topics/02-two-pointers/17-0042-trapping-rain-water/) | Hard | Two pointers with running max | NC150, TI150 | ✅ |

## 03. Sliding Window

**18/18 done** · 2 Easy · 9 Medium · 7 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0121 | [Best Time to Buy and Sell Stock](topics/03-sliding-window/01-0121-best-time-to-buy-and-sell-stock/) | Easy | Running min | NC150, TI150 | ✅ |
| 2 | 0219 | [Contains Duplicate II](topics/03-sliding-window/02-0219-contains-duplicate-ii/) | Easy | Fixed window + set | TI150 | ✅ |
| 3 | 0003 | [Longest Substring Without Repeating Characters](topics/03-sliding-window/03-0003-longest-substring-without-repeating-characters/) | Medium | Variable window + last-seen map | NC150, TI150 | ✅ |
| 4 | 0209 | [Minimum Size Subarray Sum](topics/03-sliding-window/04-0209-minimum-size-subarray-sum/) | Medium | Variable window, shrink while valid | TI150 | ✅ |
| 4 | 0713 | [Subarray Product Less Than K](topics/03-sliding-window/05-0713-subarray-product-less-than-k/) | Medium | Window, count ending at r |  | ✅ |
| 5 | 1004 | [Max Consecutive Ones III](topics/03-sliding-window/06-1004-max-consecutive-ones-iii/) | Medium | Window with at most k zeros |  | ✅ |
| 5 | 0424 | [Longest Repeating Character Replacement](topics/03-sliding-window/07-0424-longest-repeating-character-replacement/) | Medium | Variable window + max freq | NC150 | ✅ |
| 6 | 0904 | [Fruit Into Baskets](topics/03-sliding-window/08-0904-fruit-into-baskets/) | Medium | Window, at most 2 distinct |  | ✅ |
| 6 | 0340 | [Longest Substring with At Most K Distinct Characters](topics/03-sliding-window/09-0340-longest-substring-with-at-most-k-distinct-characters/) | Medium | Window + char counts |  | ✅ |
| 7 | 0567 | [Permutation in String](topics/03-sliding-window/10-0567-permutation-in-string/) | Medium | Fixed window + counts | NC150 | ✅ |
| 7 | 0438 | [Find All Anagrams in a String](topics/03-sliding-window/11-0438-find-all-anagrams-in-a-string/) | Medium | Fixed window + count match |  | ✅ |
| 8 | 0076 | [Minimum Window Substring](topics/03-sliding-window/12-0076-minimum-window-substring/) | Hard | Variable window + need/have | NC150, TI150 | ✅ |
| 8 | 0727 | [Minimum Window Subsequence](topics/03-sliding-window/13-0727-minimum-window-subsequence/) | Hard | Forward scan + backward shrink |  | ✅ |
| 9 | 0030 | [Substring with Concatenation of All Words](topics/03-sliding-window/14-0030-substring-with-concatenation-of-all-words/) | Hard | Fixed window per offset + counts | TI150 | ✅ |
| 10 | 0992 | [Subarrays with K Different Integers](topics/03-sliding-window/15-0992-subarrays-with-k-different-integers/) | Hard | atMost(k) - atMost(k-1) |  | ✅ |
| 11 | 0239 | [Sliding Window Maximum](topics/03-sliding-window/16-0239-sliding-window-maximum/) | Hard | Monotonic deque | NC150 | ✅ |
| 11 | 0862 | [Shortest Subarray with Sum at Least K](topics/03-sliding-window/17-0862-shortest-subarray-with-sum-at-least-k/) | Hard | Prefix sums + monotonic deque |  | ✅ |
| 12 | 0220 | [Contains Duplicate III](topics/03-sliding-window/18-0220-contains-duplicate-iii/) | Hard | Window + buckets / ordered set |  | ✅ |

## 04. Stack

**21/21 done** · 2 Easy · 14 Medium · 5 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0020 | [Valid Parentheses](topics/04-stack/01-0020-valid-parentheses/) | Easy | Stack matching | NC150, TI150 | ✅ |
| 2 | 0496 | [Next Greater Element I](topics/04-stack/02-0496-next-greater-element-i/) | Easy | Monotonic stack + map |  | ✅ |
| 3 | 0921 | [Minimum Add to Make Parentheses Valid](topics/04-stack/03-0921-minimum-add-to-make-parentheses-valid/) | Medium | Balance counter |  | ✅ |
| 3 | 1249 | [Minimum Remove to Make Valid Parentheses](topics/04-stack/04-1249-minimum-remove-to-make-valid-parentheses/) | Medium | Stack of unmatched indices |  | ✅ |
| 4 | 0155 | [Min Stack](topics/04-stack/05-0155-min-stack/) | Medium | Stack of (val, min) | NC150, TI150 | ✅ |
| 4 | 0150 | [Evaluate Reverse Polish Notation](topics/04-stack/06-0150-evaluate-reverse-polish-notation/) | Medium | Operand stack | NC150, TI150 | ✅ |
| 5 | 0071 | [Simplify Path](topics/04-stack/07-0071-simplify-path/) | Medium | Stack of directory names | TI150 | ✅ |
| 6 | 0739 | [Daily Temperatures](topics/04-stack/08-0739-daily-temperatures/) | Medium | Monotonic decreasing stack | NC150 | ✅ |
| 6 | 0503 | [Next Greater Element II](topics/04-stack/09-0503-next-greater-element-ii/) | Medium | Monotonic stack, two passes (circular) |  | ✅ |
| 6 | 0901 | [Online Stock Span](topics/04-stack/10-0901-online-stock-span/) | Medium | Monotonic stack with spans |  | ✅ |
| 7 | 0402 | [Remove K Digits](topics/04-stack/11-0402-remove-k-digits/) | Medium | Monotonic increasing stack |  | ✅ |
| 7 | 0316 | [Remove Duplicate Letters](topics/04-stack/12-0316-remove-duplicate-letters/) | Medium | Monotonic stack + last occurrence |  | ✅ |
| 8 | 0853 | [Car Fleet](topics/04-stack/13-0853-car-fleet/) | Medium | Sort by position + stack of arrival times | NC150 | ✅ |
| 9 | 0022 | [Generate Parentheses](topics/04-stack/14-0022-generate-parentheses/) | Medium | Backtracking on open/close counts | NC150, TI150 | ✅ |
| 10 | 0227 | [Basic Calculator II](topics/04-stack/15-0227-basic-calculator-ii/) | Medium | Stack of terms, apply * / immediately |  | ✅ |
| 11 | 0907 | [Sum of Subarray Minimums](topics/04-stack/16-0907-sum-of-subarray-minimums/) | Medium | Monotonic stack, contribution counting |  | ✅ |
| 12 | 0032 | [Longest Valid Parentheses](topics/04-stack/17-0032-longest-valid-parentheses/) | Hard | Stack of indices / two counters |  | ✅ |
| 13 | 0084 | [Largest Rectangle in Histogram](topics/04-stack/18-0084-largest-rectangle-in-histogram/) | Hard | Monotonic increasing stack | NC150 | ✅ |
| 14 | 0085 | [Maximal Rectangle](topics/04-stack/19-0085-maximal-rectangle/) | Hard | Histogram per row + largest rectangle |  | ✅ |
| 15 | 0224 | [Basic Calculator](topics/04-stack/20-0224-basic-calculator/) | Hard | Stack for sign/paren context | TI150 | ✅ |
| 15 | 0772 | [Basic Calculator III](topics/04-stack/21-0772-basic-calculator-iii/) | Hard | Recursive descent / stack per paren |  | ✅ |

## 05. Binary Search

**23/23 done** · 5 Easy · 14 Medium · 4 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0704 | [Binary Search](topics/05-binary-search/01-0704-binary-search/) | Easy | Classic binary search | NC150 | ✅ |
| 2 | 0035 | [Search Insert Position](topics/05-binary-search/02-0035-search-insert-position/) | Easy | Lower bound | TI150 | ✅ |
| 2 | 0278 | [First Bad Version](topics/05-binary-search/03-0278-first-bad-version/) | Easy | Binary search for first true |  | ✅ |
| 3 | 0069 | [Sqrt(x)](topics/05-binary-search/04-0069-sqrtx/) | Easy | Binary search on answer | TI150 | ✅ |
| 3 | 0367 | [Valid Perfect Square](topics/05-binary-search/05-0367-valid-perfect-square/) | Easy | Binary search on answer |  | ✅ |
| 4 | 0034 | [Find First and Last Position of Element in Sorted Array](topics/05-binary-search/06-0034-find-first-and-last-position-of-element-in-sorted-array/) | Medium | Lower & upper bound | TI150 | ✅ |
| 4 | 0074 | [Search a 2D Matrix](topics/05-binary-search/07-0074-search-a-2d-matrix/) | Medium | Treat as flat sorted array | NC150, TI150 | ✅ |
| 5 | 0702 | [Search in a Sorted Array of Unknown Size](topics/05-binary-search/08-0702-search-in-a-sorted-array-of-unknown-size/) | Medium | Exponential search + binary search |  | ✅ |
| 5 | 0981 | [Time Based Key-Value Store](topics/05-binary-search/09-0981-time-based-key-value-store/) | Medium | Hashmap + binary search on time | NC150 | ✅ |
| 6 | 0852 | [Peak Index in a Mountain Array](topics/05-binary-search/10-0852-peak-index-in-a-mountain-array/) | Medium | Binary search on slope |  | ✅ |
| 6 | 0162 | [Find Peak Element](topics/05-binary-search/11-0162-find-peak-element/) | Medium | Binary search on slope | TI150 | ✅ |
| 7 | 0153 | [Find Minimum in Rotated Sorted Array](topics/05-binary-search/12-0153-find-minimum-in-rotated-sorted-array/) | Medium | Compare mid with right | NC150, TI150 | ✅ |
| 7 | 0033 | [Search in Rotated Sorted Array](topics/05-binary-search/13-0033-search-in-rotated-sorted-array/) | Medium | Find the sorted half | NC150, TI150 | ✅ |
| 7 | 0081 | [Search in Rotated Sorted Array II](topics/05-binary-search/14-0081-search-in-rotated-sorted-array-ii/) | Medium | Rotated binary search with duplicates |  | ✅ |
| 8 | 0240 | [Search a 2D Matrix II](topics/05-binary-search/15-0240-search-a-2d-matrix-ii/) | Medium | Staircase search from a corner |  | ✅ |
| 8 | 0275 | [H-Index II](topics/05-binary-search/16-0275-h-index-ii/) | Medium | Binary search on sorted citations |  | ✅ |
| 9 | 0875 | [Koko Eating Bananas](topics/05-binary-search/17-0875-koko-eating-bananas/) | Medium | Binary search on answer | NC150 | ✅ |
| 9 | 1283 | [Find the Smallest Divisor Given a Threshold](topics/05-binary-search/18-1283-find-the-smallest-divisor-given-a-threshold/) | Medium | Binary search on answer |  | ✅ |
| 9 | 1011 | [Capacity To Ship Packages Within D Days](topics/05-binary-search/19-1011-capacity-to-ship-packages-within-d-days/) | Medium | Binary search on answer + greedy check |  | ✅ |
| 10 | 0154 | [Find Minimum in Rotated Sorted Array II](topics/05-binary-search/20-0154-find-minimum-in-rotated-sorted-array-ii/) | Hard | Rotated min with duplicates (hi--) |  | ✅ |
| 11 | 0410 | [Split Array Largest Sum](topics/05-binary-search/21-0410-split-array-largest-sum/) | Hard | Binary search on answer + greedy check |  | ✅ |
| 12 | 0719 | [Find K-th Smallest Pair Distance](topics/05-binary-search/22-0719-find-k-th-smallest-pair-distance/) | Hard | Binary search on answer + two pointers |  | ✅ |
| 13 | 0004 | [Median of Two Sorted Arrays](topics/05-binary-search/23-0004-median-of-two-sorted-arrays/) | Hard | Binary search on partition | NC150, TI150 | ✅ |

## 06. Linked List

**26/26 done** · 7 Easy · 17 Medium · 2 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0206 | [Reverse Linked List](topics/06-linked-list/01-0206-reverse-linked-list/) | Easy | Iterative reversal | NC150 | ✅ |
| 1 | 0083 | [Remove Duplicates from Sorted List](topics/06-linked-list/02-0083-remove-duplicates-from-sorted-list/) | Easy | Skip equal next nodes |  | ✅ |
| 2 | 0021 | [Merge Two Sorted Lists](topics/06-linked-list/03-0021-merge-two-sorted-lists/) | Easy | Dummy head merge | NC150, TI150 | ✅ |
| 3 | 0876 | [Middle of the Linked List](topics/06-linked-list/04-0876-middle-of-the-linked-list/) | Easy | Slow/fast pointers |  | ✅ |
| 3 | 0141 | [Linked List Cycle](topics/06-linked-list/05-0141-linked-list-cycle/) | Easy | Floyd fast/slow | NC150, TI150 | ✅ |
| 4 | 0160 | [Intersection of Two Linked Lists](topics/06-linked-list/06-0160-intersection-of-two-linked-lists/) | Easy | Two pointers switch heads |  | ✅ |
| 5 | 0234 | [Palindrome Linked List](topics/06-linked-list/07-0234-palindrome-linked-list/) | Easy | Find middle, reverse second half |  | ✅ |
| 6 | 0019 | [Remove Nth Node From End of List](topics/06-linked-list/08-0019-remove-nth-node-from-end-of-list/) | Medium | Fast/slow with n gap | NC150, TI150 | ✅ |
| 6 | 0082 | [Remove Duplicates from Sorted List II](topics/06-linked-list/09-0082-remove-duplicates-from-sorted-list-ii/) | Medium | Dummy + skip duplicate runs | TI150 | ✅ |
| 7 | 0002 | [Add Two Numbers](topics/06-linked-list/10-0002-add-two-numbers/) | Medium | Digit-wise add with carry | NC150, TI150 | ✅ |
| 7 | 0445 | [Add Two Numbers II](topics/06-linked-list/11-0445-add-two-numbers-ii/) | Medium | Stacks / reverse, add with carry |  | ✅ |
| 8 | 0328 | [Odd Even Linked List](topics/06-linked-list/12-0328-odd-even-linked-list/) | Medium | Two chains, then join |  | ✅ |
| 8 | 0086 | [Partition List](topics/06-linked-list/13-0086-partition-list/) | Medium | Two dummy lists | TI150 | ✅ |
| 9 | 0024 | [Swap Nodes in Pairs](topics/06-linked-list/14-0024-swap-nodes-in-pairs/) | Medium | Dummy node + pointer rewiring |  | ✅ |
| 9 | 0092 | [Reverse Linked List II](topics/06-linked-list/15-0092-reverse-linked-list-ii/) | Medium | Sublist reversal | TI150 | ✅ |
| 9 | 0061 | [Rotate List](topics/06-linked-list/16-0061-rotate-list/) | Medium | Close ring, cut at n-k | TI150 | ✅ |
| 10 | 0142 | [Linked List Cycle II](topics/06-linked-list/17-0142-linked-list-cycle-ii/) | Medium | Floyd, then reset one pointer |  | ✅ |
| 10 | 0287 | [Find the Duplicate Number](topics/06-linked-list/18-0287-find-the-duplicate-number/) | Medium | Floyd cycle on indices | NC150 | ✅ |
| 11 | 0143 | [Reorder List](topics/06-linked-list/19-0143-reorder-list/) | Medium | Find mid + reverse + merge | NC150 | ✅ |
| 12 | 0147 | [Insertion Sort List](topics/06-linked-list/20-0147-insertion-sort-list/) | Medium | Dummy head + insertion |  | ✅ |
| 12 | 0148 | [Sort List](topics/06-linked-list/21-0148-sort-list/) | Medium | Merge sort on list | TI150 | ✅ |
| 13 | 0138 | [Copy List with Random Pointer](topics/06-linked-list/22-0138-copy-list-with-random-pointer/) | Medium | Hashmap old→new / interleave | NC150, TI150 | ✅ |
| 13 | 0430 | [Flatten a Multilevel Doubly Linked List](topics/06-linked-list/23-0430-flatten-a-multilevel-doubly-linked-list/) | Medium | DFS / stack splice |  | ✅ |
| 14 | 0146 | [LRU Cache](topics/06-linked-list/24-0146-lru-cache/) | Medium | Hashmap + doubly linked list | NC150, TI150 | ✅ |
| 15 | 0023 | [Merge k Sorted Lists](topics/06-linked-list/25-0023-merge-k-sorted-lists/) | Hard | Min-heap / divide & conquer | NC150, TI150 | ✅ |
| 16 | 0025 | [Reverse Nodes in k-Group](topics/06-linked-list/26-0025-reverse-nodes-in-k-group/) | Hard | Group reversal with dummy | NC150, TI150 | ✅ |

## 07. Trees

**53/53 done** · 17 Easy · 33 Medium · 3 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0104 | [Maximum Depth of Binary Tree](topics/07-trees/01-0104-maximum-depth-of-binary-tree/) | Easy | DFS height | NC150, TI150 | ✅ |
| 1 | 0226 | [Invert Binary Tree](topics/07-trees/02-0226-invert-binary-tree/) | Easy | DFS swap children | NC150, TI150 | ✅ |
| 2 | 0100 | [Same Tree](topics/07-trees/03-0100-same-tree/) | Easy | Parallel DFS | NC150, TI150 | ✅ |
| 2 | 0101 | [Symmetric Tree](topics/07-trees/04-0101-symmetric-tree/) | Easy | Mirror DFS | TI150 | ✅ |
| 2 | 0572 | [Subtree of Another Tree](topics/07-trees/05-0572-subtree-of-another-tree/) | Easy | DFS + same-tree check | NC150 | ✅ |
| 3 | 0111 | [Minimum Depth of Binary Tree](topics/07-trees/06-0111-minimum-depth-of-binary-tree/) | Easy | BFS to first leaf |  | ✅ |
| 3 | 0637 | [Average of Levels in Binary Tree](topics/07-trees/07-0637-average-of-levels-in-binary-tree/) | Easy | BFS by level | TI150 | ✅ |
| 4 | 0112 | [Path Sum](topics/07-trees/08-0112-path-sum/) | Easy | DFS with remaining sum | TI150 | ✅ |
| 4 | 1022 | [Sum of Root To Leaf Binary Numbers](topics/07-trees/09-1022-sum-of-root-to-leaf-binary-numbers/) | Easy | DFS carrying value |  | ✅ |
| 4 | 0257 | [Binary Tree Paths](topics/07-trees/10-0257-binary-tree-paths/) | Easy | DFS building paths |  | ✅ |
| 5 | 0110 | [Balanced Binary Tree](topics/07-trees/11-0110-balanced-binary-tree/) | Easy | DFS height with early exit | NC150 | ✅ |
| 5 | 0543 | [Diameter of Binary Tree](topics/07-trees/12-0543-diameter-of-binary-tree/) | Easy | DFS height, update global | NC150 | ✅ |
| 6 | 0108 | [Convert Sorted Array to Binary Search Tree](topics/07-trees/13-0108-convert-sorted-array-to-binary-search-tree/) | Easy | Divide at middle | TI150 | ✅ |
| 7 | 0530 | [Minimum Absolute Difference in BST](topics/07-trees/14-0530-minimum-absolute-difference-in-bst/) | Easy | Inorder, track prev | TI150 | ✅ |
| 7 | 0783 | [Minimum Distance Between BST Nodes](topics/07-trees/15-0783-minimum-distance-between-bst-nodes/) | Easy | Inorder, adjacent difference |  | ✅ |
| 7 | 0897 | [Increasing Order Search Tree](topics/07-trees/16-0897-increasing-order-search-tree/) | Easy | Inorder relink |  | ✅ |
| 8 | 0222 | [Count Complete Tree Nodes](topics/07-trees/17-0222-count-complete-tree-nodes/) | Easy | Compare left/right heights | TI150 | ✅ |
| 9 | 0102 | [Binary Tree Level Order Traversal](topics/07-trees/18-0102-binary-tree-level-order-traversal/) | Medium | BFS by level | NC150, TI150 | ✅ |
| 9 | 0199 | [Binary Tree Right Side View](topics/07-trees/19-0199-binary-tree-right-side-view/) | Medium | BFS, last per level | NC150, TI150 | ✅ |
| 9 | 0515 | [Find Largest Value in Each Tree Row](topics/07-trees/20-0515-find-largest-value-in-each-tree-row/) | Medium | BFS level max |  | ✅ |
| 9 | 0107 | [Binary Tree Level Order Traversal II](topics/07-trees/21-0107-binary-tree-level-order-traversal-ii/) | Medium | BFS, reverse levels |  | ✅ |
| 10 | 0103 | [Binary Tree Zigzag Level Order Traversal](topics/07-trees/22-0103-binary-tree-zigzag-level-order-traversal/) | Medium | BFS, alternate direction | TI150 | ✅ |
| 10 | 0116 | [Populating Next Right Pointers in Each Node](topics/07-trees/23-0116-populating-next-right-pointers-in-each-node/) | Medium | Level links using next pointers |  | ✅ |
| 10 | 0117 | [Populating Next Right Pointers in Each Node II](topics/07-trees/24-0117-populating-next-right-pointers-in-each-node-ii/) | Medium | Level linking with dummy | TI150 | ✅ |
| 11 | 0958 | [Check Completeness of a Binary Tree](topics/07-trees/25-0958-check-completeness-of-a-binary-tree/) | Medium | BFS, no node after a gap |  | ✅ |
| 11 | 0662 | [Maximum Width of Binary Tree](topics/07-trees/26-0662-maximum-width-of-binary-tree/) | Medium | BFS with position indices |  | ✅ |
| 12 | 1448 | [Count Good Nodes in Binary Tree](topics/07-trees/27-1448-count-good-nodes-in-binary-tree/) | Medium | DFS with path max | NC150 | ✅ |
| 12 | 0129 | [Sum Root to Leaf Numbers](topics/07-trees/28-0129-sum-root-to-leaf-numbers/) | Medium | DFS carrying the number | TI150 | ✅ |
| 12 | 0113 | [Path Sum II](topics/07-trees/29-0113-path-sum-ii/) | Medium | DFS with path backtracking |  | ✅ |
| 13 | 0298 | [Binary Tree Longest Consecutive Sequence](topics/07-trees/30-0298-binary-tree-longest-consecutive-sequence/) | Medium | DFS carrying run length |  | ✅ |
| 13 | 0437 | [Path Sum III](topics/07-trees/31-0437-path-sum-iii/) | Medium | Prefix sums on root paths |  | ✅ |
| 14 | 0098 | [Validate Binary Search Tree](topics/07-trees/32-0098-validate-binary-search-tree/) | Medium | DFS with bounds | NC150, TI150 | ✅ |
| 14 | 0230 | [Kth Smallest Element in a BST](topics/07-trees/33-0230-kth-smallest-element-in-a-bst/) | Medium | Inorder traversal | NC150, TI150 | ✅ |
| 14 | 0173 | [Binary Search Tree Iterator](topics/07-trees/34-0173-binary-search-tree-iterator/) | Medium | Controlled inorder with stack | TI150 | ✅ |
| 15 | 0235 | [Lowest Common Ancestor of a Binary Search Tree](topics/07-trees/35-0235-lowest-common-ancestor-of-a-binary-search-tree/) | Medium | BST split point | NC150 | ✅ |
| 15 | 0450 | [Delete Node in a BST](topics/07-trees/36-0450-delete-node-in-a-bst/) | Medium | BST delete with successor |  | ✅ |
| 15 | 0449 | [Serialize and Deserialize BST](topics/07-trees/37-0449-serialize-and-deserialize-bst/) | Medium | Preorder + bounds |  | ✅ |
| 16 | 0236 | [Lowest Common Ancestor of a Binary Tree](topics/07-trees/38-0236-lowest-common-ancestor-of-a-binary-tree/) | Medium | Postorder DFS | TI150 | ✅ |
| 16 | 1650 | [Lowest Common Ancestor of a Binary Tree III](topics/07-trees/39-1650-lowest-common-ancestor-of-a-binary-tree-iii/) | Medium | Parent pointers, two-pointer switch |  | ✅ |
| 16 | 1123 | [Lowest Common Ancestor of Deepest Leaves](topics/07-trees/40-1123-lowest-common-ancestor-of-deepest-leaves/) | Medium | Post-order (depth, node) |  | ✅ |
| 17 | 0687 | [Longest Univalue Path](topics/07-trees/41-0687-longest-univalue-path/) | Medium | Post-order arm lengths |  | ✅ |
| 18 | 0863 | [All Nodes Distance K in Binary Tree](topics/07-trees/42-0863-all-nodes-distance-k-in-binary-tree/) | Medium | Parent map + BFS |  | ✅ |
| 19 | 0105 | [Construct Binary Tree from Preorder and Inorder Traversal](topics/07-trees/43-0105-construct-binary-tree-from-preorder-and-inorder-traversal/) | Medium | Recursion + inorder index map | NC150, TI150 | ✅ |
| 19 | 0106 | [Construct Binary Tree from Inorder and Postorder Traversal](topics/07-trees/44-0106-construct-binary-tree-from-inorder-and-postorder-traversal/) | Medium | Recursion + inorder index map | TI150 | ✅ |
| 19 | 0889 | [Construct Binary Tree from Preorder and Postorder Traversal](topics/07-trees/45-0889-construct-binary-tree-from-preorder-and-postorder-traversal/) | Medium | Recursive split by root's left child |  | ✅ |
| 20 | 1382 | [Balance a Binary Search Tree](topics/07-trees/46-1382-balance-a-binary-search-tree/) | Medium | Inorder to array, rebuild |  | ✅ |
| 20 | 0109 | [Convert Sorted List to Binary Search Tree](topics/07-trees/47-0109-convert-sorted-list-to-binary-search-tree/) | Medium | Inorder simulation / middle split |  | ✅ |
| 21 | 0114 | [Flatten Binary Tree to Linked List](topics/07-trees/48-0114-flatten-binary-tree-to-linked-list/) | Medium | Reverse preorder / Morris | TI150 | ✅ |
| 22 | 0427 | [Construct Quad Tree](topics/07-trees/49-0427-construct-quad-tree/) | Medium | Divide & conquer on grid | TI150 | ✅ |
| 23 | 0652 | [Find Duplicate Subtrees](topics/07-trees/50-0652-find-duplicate-subtrees/) | Medium | Subtree serialization + map |  | ✅ |
| 24 | 0124 | [Binary Tree Maximum Path Sum](topics/07-trees/51-0124-binary-tree-maximum-path-sum/) | Hard | DFS gain, update global | NC150, TI150 | ✅ |
| 25 | 0297 | [Serialize and Deserialize Binary Tree](topics/07-trees/52-0297-serialize-and-deserialize-binary-tree/) | Hard | Preorder with null markers | NC150 | ✅ |
| 26 | 0987 | [Vertical Order Traversal of a Binary Tree](topics/07-trees/53-0987-vertical-order-traversal-of-a-binary-tree/) | Hard | DFS with (col, row, val) sort |  | ✅ |

## 08. Tries

**6/6 done** · 0 Easy · 5 Medium · 1 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0208 | [Implement Trie (Prefix Tree)](topics/08-tries/01-0208-implement-trie-prefix-tree/) | Medium | Trie | NC150, TI150 | ✅ |
| 2 | 0648 | [Replace Words](topics/08-tries/02-0648-replace-words/) | Medium | Trie of roots, shortest prefix |  | ✅ |
| 2 | 1268 | [Search Suggestions System](topics/08-tries/03-1268-search-suggestions-system/) | Medium | Trie / sort + binary search |  | ✅ |
| 3 | 0211 | [Design Add and Search Words Data Structure](topics/08-tries/04-0211-design-add-and-search-words-data-structure/) | Medium | Trie + DFS on wildcard | NC150, TI150 | ✅ |
| 4 | 0421 | [Maximum XOR of Two Numbers in an Array](topics/08-tries/05-0421-maximum-xor-of-two-numbers-in-an-array/) | Medium | Binary trie, greedy opposite bit |  | ✅ |
| 5 | 0212 | [Word Search II](topics/08-tries/06-0212-word-search-ii/) | Hard | Trie + grid backtracking | NC150, TI150 | ✅ |

## 09. Heap / Priority Queue

**19/19 done** · 2 Easy · 10 Medium · 7 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 1046 | [Last Stone Weight](topics/09-heap-priority-queue/01-1046-last-stone-weight/) | Easy | Max-heap simulation | NC150 | ✅ |
| 1 | 0703 | [Kth Largest Element in a Stream](topics/09-heap-priority-queue/02-0703-kth-largest-element-in-a-stream/) | Easy | Min-heap of size k | NC150 | ✅ |
| 2 | 0215 | [Kth Largest Element in an Array](topics/09-heap-priority-queue/03-0215-kth-largest-element-in-an-array/) | Medium | Min-heap of size k / quickselect | NC150, TI150 | ✅ |
| 2 | 0973 | [K Closest Points to Origin](topics/09-heap-priority-queue/04-0973-k-closest-points-to-origin/) | Medium | Max-heap of size k | NC150 | ✅ |
| 3 | 0692 | [Top K Frequent Words](topics/09-heap-priority-queue/05-0692-top-k-frequent-words/) | Medium | Count + heap with custom order |  | ✅ |
| 3 | 0658 | [Find K Closest Elements](topics/09-heap-priority-queue/06-0658-find-k-closest-elements/) | Medium | Binary search window / heap |  | ✅ |
| 4 | 0373 | [Find K Pairs with Smallest Sums](topics/09-heap-priority-queue/07-0373-find-k-pairs-with-smallest-sums/) | Medium | Min-heap frontier | TI150 | ✅ |
| 4 | 0378 | [Kth Smallest Element in a Sorted Matrix](topics/09-heap-priority-queue/08-0378-kth-smallest-element-in-a-sorted-matrix/) | Medium | Min-heap of rows / binary search on value |  | ✅ |
| 5 | 0355 | [Design Twitter](topics/09-heap-priority-queue/09-0355-design-twitter/) | Medium | Heap merge of k feeds | NC150 | ✅ |
| 6 | 0621 | [Task Scheduler](topics/09-heap-priority-queue/10-0621-task-scheduler/) | Medium | Greedy counting / max-heap | NC150 | ✅ |
| 6 | 0767 | [Reorganize String](topics/09-heap-priority-queue/11-0767-reorganize-string/) | Medium | Max-heap, place most frequent |  | ✅ |
| 7 | 1834 | [Single-Threaded CPU](topics/09-heap-priority-queue/12-1834-single-threaded-cpu/) | Medium | Sort by time + min-heap |  | ✅ |
| 8 | 0295 | [Find Median from Data Stream](topics/09-heap-priority-queue/13-0295-find-median-from-data-stream/) | Hard | Two heaps | NC150, TI150 | ✅ |
| 9 | 0480 | [Sliding Window Median](topics/09-heap-priority-queue/14-0480-sliding-window-median/) | Hard | Two heaps + lazy deletion |  | ✅ |
| 10 | 0358 | [Rearrange String k Distance Apart](topics/09-heap-priority-queue/15-0358-rearrange-string-k-distance-apart/) | Hard | Max-heap + cooldown queue |  | ✅ |
| 11 | 0502 | [IPO](topics/09-heap-priority-queue/16-0502-ipo/) | Hard | Sort by capital + max-heap | TI150 | ✅ |
| 11 | 0857 | [Minimum Cost to Hire K Workers](topics/09-heap-priority-queue/17-0857-minimum-cost-to-hire-k-workers/) | Hard | Sort by ratio + max-heap of quality |  | ✅ |
| 12 | 0632 | [Smallest Range Covering Elements from K Lists](topics/09-heap-priority-queue/18-0632-smallest-range-covering-elements-from-k-lists/) | Hard | K-way merge heap + running max |  | ✅ |
| 13 | 0407 | [Trapping Rain Water II](topics/09-heap-priority-queue/19-0407-trapping-rain-water-ii/) | Hard | Min-heap from the border (Dijkstra-like) |  | ✅ |

## 10. Backtracking

**19/19 done** · 0 Easy · 14 Medium · 5 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0078 | [Subsets](topics/10-backtracking/01-0078-subsets/) | Medium | Include/exclude | NC150 | ✅ |
| 1 | 0077 | [Combinations](topics/10-backtracking/02-0077-combinations/) | Medium | Backtrack choose k | TI150 | ✅ |
| 2 | 0046 | [Permutations](topics/10-backtracking/03-0046-permutations/) | Medium | Backtrack with used[] | NC150, TI150 | ✅ |
| 2 | 0017 | [Letter Combinations of a Phone Number](topics/10-backtracking/04-0017-letter-combinations-of-a-phone-number/) | Medium | Backtrack over digit map | NC150, TI150 | ✅ |
| 3 | 0039 | [Combination Sum](topics/10-backtracking/05-0039-combination-sum/) | Medium | Backtrack with reuse | NC150, TI150 | ✅ |
| 3 | 0216 | [Combination Sum III](topics/10-backtracking/06-0216-combination-sum-iii/) | Medium | Backtracking with count and sum |  | ✅ |
| 4 | 0090 | [Subsets II](topics/10-backtracking/07-0090-subsets-ii/) | Medium | Sort + skip duplicates | NC150 | ✅ |
| 4 | 0040 | [Combination Sum II](topics/10-backtracking/08-0040-combination-sum-ii/) | Medium | Sort + skip duplicates, no reuse | NC150 | ✅ |
| 4 | 0047 | [Permutations II](topics/10-backtracking/09-0047-permutations-ii/) | Medium | Backtracking, skip equal siblings |  | ✅ |
| 5 | 0131 | [Palindrome Partitioning](topics/10-backtracking/10-0131-palindrome-partitioning/) | Medium | Backtrack on cut points | NC150 | ✅ |
| 5 | 0093 | [Restore IP Addresses](topics/10-backtracking/11-0093-restore-ip-addresses/) | Medium | Backtracking over 4 segments |  | ✅ |
| 6 | 0079 | [Word Search](topics/10-backtracking/12-0079-word-search/) | Medium | Grid DFS backtracking | NC150, TI150 | ✅ |
| 7 | 0291 | [Word Pattern II](topics/10-backtracking/13-0291-word-pattern-ii/) | Medium | Backtracking with bijection maps |  | ✅ |
| 7 | 0698 | [Partition to K Equal Sum Subsets](topics/10-backtracking/14-0698-partition-to-k-equal-sum-subsets/) | Medium | Backtracking buckets / bitmask DP |  | ✅ |
| 8 | 0051 | [N-Queens](topics/10-backtracking/15-0051-n-queens/) | Hard | Backtrack with col/diag sets | NC150 | ✅ |
| 8 | 0052 | [N-Queens II](topics/10-backtracking/16-0052-n-queens-ii/) | Hard | Backtrack with col/diag sets (count) | TI150 | ✅ |
| 9 | 0037 | [Sudoku Solver](topics/10-backtracking/17-0037-sudoku-solver/) | Hard | Backtracking with row/col/box sets |  | ✅ |
| 10 | 0980 | [Unique Paths III](topics/10-backtracking/18-0980-unique-paths-iii/) | Hard | DFS covering every cell |  | ✅ |
| 11 | 0301 | [Remove Invalid Parentheses](topics/10-backtracking/19-0301-remove-invalid-parentheses/) | Hard | BFS by removals / DFS with counts |  | ✅ |

## 11. Graphs

**29/29 done** · 1 Easy · 24 Medium · 4 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0463 | [Island Perimeter](topics/11-graphs/01-0463-island-perimeter/) | Easy | Count edges per land cell |  | ✅ |
| 2 | 0200 | [Number of Islands](topics/11-graphs/02-0200-number-of-islands/) | Medium | Grid DFS/BFS flood fill | NC150, TI150 | ✅ |
| 2 | 0695 | [Max Area of Island](topics/11-graphs/03-0695-max-area-of-island/) | Medium | Grid DFS | NC150 | ✅ |
| 3 | 0130 | [Surrounded Regions](topics/11-graphs/04-0130-surrounded-regions/) | Medium | DFS from border | NC150, TI150 | ✅ |
| 3 | 1020 | [Number of Enclaves](topics/11-graphs/05-1020-number-of-enclaves/) | Medium | Flood fill from the border |  | ✅ |
| 3 | 0417 | [Pacific Atlantic Water Flow](topics/11-graphs/06-0417-pacific-atlantic-water-flow/) | Medium | Reverse DFS from both oceans | NC150 | ✅ |
| 4 | 0547 | [Number of Provinces](topics/11-graphs/07-0547-number-of-provinces/) | Medium | DFS / union-find components |  | ✅ |
| 4 | 0323 | [Number of Connected Components in an Undirected Graph](topics/11-graphs/08-0323-number-of-connected-components-in-an-undirected-graph/) | Medium | Union-Find / DFS | NC150 | ✅ |
| 5 | 0133 | [Clone Graph](topics/11-graphs/09-0133-clone-graph/) | Medium | DFS + hashmap old→new | NC150, TI150 | ✅ |
| 6 | 0994 | [Rotting Oranges](topics/11-graphs/10-0994-rotting-oranges/) | Medium | Multi-source BFS | NC150 | ✅ |
| 6 | 0286 | [Walls and Gates](topics/11-graphs/11-0286-walls-and-gates/) | Medium | Multi-source BFS | NC150 | ✅ |
| 6 | 0542 | [01 Matrix](topics/11-graphs/12-0542-01-matrix/) | Medium | Multi-source BFS from zeros |  | ✅ |
| 7 | 1306 | [Jump Game III](topics/11-graphs/13-1306-jump-game-iii/) | Medium | BFS/DFS over indices |  | ✅ |
| 7 | 0909 | [Snakes and Ladders](topics/11-graphs/14-0909-snakes-and-ladders/) | Medium | BFS on board | TI150 | ✅ |
| 8 | 0433 | [Minimum Genetic Mutation](topics/11-graphs/15-0433-minimum-genetic-mutation/) | Medium | BFS over strings | TI150 | ✅ |
| 8 | 0752 | [Open the Lock](topics/11-graphs/16-0752-open-the-lock/) | Medium | BFS over states |  | ✅ |
| 9 | 0207 | [Course Schedule](topics/11-graphs/17-0207-course-schedule/) | Medium | Cycle detection / Kahn's | NC150, TI150 | ✅ |
| 9 | 0210 | [Course Schedule II](topics/11-graphs/18-0210-course-schedule-ii/) | Medium | Topological sort | NC150, TI150 | ✅ |
| 10 | 1462 | [Course Schedule IV](topics/11-graphs/19-1462-course-schedule-iv/) | Medium | Topological order + reachability sets |  | ✅ |
| 10 | 0310 | [Minimum Height Trees](topics/11-graphs/20-0310-minimum-height-trees/) | Medium | Peel leaves (topological trim) |  | ✅ |
| 11 | 0785 | [Is Graph Bipartite?](topics/11-graphs/21-0785-is-graph-bipartite/) | Medium | 2-coloring BFS/DFS |  | ✅ |
| 12 | 0684 | [Redundant Connection](topics/11-graphs/22-0684-redundant-connection/) | Medium | Union-Find | NC150 | ✅ |
| 12 | 0261 | [Graph Valid Tree](topics/11-graphs/23-0261-graph-valid-tree/) | Medium | n-1 edges + connected | NC150 | ✅ |
| 12 | 0990 | [Satisfiability of Equality Equations](topics/11-graphs/24-0990-satisfiability-of-equality-equations/) | Medium | Union-find, then check != |  | ✅ |
| 13 | 0399 | [Evaluate Division](topics/11-graphs/25-0399-evaluate-division/) | Medium | Weighted graph DFS / weighted Union-Find | TI150 | ✅ |
| 14 | 0127 | [Word Ladder](topics/11-graphs/26-0127-word-ladder/) | Hard | BFS with wildcard buckets | NC150, TI150 | ✅ |
| 15 | 0827 | [Making A Large Island](topics/11-graphs/27-0827-making-a-large-island/) | Hard | Label islands, try each zero |  | ✅ |
| 16 | 0317 | [Shortest Distance from All Buildings](topics/11-graphs/28-0317-shortest-distance-from-all-buildings/) | Hard | BFS from each building, sum distances |  | ✅ |
| 17 | 0305 | [Number of Islands II](topics/11-graphs/29-0305-number-of-islands-ii/) | Hard | Online union-find |  | ✅ |

## 12. Advanced Graphs

**10/10 done** · 1 Easy · 5 Medium · 4 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0953 | [Verifying an Alien Dictionary](topics/12-advanced-graphs/01-0953-verifying-an-alien-dictionary/) | Easy | Rank map, compare neighbours |  | ✅ |
| 2 | 0743 | [Network Delay Time](topics/12-advanced-graphs/02-0743-network-delay-time/) | Medium | Dijkstra | NC150 | ✅ |
| 3 | 1514 | [Path with Maximum Probability](topics/12-advanced-graphs/03-1514-path-with-maximum-probability/) | Medium | Dijkstra with max-heap of probability |  | ✅ |
| 3 | 1631 | [Path With Minimum Effort](topics/12-advanced-graphs/04-1631-path-with-minimum-effort/) | Medium | Dijkstra on max edge / binary search |  | ✅ |
| 4 | 1584 | [Min Cost to Connect All Points](topics/12-advanced-graphs/05-1584-min-cost-to-connect-all-points/) | Medium | MST (Prim's) | NC150 | ✅ |
| 5 | 0787 | [Cheapest Flights Within K Stops](topics/12-advanced-graphs/06-0787-cheapest-flights-within-k-stops/) | Medium | Bellman-Ford, k+1 rounds | NC150 | ✅ |
| 6 | 0778 | [Swim in Rising Water](topics/12-advanced-graphs/07-0778-swim-in-rising-water/) | Hard | Dijkstra on max edge | NC150 | ✅ |
| 7 | 0269 | [Alien Dictionary](topics/12-advanced-graphs/08-0269-alien-dictionary/) | Hard | Topological sort on chars | NC150 | ✅ |
| 8 | 0332 | [Reconstruct Itinerary](topics/12-advanced-graphs/09-0332-reconstruct-itinerary/) | Hard | Hierholzer (Eulerian path) | NC150 | ✅ |
| 9 | 1192 | [Critical Connections in a Network](topics/12-advanced-graphs/10-1192-critical-connections-in-a-network/) | Hard | Tarjan bridges (low-link) |  | ✅ |

## 13. 1-D Dynamic Programming

**23/23 done** · 2 Easy · 16 Medium · 5 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0070 | [Climbing Stairs](topics/13-1d-dp/01-0070-climbing-stairs/) | Easy | Fibonacci DP | NC150, TI150 | ✅ |
| 1 | 0746 | [Min Cost Climbing Stairs](topics/13-1d-dp/02-0746-min-cost-climbing-stairs/) | Easy | Linear DP | NC150 | ✅ |
| 2 | 0198 | [House Robber](topics/13-1d-dp/03-0198-house-robber/) | Medium | Take/skip DP | NC150, TI150 | ✅ |
| 2 | 0213 | [House Robber II](topics/13-1d-dp/04-0213-house-robber-ii/) | Medium | Two passes of House Robber | NC150 | ✅ |
| 3 | 0740 | [Delete and Earn](topics/13-1d-dp/05-0740-delete-and-earn/) | Medium | Bucket sums, then House Robber |  | ✅ |
| 3 | 0337 | [House Robber III](topics/13-1d-dp/06-0337-house-robber-iii/) | Medium | Tree DP (rob, skip) pairs |  | ✅ |
| 4 | 0091 | [Decode Ways](topics/13-1d-dp/07-0091-decode-ways/) | Medium | Linear DP on 1/2 digits | NC150 | ✅ |
| 5 | 0322 | [Coin Change](topics/13-1d-dp/08-0322-coin-change/) | Medium | Unbounded knapsack (min) | NC150, TI150 | ✅ |
| 5 | 0279 | [Perfect Squares](topics/13-1d-dp/09-0279-perfect-squares/) | Medium | Unbounded knapsack DP / BFS |  | ✅ |
| 6 | 0377 | [Combination Sum IV](topics/13-1d-dp/10-0377-combination-sum-iv/) | Medium | Ordered count DP (amount outer) |  | ✅ |
| 7 | 0416 | [Partition Equal Subset Sum](topics/13-1d-dp/11-0416-partition-equal-subset-sum/) | Medium | 0/1 knapsack subset sum | NC150 | ✅ |
| 7 | 1049 | [Last Stone Weight II](topics/13-1d-dp/12-1049-last-stone-weight-ii/) | Medium | Subset sum closest to half |  | ✅ |
| 8 | 0139 | [Word Break](topics/13-1d-dp/13-0139-word-break/) | Medium | Prefix DP + dictionary | NC150, TI150 | ✅ |
| 9 | 0647 | [Palindromic Substrings](topics/13-1d-dp/14-0647-palindromic-substrings/) | Medium | Expand around center | NC150 | ✅ |
| 9 | 0005 | [Longest Palindromic Substring](topics/13-1d-dp/15-0005-longest-palindromic-substring/) | Medium | Expand around center | NC150, TI150 | ✅ |
| 10 | 0152 | [Maximum Product Subarray](topics/13-1d-dp/16-0152-maximum-product-subarray/) | Medium | Track max & min | NC150 | ✅ |
| 11 | 0300 | [Longest Increasing Subsequence](topics/13-1d-dp/17-0300-longest-increasing-subsequence/) | Medium | DP / patience sort + binary search | NC150, TI150 | ✅ |
| 11 | 0673 | [Number of Longest Increasing Subsequence](topics/13-1d-dp/18-0673-number-of-longest-increasing-subsequence/) | Medium | LIS DP with counts |  | ✅ |
| 12 | 0639 | [Decode Ways II](topics/13-1d-dp/19-0639-decode-ways-ii/) | Hard | Decode Ways DP with * cases |  | ✅ |
| 13 | 0140 | [Word Break II](topics/13-1d-dp/20-0140-word-break-ii/) | Hard | Memoized DFS returning sentences |  | ✅ |
| 13 | 0472 | [Concatenated Words](topics/13-1d-dp/21-0472-concatenated-words/) | Hard | Word Break per word (shorter words) |  | ✅ |
| 14 | 0132 | [Palindrome Partitioning II](topics/13-1d-dp/22-0132-palindrome-partitioning-ii/) | Hard | Palindrome table + min cuts DP |  | ✅ |
| 15 | 0354 | [Russian Doll Envelopes](topics/13-1d-dp/23-0354-russian-doll-envelopes/) | Hard | Sort (w asc, h desc) + LIS |  | ✅ |

## 14. 2-D Dynamic Programming

**30/30 done** · 0 Easy · 17 Medium · 13 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0062 | [Unique Paths](topics/14-2d-dp/01-0062-unique-paths/) | Medium | Grid DP | NC150 | ✅ |
| 1 | 0063 | [Unique Paths II](topics/14-2d-dp/02-0063-unique-paths-ii/) | Medium | Grid DP with obstacles | TI150 | ✅ |
| 2 | 0064 | [Minimum Path Sum](topics/14-2d-dp/03-0064-minimum-path-sum/) | Medium | Grid DP | TI150 | ✅ |
| 2 | 0931 | [Minimum Falling Path Sum](topics/14-2d-dp/04-0931-minimum-falling-path-sum/) | Medium | Grid DP from the row above |  | ✅ |
| 2 | 0120 | [Triangle](topics/14-2d-dp/05-0120-triangle/) | Medium | Bottom-up DP | TI150 | ✅ |
| 3 | 0221 | [Maximal Square](topics/14-2d-dp/06-0221-maximal-square/) | Medium | Grid DP, min of 3 neighbors | TI150 | ✅ |
| 3 | 1277 | [Count Square Submatrices with All Ones](topics/14-2d-dp/07-1277-count-square-submatrices-with-all-ones/) | Medium | Maximal-square DP, sum of values |  | ✅ |
| 4 | 0518 | [Coin Change II](topics/14-2d-dp/08-0518-coin-change-ii/) | Medium | Unbounded knapsack (count) | NC150 | ✅ |
| 4 | 0494 | [Target Sum](topics/14-2d-dp/09-0494-target-sum/) | Medium | Subset-sum DP / memo | NC150 | ✅ |
| 5 | 0309 | [Best Time to Buy and Sell Stock with Cooldown](topics/14-2d-dp/10-0309-best-time-to-buy-and-sell-stock-with-cooldown/) | Medium | State machine DP | NC150 | ✅ |
| 5 | 0714 | [Best Time to Buy and Sell Stock with Transaction Fee](topics/14-2d-dp/11-0714-best-time-to-buy-and-sell-stock-with-transaction-fee/) | Medium | Hold/cash state machine |  | ✅ |
| 6 | 1143 | [Longest Common Subsequence](topics/14-2d-dp/12-1143-longest-common-subsequence/) | Medium | Two-string DP | NC150 | ✅ |
| 6 | 0583 | [Delete Operation for Two Strings](topics/14-2d-dp/13-0583-delete-operation-for-two-strings/) | Medium | LCS-based DP |  | ✅ |
| 6 | 0516 | [Longest Palindromic Subsequence](topics/14-2d-dp/14-0516-longest-palindromic-subsequence/) | Medium | Interval DP / LCS with reverse |  | ✅ |
| 7 | 0072 | [Edit Distance](topics/14-2d-dp/15-0072-edit-distance/) | Medium | Two-string DP | NC150, TI150 | ✅ |
| 7 | 0097 | [Interleaving String](topics/14-2d-dp/16-0097-interleaving-string/) | Medium | Two-string DP | NC150, TI150 | ✅ |
| 8 | 1039 | [Minimum Score Triangulation of Polygon](topics/14-2d-dp/17-1039-minimum-score-triangulation-of-polygon/) | Medium | Interval DP |  | ✅ |
| 9 | 0115 | [Distinct Subsequences](topics/14-2d-dp/18-0115-distinct-subsequences/) | Hard | Two-string DP | NC150 | ✅ |
| 9 | 0940 | [Distinct Subsequences II](topics/14-2d-dp/19-0940-distinct-subsequences-ii/) | Hard | DP with last-occurrence subtraction |  | ✅ |
| 10 | 1092 | [Shortest Common Supersequence](topics/14-2d-dp/20-1092-shortest-common-supersequence/) | Hard | LCS table + reconstruction |  | ✅ |
| 11 | 0044 | [Wildcard Matching](topics/14-2d-dp/21-0044-wildcard-matching/) | Hard | Two-string DP with * |  | ✅ |
| 11 | 0010 | [Regular Expression Matching](topics/14-2d-dp/22-0010-regular-expression-matching/) | Hard | Two-string DP with star | NC150 | ✅ |
| 12 | 0174 | [Dungeon Game](topics/14-2d-dp/23-0174-dungeon-game/) | Hard | Grid DP from the bottom-right |  | ✅ |
| 13 | 0329 | [Longest Increasing Path in a Matrix](topics/14-2d-dp/24-0329-longest-increasing-path-in-a-matrix/) | Hard | DFS + memo | NC150 | ✅ |
| 13 | 2328 | [Number of Increasing Paths in a Grid](topics/14-2d-dp/25-2328-number-of-increasing-paths-in-a-grid/) | Hard | DFS + memo on a DAG |  | ✅ |
| 14 | 0123 | [Best Time to Buy and Sell Stock III](topics/14-2d-dp/26-0123-best-time-to-buy-and-sell-stock-iii/) | Hard | State machine DP (2 txns) | TI150 | ✅ |
| 14 | 0188 | [Best Time to Buy and Sell Stock IV](topics/14-2d-dp/27-0188-best-time-to-buy-and-sell-stock-iv/) | Hard | State machine DP (k txns) | TI150 | ✅ |
| 15 | 0312 | [Burst Balloons](topics/14-2d-dp/28-0312-burst-balloons/) | Hard | Interval DP (last to burst) | NC150 | ✅ |
| 15 | 1547 | [Minimum Cost to Cut a Stick](topics/14-2d-dp/29-1547-minimum-cost-to-cut-a-stick/) | Hard | Interval DP over cut positions |  | ✅ |
| 15 | 0664 | [Strange Printer](topics/14-2d-dp/30-0664-strange-printer/) | Hard | Interval DP, merge equal ends |  | ✅ |

## 15. Greedy

**15/15 done** · 0 Easy · 13 Medium · 2 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0122 | [Best Time to Buy and Sell Stock II](topics/15-greedy/01-0122-best-time-to-buy-and-sell-stock-ii/) | Medium | Sum positive deltas | TI150 | ✅ |
| 2 | 1899 | [Merge Triplets to Form Target Triplet](topics/15-greedy/02-1899-merge-triplets-to-form-target-triplet/) | Medium | Filter valid triplets | NC150 | ✅ |
| 3 | 0053 | [Maximum Subarray](topics/15-greedy/03-0053-maximum-subarray/) | Medium | Kadane | NC150, TI150 | ✅ |
| 4 | 0918 | [Maximum Sum Circular Subarray](topics/15-greedy/04-0918-maximum-sum-circular-subarray/) | Medium | Kadane on max & min | TI150 | ✅ |
| 5 | 0055 | [Jump Game](topics/15-greedy/05-0055-jump-game/) | Medium | Track farthest reach | NC150, TI150 | ✅ |
| 5 | 0045 | [Jump Game II](topics/15-greedy/06-0045-jump-game-ii/) | Medium | BFS-style level greedy | NC150, TI150 | ✅ |
| 6 | 1024 | [Video Stitching](topics/15-greedy/07-1024-video-stitching/) | Medium | Greedy farthest reach (jump game) |  | ✅ |
| 7 | 0763 | [Partition Labels](topics/15-greedy/08-0763-partition-labels/) | Medium | Last occurrence + window end | NC150 | ✅ |
| 8 | 0134 | [Gas Station](topics/15-greedy/09-0134-gas-station/) | Medium | Reset start on negative tank | NC150, TI150 | ✅ |
| 9 | 0846 | [Hand of Straights](topics/15-greedy/10-0846-hand-of-straights/) | Medium | Sorted counts, build from min | NC150 | ✅ |
| 9 | 1296 | [Divide Array in Sets of K Consecutive Numbers](topics/15-greedy/11-1296-divide-array-in-sets-of-k-consecutive-numbers/) | Medium | Sorted counts, build from min |  | ✅ |
| 10 | 0659 | [Split Array into Consecutive Subsequences](topics/15-greedy/12-0659-split-array-into-consecutive-subsequences/) | Medium | Greedy with count + "ends at" maps |  | ✅ |
| 11 | 0678 | [Valid Parenthesis String](topics/15-greedy/13-0678-valid-parenthesis-string/) | Medium | Track min/max open count | NC150 | ✅ |
| 12 | 0135 | [Candy](topics/15-greedy/14-0135-candy/) | Hard | Two passes L→R, R→L | TI150 | ✅ |
| 13 | 1326 | [Minimum Number of Taps to Open to Water a Garden](topics/15-greedy/15-1326-minimum-number-of-taps-to-open-to-water-a-garden/) | Hard | Intervals to jumps, greedy reach |  | ✅ |

## 16. Intervals

**14/14 done** · 2 Easy · 9 Medium · 3 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0228 | [Summary Ranges](topics/16-intervals/01-0228-summary-ranges/) | Easy | Linear scan of runs | TI150 | ✅ |
| 2 | 0252 | [Meeting Rooms](topics/16-intervals/02-0252-meeting-rooms/) | Easy | Sort + check overlap | NC150 | ✅ |
| 3 | 0056 | [Merge Intervals](topics/16-intervals/03-0056-merge-intervals/) | Medium | Sort by start + merge | NC150, TI150 | ✅ |
| 4 | 0057 | [Insert Interval](topics/16-intervals/04-0057-insert-interval/) | Medium | Merge on the fly | NC150, TI150 | ✅ |
| 5 | 0986 | [Interval List Intersections](topics/16-intervals/05-0986-interval-list-intersections/) | Medium | Two pointers over sorted lists |  | ✅ |
| 6 | 0435 | [Non-overlapping Intervals](topics/16-intervals/06-0435-non-overlapping-intervals/) | Medium | Sort by end, greedy | NC150 | ✅ |
| 6 | 0452 | [Minimum Number of Arrows to Burst Balloons](topics/16-intervals/07-0452-minimum-number-of-arrows-to-burst-balloons/) | Medium | Sort by end, greedy | TI150 | ✅ |
| 6 | 0646 | [Maximum Length of Pair Chain](topics/16-intervals/08-0646-maximum-length-of-pair-chain/) | Medium | Sort by end, greedy |  | ✅ |
| 7 | 0253 | [Meeting Rooms II](topics/16-intervals/09-0253-meeting-rooms-ii/) | Medium | Sorted starts/ends or min-heap | NC150 | ✅ |
| 8 | 1094 | [Car Pooling](topics/16-intervals/10-1094-car-pooling/) | Medium | Difference array / sweep |  | ✅ |
| 9 | 0729 | [My Calendar I](topics/16-intervals/11-0729-my-calendar-i/) | Medium | Ordered map, check neighbours |  | ✅ |
| 10 | 0352 | [Data Stream as Disjoint Intervals](topics/16-intervals/12-0352-data-stream-as-disjoint-intervals/) | Hard | Ordered map merge on insert |  | ✅ |
| 11 | 1851 | [Minimum Interval to Include Each Query](topics/16-intervals/13-1851-minimum-interval-to-include-each-query/) | Hard | Sort queries + min-heap | NC150 | ✅ |
| 12 | 0218 | [The Skyline Problem](topics/16-intervals/14-0218-the-skyline-problem/) | Hard | Sweep line + max-heap |  | ✅ |

## 17. Math & Geometry

**20/20 done** · 6 Easy · 13 Medium · 1 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0009 | [Palindrome Number](topics/17-math-geometry/01-0009-palindrome-number/) | Easy | Reverse half the number | TI150 | ✅ |
| 2 | 0066 | [Plus One](topics/17-math-geometry/02-0066-plus-one/) | Easy | Carry from the end | NC150, TI150 | ✅ |
| 2 | 0415 | [Add Strings](topics/17-math-geometry/03-0415-add-strings/) | Easy | Right-to-left carry |  | ✅ |
| 3 | 0168 | [Excel Sheet Column Title](topics/17-math-geometry/04-0168-excel-sheet-column-title/) | Easy | Base-26 with no zero digit |  | ✅ |
| 4 | 0202 | [Happy Number](topics/17-math-geometry/05-0202-happy-number/) | Easy | Cycle detection (fast/slow) | NC150, TI150 | ✅ |
| 5 | 0867 | [Transpose Matrix](topics/17-math-geometry/06-0867-transpose-matrix/) | Easy | Index swap into a new matrix |  | ✅ |
| 6 | 0048 | [Rotate Image](topics/17-math-geometry/07-0048-rotate-image/) | Medium | Transpose + reverse rows | NC150, TI150 | ✅ |
| 7 | 0054 | [Spiral Matrix](topics/17-math-geometry/08-0054-spiral-matrix/) | Medium | Shrinking boundaries | NC150, TI150 | ✅ |
| 7 | 0059 | [Spiral Matrix II](topics/17-math-geometry/09-0059-spiral-matrix-ii/) | Medium | Shrinking boundaries (write) |  | ✅ |
| 8 | 0073 | [Set Matrix Zeroes](topics/17-math-geometry/10-0073-set-matrix-zeroes/) | Medium | First row/col as markers | NC150, TI150 | ✅ |
| 8 | 0289 | [Game of Life](topics/17-math-geometry/11-0289-game-of-life/) | Medium | In-place state encoding | TI150 | ✅ |
| 9 | 0172 | [Factorial Trailing Zeroes](topics/17-math-geometry/12-0172-factorial-trailing-zeroes/) | Medium | Count factors of 5 | TI150 | ✅ |
| 10 | 0204 | [Count Primes](topics/17-math-geometry/13-0204-count-primes/) | Medium | Sieve of Eratosthenes |  | ✅ |
| 11 | 0050 | [Pow(x, n)](topics/17-math-geometry/14-0050-powx-n/) | Medium | Fast exponentiation | NC150, TI150 | ✅ |
| 12 | 0372 | [Super Pow](topics/17-math-geometry/15-0372-super-pow/) | Medium | Modular exponent digit by digit |  | ✅ |
| 13 | 0043 | [Multiply Strings](topics/17-math-geometry/16-0043-multiply-strings/) | Medium | Grade-school multiplication | NC150 | ✅ |
| 14 | 0029 | [Divide Two Integers](topics/17-math-geometry/17-0029-divide-two-integers/) | Medium | Doubling subtraction, overflow care |  | ✅ |
| 15 | 2013 | [Detect Squares](topics/17-math-geometry/18-2013-detect-squares/) | Medium | Point counts + diagonal | NC150 | ✅ |
| 15 | 0939 | [Minimum Area Rectangle](topics/17-math-geometry/19-0939-minimum-area-rectangle/) | Medium | Point set, fix the diagonal |  | ✅ |
| 16 | 0149 | [Max Points on a Line](topics/17-math-geometry/20-0149-max-points-on-a-line/) | Hard | Slope hashmap (gcd) | TI150 | ✅ |

## 18. Bit Manipulation

**14/14 done** · 8 Easy · 6 Medium · 0 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0136 | [Single Number](topics/18-bit-manipulation/01-0136-single-number/) | Easy | XOR | NC150, TI150 | ✅ |
| 1 | 0268 | [Missing Number](topics/18-bit-manipulation/02-0268-missing-number/) | Easy | XOR / sum formula | NC150 | ✅ |
| 2 | 0191 | [Number of 1 Bits](topics/18-bit-manipulation/03-0191-number-of-1-bits/) | Easy | n & (n-1) | NC150, TI150 | ✅ |
| 2 | 0231 | [Power of Two](topics/18-bit-manipulation/04-0231-power-of-two/) | Easy | n & (n - 1) == 0 |  | ✅ |
| 2 | 0461 | [Hamming Distance](topics/18-bit-manipulation/05-0461-hamming-distance/) | Easy | popcount(x ^ y) |  | ✅ |
| 3 | 0338 | [Counting Bits](topics/18-bit-manipulation/06-0338-counting-bits/) | Easy | DP on bits | NC150 | ✅ |
| 4 | 0190 | [Reverse Bits](topics/18-bit-manipulation/07-0190-reverse-bits/) | Easy | Shift and build | NC150, TI150 | ✅ |
| 5 | 0067 | [Add Binary](topics/18-bit-manipulation/08-0067-add-binary/) | Easy | Carry addition | TI150 | ✅ |
| 6 | 0007 | [Reverse Integer](topics/18-bit-manipulation/09-0007-reverse-integer/) | Medium | Digit pop with overflow check | NC150 | ✅ |
| 7 | 0371 | [Sum of Two Integers](topics/18-bit-manipulation/10-0371-sum-of-two-integers/) | Medium | XOR + carry | NC150 | ✅ |
| 8 | 0260 | [Single Number III](topics/18-bit-manipulation/11-0260-single-number-iii/) | Medium | XOR all, split by lowest set bit |  | ✅ |
| 9 | 0137 | [Single Number II](topics/18-bit-manipulation/12-0137-single-number-ii/) | Medium | Bit counting mod 3 | TI150 | ✅ |
| 10 | 0477 | [Total Hamming Distance](topics/18-bit-manipulation/13-0477-total-hamming-distance/) | Medium | Per-bit ones x zeros |  | ✅ |
| 11 | 0201 | [Bitwise AND of Numbers Range](topics/18-bit-manipulation/14-0201-bitwise-and-of-numbers-range/) | Medium | Common prefix | TI150 | ✅ |

## 19. Design

**6/6 done** · 1 Easy · 3 Medium · 2 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0706 | [Design HashMap](topics/19-design/01-0706-design-hashmap/) | Easy | Buckets with chaining |  | ✅ |
| 2 | 0622 | [Design Circular Queue](topics/19-design/02-0622-design-circular-queue/) | Medium | Array ring buffer |  | ✅ |
| 2 | 0362 | [Design Hit Counter](topics/19-design/03-0362-design-hit-counter/) | Medium | Queue / circular buckets |  | ✅ |
| 3 | 0348 | [Design Tic-Tac-Toe](topics/19-design/04-0348-design-tic-tac-toe/) | Medium | Row/col/diagonal counters |  | ✅ |
| 4 | 0716 | [Max Stack](topics/19-design/05-0716-max-stack/) | Hard | Two stacks / list + ordered map |  | ✅ |
| 5 | 0460 | [LFU Cache](topics/19-design/06-0460-lfu-cache/) | Hard | Key map + frequency lists |  | ✅ |

## 20. Advanced Data Structures

**5/5 done** · 0 Easy · 1 Medium · 4 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0307 | [Range Sum Query - Mutable](topics/20-advanced-data-structures/01-0307-range-sum-query-mutable/) | Medium | Fenwick tree / segment tree |  | ✅ |
| 2 | 0315 | [Count of Smaller Numbers After Self](topics/20-advanced-data-structures/02-0315-count-of-smaller-numbers-after-self/) | Hard | Fenwick over ranks / merge sort |  | ✅ |
| 2 | 0493 | [Reverse Pairs](topics/20-advanced-data-structures/03-0493-reverse-pairs/) | Hard | Merge sort count / Fenwick |  | ✅ |
| 3 | 0732 | [My Calendar III](topics/20-advanced-data-structures/04-0732-my-calendar-iii/) | Hard | Sweep with ordered map / segment tree |  | ✅ |
| 4 | 0715 | [Range Module](topics/20-advanced-data-structures/05-0715-range-module/) | Hard | Ordered map of disjoint intervals |  | ✅ |
