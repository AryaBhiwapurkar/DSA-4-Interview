# DSA-4-Interview

Personal DSA interview revision repo. Each problem has an interview-style README plus C++ and Python solutions (Go too for older problems). See [CLAUDE.md](CLAUDE.md) for conventions.

## Progress

| Topics | Problems | Easy | Medium | Hard | Done |
|-------:|---------:|-----:|-------:|-----:|-----:|
| 20 | 494 | 86 | 301 | 107 | 494 |

Includes all of NeetCode 150 and LeetCode Top Interview 150 (77 problems are in both), tagged NC150 / TI150 in the Lists column.

Cheatsheets: [patterns](cheatsheets/patterns.md) · [syntax](cheatsheets/syntax.md)

## Topics

| Topic | Problems | Easy | Medium | Hard | Done |
|-------|---------:|-----:|-------:|-----:|-----:|
| [01. Arrays & Hashing](topics/01-arrays-hashing/) | 50 | 15 | 31 | 4 | 50 |
| [02. Two Pointers](topics/02-two-pointers/) | 23 | 8 | 14 | 1 | 23 |
| [03. Sliding Window](topics/03-sliding-window/) | 21 | 2 | 12 | 7 | 21 |
| [04. Stack](topics/04-stack/) | 28 | 3 | 18 | 7 | 28 |
| [05. Binary Search](topics/05-binary-search/) | 28 | 6 | 14 | 8 | 28 |
| [06. Linked List](topics/06-linked-list/) | 29 | 8 | 19 | 2 | 29 |
| [07. Trees](topics/07-trees/) | 61 | 19 | 39 | 3 | 61 |
| [08. Tries](topics/08-tries/) | 8 | 0 | 5 | 3 | 8 |
| [09. Heap / Priority Queue](topics/09-heap-priority-queue/) | 23 | 2 | 12 | 9 | 23 |
| [10. Backtracking](topics/10-backtracking/) | 22 | 0 | 17 | 5 | 22 |
| [11. Graphs](topics/11-graphs/) | 40 | 1 | 29 | 10 | 40 |
| [12. Advanced Graphs](topics/12-advanced-graphs/) | 13 | 1 | 7 | 5 | 13 |
| [13. 1-D Dynamic Programming](topics/13-1d-dp/) | 24 | 2 | 16 | 6 | 24 |
| [14. 2-D Dynamic Programming](topics/14-2d-dp/) | 38 | 0 | 19 | 19 | 38 |
| [15. Greedy](topics/15-greedy/) | 15 | 0 | 13 | 2 | 15 |
| [16. Intervals](topics/16-intervals/) | 18 | 3 | 11 | 4 | 18 |
| [17. Math & Geometry](topics/17-math-geometry/) | 23 | 6 | 15 | 2 | 23 |
| [18. Bit Manipulation](topics/18-bit-manipulation/) | 14 | 8 | 6 | 0 | 14 |
| [19. Design](topics/19-design/) | 9 | 2 | 3 | 4 | 9 |
| [20. Advanced Data Structures](topics/20-advanced-data-structures/) | 7 | 0 | 1 | 6 | 7 |

Status: ✅ done · ⬜ not added yet. Each table is in learning order: Easy → Medium → Hard, and within each level from genuinely easier to harder; a step groups problems of about the same level. Each topic README says what every step teaches.

## 01. Arrays & Hashing

**50/50 done** · 15 Easy · 31 Medium · 4 Hard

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
| 11 | 0442 | [Find All Duplicates in an Array](topics/01-arrays-hashing/17-0442-find-all-duplicates-in-an-array/) | Medium | Index as hash (sign marking) |  | ✅ |
| 12 | 0049 | [Group Anagrams](topics/01-arrays-hashing/18-0049-group-anagrams/) | Medium | Hashmap with canonical key | NC150, TI150 | ✅ |
| 12 | 0249 | [Group Shifted Strings](topics/01-arrays-hashing/19-0249-group-shifted-strings/) | Medium | Canonical gap key |  | ✅ |
| 13 | 0791 | [Custom Sort String](topics/01-arrays-hashing/20-0791-custom-sort-string/) | Medium | Counting sort, custom order |  | ✅ |
| 13 | 0347 | [Top K Frequent Elements](topics/01-arrays-hashing/21-0347-top-k-frequent-elements/) | Medium | Bucket sort / heap | NC150 | ✅ |
| 13 | 0274 | [H-Index](topics/01-arrays-hashing/22-0274-h-index/) | Medium | Sort / counting | TI150 | ✅ |
| 14 | 0454 | [4Sum II](topics/01-arrays-hashing/23-0454-4sum-ii/) | Medium | Pair-sum hashmap (meet in the middle) |  | ✅ |
| 15 | 0036 | [Valid Sudoku](topics/01-arrays-hashing/24-0036-valid-sudoku/) | Medium | Hash sets per row/col/box | NC150, TI150 | ✅ |
| 15 | 0128 | [Longest Consecutive Sequence](topics/01-arrays-hashing/25-0128-longest-consecutive-sequence/) | Medium | Hash set, start-of-run | NC150, TI150 | ✅ |
| 16 | 0012 | [Integer to Roman](topics/01-arrays-hashing/26-0012-integer-to-roman/) | Medium | Greedy over value table | TI150 | ✅ |
| 16 | 0006 | [Zigzag Conversion](topics/01-arrays-hashing/27-0006-zigzag-conversion/) | Medium | Row simulation | TI150 | ✅ |
| 16 | 0151 | [Reverse Words in a String](topics/01-arrays-hashing/28-0151-reverse-words-in-a-string/) | Medium | Split + reverse | TI150 | ✅ |
| 16 | 0468 | [Validate IP Address](topics/01-arrays-hashing/29-0468-validate-ip-address/) | Medium | Split and validate parts |  | ✅ |
| 17 | 0189 | [Rotate Array](topics/01-arrays-hashing/30-0189-rotate-array/) | Medium | Reverse in place | TI150 | ✅ |
| 17 | 0031 | [Next Permutation](topics/01-arrays-hashing/31-0031-next-permutation/) | Medium | Pivot, swap, reverse suffix |  | ✅ |
| 17 | 0556 | [Next Greater Element III](topics/01-arrays-hashing/32-0556-next-greater-element-iii/) | Medium | Next permutation on digits |  | ✅ |
| 18 | 0238 | [Product of Array Except Self](topics/01-arrays-hashing/33-0238-product-of-array-except-self/) | Medium | Prefix & suffix products | NC150, TI150 | ✅ |
| 18 | 0304 | [Range Sum Query 2D - Immutable](topics/01-arrays-hashing/34-0304-range-sum-query-2d-immutable/) | Medium | 2-D prefix sums |  | ✅ |
| 19 | 0560 | [Subarray Sum Equals K](topics/01-arrays-hashing/35-0560-subarray-sum-equals-k/) | Medium | Prefix sum + count map |  | ✅ |
| 19 | 0974 | [Subarray Sums Divisible by K](topics/01-arrays-hashing/36-0974-subarray-sums-divisible-by-k/) | Medium | Prefix remainder counts |  | ✅ |
| 19 | 0523 | [Continuous Subarray Sum](topics/01-arrays-hashing/37-0523-continuous-subarray-sum/) | Medium | Prefix mod + first-index map |  | ✅ |
| 20 | 0525 | [Contiguous Array](topics/01-arrays-hashing/38-0525-contiguous-array/) | Medium | Prefix balance + first-index map |  | ✅ |
| 20 | 0325 | [Maximum Size Subarray Sum Equals k](topics/01-arrays-hashing/39-0325-maximum-size-subarray-sum-equals-k/) | Medium | Prefix sum + first-index map |  | ✅ |
| 21 | 0912 | [Sort an Array](topics/01-arrays-hashing/40-0912-sort-an-array/) | Medium | Merge sort / heap sort |  | ✅ |
| 22 | 0187 | [Repeated DNA Sequences](topics/01-arrays-hashing/41-0187-repeated-dna-sequences/) | Medium | Fixed window + set / 2-bit rolling |  | ✅ |
| 22 | 0271 | [Encode and Decode Strings](topics/01-arrays-hashing/42-0271-encode-and-decode-strings/) | Medium | Length-prefix encoding | NC150 | ✅ |
| 23 | 0229 | [Majority Element II](topics/01-arrays-hashing/43-0229-majority-element-ii/) | Medium | Boyer-Moore, two candidates |  | ✅ |
| 24 | 0380 | [Insert Delete GetRandom O(1)](topics/01-arrays-hashing/44-0380-insert-delete-getrandom-o1/) | Medium | Hashmap + array, swap-delete | TI150 | ✅ |
| 25 | 0418 | [Sentence Screen Fitting](topics/01-arrays-hashing/45-0418-sentence-screen-fitting/) | Medium | Joined-sentence pointer |  | ✅ |
| 26 | 0164 | [Maximum Gap](topics/01-arrays-hashing/46-0164-maximum-gap/) | Medium | Pigeonhole buckets |  | ✅ |
| 27 | 0041 | [First Missing Positive](topics/01-arrays-hashing/47-0041-first-missing-positive/) | Hard | Cyclic placement (index as hash) |  | ✅ |
| 28 | 0214 | [Shortest Palindrome](topics/01-arrays-hashing/48-0214-shortest-palindrome/) | Hard | KMP on s + # + reverse(s) |  | ✅ |
| 29 | 0273 | [Integer to English Words](topics/01-arrays-hashing/49-0273-integer-to-english-words/) | Hard | Chunk by thousands + word tables |  | ✅ |
| 30 | 0068 | [Text Justification](topics/01-arrays-hashing/50-0068-text-justification/) | Hard | Greedy line packing | TI150 | ✅ |

## 02. Two Pointers

**23/23 done** · 8 Easy · 14 Medium · 1 Hard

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
| 5 | 0633 | [Sum of Square Numbers](topics/02-two-pointers/10-0633-sum-of-square-numbers/) | Medium | Converging pointers over 0..√c |  | ✅ |
| 6 | 0080 | [Remove Duplicates from Sorted Array II](topics/02-two-pointers/11-0080-remove-duplicates-from-sorted-array-ii/) | Medium | Read/write, compare k back | TI150 | ✅ |
| 6 | 0075 | [Sort Colors](topics/02-two-pointers/12-0075-sort-colors/) | Medium | Dutch national flag |  | ✅ |
| 7 | 0360 | [Sort Transformed Array](topics/02-two-pointers/13-0360-sort-transformed-array/) | Medium | Parabola ends, merge inward |  | ✅ |
| 8 | 0011 | [Container With Most Water](topics/02-two-pointers/14-0011-container-with-most-water/) | Medium | Converging, move shorter side | NC150, TI150 | ✅ |
| 9 | 0161 | [One Edit Distance](topics/02-two-pointers/15-0161-one-edit-distance/) | Medium | First mismatch, then compare the rest |  | ✅ |
| 10 | 0524 | [Longest Word in Dictionary through Deleting](topics/02-two-pointers/16-0524-longest-word-in-dictionary-through-deleting/) | Medium | Subsequence check per word |  | ✅ |
| 10 | 1055 | [Shortest Way to Form String](topics/02-two-pointers/17-1055-shortest-way-to-form-string/) | Medium | Greedy passes over source |  | ✅ |
| 11 | 0015 | [3Sum](topics/02-two-pointers/18-0015-3sum/) | Medium | Sort + fix one + two pointers | NC150, TI150 | ✅ |
| 11 | 0016 | [3Sum Closest](topics/02-two-pointers/19-0016-3sum-closest/) | Medium | Sort + fix one + two pointers |  | ✅ |
| 11 | 0259 | [3Sum Smaller](topics/02-two-pointers/20-0259-3sum-smaller/) | Medium | Sort + fix one, count a range |  | ✅ |
| 12 | 0018 | [4Sum](topics/02-two-pointers/21-0018-4sum/) | Medium | Sort + fix two + two pointers |  | ✅ |
| 13 | 0792 | [Number of Matching Subsequences](topics/02-two-pointers/22-0792-number-of-matching-subsequences/) | Medium | Waiting buckets per next char |  | ✅ |
| 14 | 0042 | [Trapping Rain Water](topics/02-two-pointers/23-0042-trapping-rain-water/) | Hard | Two pointers with running max | NC150, TI150 | ✅ |

## 03. Sliding Window

**21/21 done** · 2 Easy · 12 Medium · 7 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0121 | [Best Time to Buy and Sell Stock](topics/03-sliding-window/01-0121-best-time-to-buy-and-sell-stock/) | Easy | Running min | NC150, TI150 | ✅ |
| 2 | 0219 | [Contains Duplicate II](topics/03-sliding-window/02-0219-contains-duplicate-ii/) | Easy | Fixed window + set | TI150 | ✅ |
| 3 | 0003 | [Longest Substring Without Repeating Characters](topics/03-sliding-window/03-0003-longest-substring-without-repeating-characters/) | Medium | Variable window + last-seen map | NC150, TI150 | ✅ |
| 4 | 0209 | [Minimum Size Subarray Sum](topics/03-sliding-window/04-0209-minimum-size-subarray-sum/) | Medium | Variable window, shrink while valid | TI150 | ✅ |
| 4 | 0713 | [Subarray Product Less Than K](topics/03-sliding-window/05-0713-subarray-product-less-than-k/) | Medium | Window, count ending at r |  | ✅ |
| 5 | 1493 | [Longest Subarray of 1's After Deleting One Element](topics/03-sliding-window/06-1493-longest-subarray-of-1s-after-deleting-one-element/) | Medium | Window with ≤ 1 zero, length − 1 |  | ✅ |
| 5 | 1004 | [Max Consecutive Ones III](topics/03-sliding-window/07-1004-max-consecutive-ones-iii/) | Medium | Window with at most k zeros |  | ✅ |
| 5 | 0424 | [Longest Repeating Character Replacement](topics/03-sliding-window/08-0424-longest-repeating-character-replacement/) | Medium | Variable window + max freq | NC150 | ✅ |
| 6 | 0904 | [Fruit Into Baskets](topics/03-sliding-window/09-0904-fruit-into-baskets/) | Medium | Window, at most 2 distinct |  | ✅ |
| 6 | 0340 | [Longest Substring with At Most K Distinct Characters](topics/03-sliding-window/10-0340-longest-substring-with-at-most-k-distinct-characters/) | Medium | Window + char counts |  | ✅ |
| 7 | 0567 | [Permutation in String](topics/03-sliding-window/11-0567-permutation-in-string/) | Medium | Fixed window + counts | NC150 | ✅ |
| 7 | 0438 | [Find All Anagrams in a String](topics/03-sliding-window/12-0438-find-all-anagrams-in-a-string/) | Medium | Fixed window + count match |  | ✅ |
| 8 | 0930 | [Binary Subarrays With Sum](topics/03-sliding-window/13-0930-binary-subarrays-with-sum/) | Medium | atMost(goal) − atMost(goal − 1) |  | ✅ |
| 8 | 1248 | [Count Number of Nice Subarrays](topics/03-sliding-window/14-1248-count-number-of-nice-subarrays/) | Medium | atMost(k) − atMost(k − 1) on parity |  | ✅ |
| 9 | 0076 | [Minimum Window Substring](topics/03-sliding-window/15-0076-minimum-window-substring/) | Hard | Variable window + need/have | NC150, TI150 | ✅ |
| 9 | 0727 | [Minimum Window Subsequence](topics/03-sliding-window/16-0727-minimum-window-subsequence/) | Hard | Forward scan + backward shrink |  | ✅ |
| 10 | 0030 | [Substring with Concatenation of All Words](topics/03-sliding-window/17-0030-substring-with-concatenation-of-all-words/) | Hard | Fixed window per offset + counts | TI150 | ✅ |
| 11 | 0992 | [Subarrays with K Different Integers](topics/03-sliding-window/18-0992-subarrays-with-k-different-integers/) | Hard | atMost(k) - atMost(k-1) |  | ✅ |
| 12 | 0239 | [Sliding Window Maximum](topics/03-sliding-window/19-0239-sliding-window-maximum/) | Hard | Monotonic deque | NC150 | ✅ |
| 12 | 0862 | [Shortest Subarray with Sum at Least K](topics/03-sliding-window/20-0862-shortest-subarray-with-sum-at-least-k/) | Hard | Prefix sums + monotonic deque |  | ✅ |
| 13 | 0220 | [Contains Duplicate III](topics/03-sliding-window/21-0220-contains-duplicate-iii/) | Hard | Window + buckets / ordered set |  | ✅ |

## 04. Stack

**28/28 done** · 3 Easy · 18 Medium · 7 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0020 | [Valid Parentheses](topics/04-stack/01-0020-valid-parentheses/) | Easy | Stack matching | NC150, TI150 | ✅ |
| 2 | 0232 | [Implement Queue using Stacks](topics/04-stack/02-0232-implement-queue-using-stacks/) | Easy | Inbox/outbox stacks, amortized O(1) |  | ✅ |
| 3 | 0496 | [Next Greater Element I](topics/04-stack/03-0496-next-greater-element-i/) | Easy | Monotonic stack + map |  | ✅ |
| 4 | 0921 | [Minimum Add to Make Parentheses Valid](topics/04-stack/04-0921-minimum-add-to-make-parentheses-valid/) | Medium | Balance counter |  | ✅ |
| 4 | 1541 | [Minimum Insertions to Balance a Parentheses String](topics/04-stack/05-1541-minimum-insertions-to-balance-a-parentheses-string/) | Medium | Owed-')' counter, odd-need fix |  | ✅ |
| 4 | 1249 | [Minimum Remove to Make Valid Parentheses](topics/04-stack/06-1249-minimum-remove-to-make-valid-parentheses/) | Medium | Stack of unmatched indices |  | ✅ |
| 5 | 0155 | [Min Stack](topics/04-stack/07-0155-min-stack/) | Medium | Stack of (val, min) | NC150, TI150 | ✅ |
| 5 | 0150 | [Evaluate Reverse Polish Notation](topics/04-stack/08-0150-evaluate-reverse-polish-notation/) | Medium | Operand stack | NC150, TI150 | ✅ |
| 6 | 0071 | [Simplify Path](topics/04-stack/09-0071-simplify-path/) | Medium | Stack of directory names | TI150 | ✅ |
| 7 | 0341 | [Flatten Nested List Iterator](topics/04-stack/10-0341-flatten-nested-list-iterator/) | Medium | Lazy stack of (list, index) |  | ✅ |
| 8 | 0739 | [Daily Temperatures](topics/04-stack/11-0739-daily-temperatures/) | Medium | Monotonic decreasing stack | NC150 | ✅ |
| 8 | 0503 | [Next Greater Element II](topics/04-stack/12-0503-next-greater-element-ii/) | Medium | Monotonic stack, two passes (circular) |  | ✅ |
| 8 | 0901 | [Online Stock Span](topics/04-stack/13-0901-online-stock-span/) | Medium | Monotonic stack with spans |  | ✅ |
| 9 | 0402 | [Remove K Digits](topics/04-stack/14-0402-remove-k-digits/) | Medium | Monotonic increasing stack |  | ✅ |
| 9 | 1673 | [Find the Most Competitive Subsequence](topics/04-stack/15-1673-find-the-most-competitive-subsequence/) | Medium | Monotonic stack + keep-k guard |  | ✅ |
| 9 | 0316 | [Remove Duplicate Letters](topics/04-stack/16-0316-remove-duplicate-letters/) | Medium | Monotonic stack + last occurrence |  | ✅ |
| 10 | 0853 | [Car Fleet](topics/04-stack/17-0853-car-fleet/) | Medium | Sort by position + stack of arrival times | NC150 | ✅ |
| 11 | 0022 | [Generate Parentheses](topics/04-stack/18-0022-generate-parentheses/) | Medium | Backtracking on open/close counts | NC150, TI150 | ✅ |
| 12 | 0227 | [Basic Calculator II](topics/04-stack/19-0227-basic-calculator-ii/) | Medium | Stack of terms, apply * / immediately |  | ✅ |
| 13 | 0907 | [Sum of Subarray Minimums](topics/04-stack/20-0907-sum-of-subarray-minimums/) | Medium | Monotonic stack, contribution counting |  | ✅ |
| 13 | 2104 | [Sum of Subarray Ranges](topics/04-stack/21-2104-sum-of-subarray-ranges/) | Medium | Contribution: sum of max − sum of min |  | ✅ |
| 14 | 0032 | [Longest Valid Parentheses](topics/04-stack/22-0032-longest-valid-parentheses/) | Hard | Stack of indices / two counters |  | ✅ |
| 15 | 0084 | [Largest Rectangle in Histogram](topics/04-stack/23-0084-largest-rectangle-in-histogram/) | Hard | Monotonic increasing stack | NC150 | ✅ |
| 16 | 0085 | [Maximal Rectangle](topics/04-stack/24-0085-maximal-rectangle/) | Hard | Histogram per row + largest rectangle |  | ✅ |
| 17 | 0321 | [Create Maximum Number](topics/04-stack/25-0321-create-maximum-number/) | Hard | Split k, max subsequence per array, suffix merge |  | ✅ |
| 18 | 0224 | [Basic Calculator](topics/04-stack/26-0224-basic-calculator/) | Hard | Stack for sign/paren context | TI150 | ✅ |
| 18 | 0772 | [Basic Calculator III](topics/04-stack/27-0772-basic-calculator-iii/) | Hard | Recursive descent / stack per paren |  | ✅ |
| 19 | 0770 | [Basic Calculator IV](topics/04-stack/28-0770-basic-calculator-iv/) | Hard | Two-stack evaluator with polynomial values |  | ✅ |

## 05. Binary Search

**28/28 done** · 6 Easy · 14 Medium · 8 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0704 | [Binary Search](topics/05-binary-search/01-0704-binary-search/) | Easy | Classic binary search | NC150 | ✅ |
| 2 | 0035 | [Search Insert Position](topics/05-binary-search/02-0035-search-insert-position/) | Easy | Lower bound | TI150 | ✅ |
| 2 | 0278 | [First Bad Version](topics/05-binary-search/03-0278-first-bad-version/) | Easy | Binary search for first true |  | ✅ |
| 3 | 0069 | [Sqrt(x)](topics/05-binary-search/04-0069-sqrtx/) | Easy | Binary search on answer | TI150 | ✅ |
| 3 | 0367 | [Valid Perfect Square](topics/05-binary-search/05-0367-valid-perfect-square/) | Easy | Binary search on answer |  | ✅ |
| 4 | 1351 | [Count Negative Numbers in a Sorted Matrix](topics/05-binary-search/06-1351-count-negative-numbers-in-a-sorted-matrix/) | Easy | Staircase walk / per-row lower bound |  | ✅ |
| 5 | 0034 | [Find First and Last Position of Element in Sorted Array](topics/05-binary-search/07-0034-find-first-and-last-position-of-element-in-sorted-array/) | Medium | Lower & upper bound | TI150 | ✅ |
| 5 | 0074 | [Search a 2D Matrix](topics/05-binary-search/08-0074-search-a-2d-matrix/) | Medium | Treat as flat sorted array | NC150, TI150 | ✅ |
| 6 | 0702 | [Search in a Sorted Array of Unknown Size](topics/05-binary-search/09-0702-search-in-a-sorted-array-of-unknown-size/) | Medium | Exponential search + binary search |  | ✅ |
| 6 | 0981 | [Time Based Key-Value Store](topics/05-binary-search/10-0981-time-based-key-value-store/) | Medium | Hashmap + binary search on time | NC150 | ✅ |
| 7 | 0852 | [Peak Index in a Mountain Array](topics/05-binary-search/11-0852-peak-index-in-a-mountain-array/) | Medium | Binary search on slope |  | ✅ |
| 7 | 0162 | [Find Peak Element](topics/05-binary-search/12-0162-find-peak-element/) | Medium | Binary search on slope | TI150 | ✅ |
| 8 | 0153 | [Find Minimum in Rotated Sorted Array](topics/05-binary-search/13-0153-find-minimum-in-rotated-sorted-array/) | Medium | Compare mid with right | NC150, TI150 | ✅ |
| 8 | 0033 | [Search in Rotated Sorted Array](topics/05-binary-search/14-0033-search-in-rotated-sorted-array/) | Medium | Find the sorted half | NC150, TI150 | ✅ |
| 8 | 0081 | [Search in Rotated Sorted Array II](topics/05-binary-search/15-0081-search-in-rotated-sorted-array-ii/) | Medium | Rotated binary search with duplicates |  | ✅ |
| 9 | 0240 | [Search a 2D Matrix II](topics/05-binary-search/16-0240-search-a-2d-matrix-ii/) | Medium | Staircase search from a corner |  | ✅ |
| 9 | 0275 | [H-Index II](topics/05-binary-search/17-0275-h-index-ii/) | Medium | Binary search on sorted citations |  | ✅ |
| 10 | 0875 | [Koko Eating Bananas](topics/05-binary-search/18-0875-koko-eating-bananas/) | Medium | Binary search on answer | NC150 | ✅ |
| 10 | 1283 | [Find the Smallest Divisor Given a Threshold](topics/05-binary-search/19-1283-find-the-smallest-divisor-given-a-threshold/) | Medium | Binary search on answer |  | ✅ |
| 10 | 1011 | [Capacity To Ship Packages Within D Days](topics/05-binary-search/20-1011-capacity-to-ship-packages-within-d-days/) | Medium | Binary search on answer + greedy check |  | ✅ |
| 11 | 1095 | [Find in Mountain Array](topics/05-binary-search/21-1095-find-in-mountain-array/) | Hard | Peak by slope, then search each side |  | ✅ |
| 12 | 0154 | [Find Minimum in Rotated Sorted Array II](topics/05-binary-search/22-0154-find-minimum-in-rotated-sorted-array-ii/) | Hard | Rotated min with duplicates (hi--) |  | ✅ |
| 13 | 0410 | [Split Array Largest Sum](topics/05-binary-search/23-0410-split-array-largest-sum/) | Hard | Binary search on answer + greedy check |  | ✅ |
| 13 | 1231 | [Divide Chocolate](topics/05-binary-search/24-1231-divide-chocolate/) | Hard | Maximise the minimum: answer search + greedy |  | ✅ |
| 14 | 0668 | [Kth Smallest Number in Multiplication Table](topics/05-binary-search/25-0668-kth-smallest-number-in-multiplication-table/) | Hard | Binary search on value + row counts |  | ✅ |
| 14 | 0719 | [Find K-th Smallest Pair Distance](topics/05-binary-search/26-0719-find-k-th-smallest-pair-distance/) | Hard | Binary search on answer + two pointers |  | ✅ |
| 15 | 1044 | [Longest Duplicate Substring](topics/05-binary-search/27-1044-longest-duplicate-substring/) | Hard | Binary search on length + rolling hash |  | ✅ |
| 16 | 0004 | [Median of Two Sorted Arrays](topics/05-binary-search/28-0004-median-of-two-sorted-arrays/) | Hard | Binary search on partition | NC150, TI150 | ✅ |

## 06. Linked List

**29/29 done** · 8 Easy · 19 Medium · 2 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0206 | [Reverse Linked List](topics/06-linked-list/01-0206-reverse-linked-list/) | Easy | Iterative reversal | NC150 | ✅ |
| 1 | 0083 | [Remove Duplicates from Sorted List](topics/06-linked-list/02-0083-remove-duplicates-from-sorted-list/) | Easy | Skip equal next nodes |  | ✅ |
| 2 | 0021 | [Merge Two Sorted Lists](topics/06-linked-list/03-0021-merge-two-sorted-lists/) | Easy | Dummy head merge | NC150, TI150 | ✅ |
| 2 | 0203 | [Remove Linked List Elements](topics/06-linked-list/04-0203-remove-linked-list-elements/) | Easy | Dummy head + predecessor |  | ✅ |
| 3 | 0876 | [Middle of the Linked List](topics/06-linked-list/05-0876-middle-of-the-linked-list/) | Easy | Slow/fast pointers |  | ✅ |
| 3 | 0141 | [Linked List Cycle](topics/06-linked-list/06-0141-linked-list-cycle/) | Easy | Floyd fast/slow | NC150, TI150 | ✅ |
| 4 | 0160 | [Intersection of Two Linked Lists](topics/06-linked-list/07-0160-intersection-of-two-linked-lists/) | Easy | Two pointers switch heads |  | ✅ |
| 5 | 0234 | [Palindrome Linked List](topics/06-linked-list/08-0234-palindrome-linked-list/) | Easy | Find middle, reverse second half |  | ✅ |
| 6 | 0019 | [Remove Nth Node From End of List](topics/06-linked-list/09-0019-remove-nth-node-from-end-of-list/) | Medium | Fast/slow with n gap | NC150, TI150 | ✅ |
| 6 | 1721 | [Swapping Nodes in a Linked List](topics/06-linked-list/10-1721-swapping-nodes-in-a-linked-list/) | Medium | Gap pointers, k-th from end |  | ✅ |
| 6 | 0082 | [Remove Duplicates from Sorted List II](topics/06-linked-list/11-0082-remove-duplicates-from-sorted-list-ii/) | Medium | Dummy + skip duplicate runs | TI150 | ✅ |
| 7 | 0002 | [Add Two Numbers](topics/06-linked-list/12-0002-add-two-numbers/) | Medium | Digit-wise add with carry | NC150, TI150 | ✅ |
| 7 | 0445 | [Add Two Numbers II](topics/06-linked-list/13-0445-add-two-numbers-ii/) | Medium | Stacks / reverse, add with carry |  | ✅ |
| 8 | 0725 | [Split Linked List in Parts](topics/06-linked-list/14-0725-split-linked-list-in-parts/) | Medium | Count, then cut n/k sizes |  | ✅ |
| 8 | 0328 | [Odd Even Linked List](topics/06-linked-list/15-0328-odd-even-linked-list/) | Medium | Two chains, then join |  | ✅ |
| 8 | 0086 | [Partition List](topics/06-linked-list/16-0086-partition-list/) | Medium | Two dummy lists | TI150 | ✅ |
| 9 | 0024 | [Swap Nodes in Pairs](topics/06-linked-list/17-0024-swap-nodes-in-pairs/) | Medium | Dummy node + pointer rewiring |  | ✅ |
| 9 | 0092 | [Reverse Linked List II](topics/06-linked-list/18-0092-reverse-linked-list-ii/) | Medium | Sublist reversal | TI150 | ✅ |
| 9 | 0061 | [Rotate List](topics/06-linked-list/19-0061-rotate-list/) | Medium | Close ring, cut at n-k | TI150 | ✅ |
| 10 | 0142 | [Linked List Cycle II](topics/06-linked-list/20-0142-linked-list-cycle-ii/) | Medium | Floyd, then reset one pointer |  | ✅ |
| 10 | 0287 | [Find the Duplicate Number](topics/06-linked-list/21-0287-find-the-duplicate-number/) | Medium | Floyd cycle on indices | NC150 | ✅ |
| 11 | 0143 | [Reorder List](topics/06-linked-list/22-0143-reorder-list/) | Medium | Find mid + reverse + merge | NC150 | ✅ |
| 12 | 0147 | [Insertion Sort List](topics/06-linked-list/23-0147-insertion-sort-list/) | Medium | Dummy head + insertion |  | ✅ |
| 12 | 0148 | [Sort List](topics/06-linked-list/24-0148-sort-list/) | Medium | Merge sort on list | TI150 | ✅ |
| 13 | 0138 | [Copy List with Random Pointer](topics/06-linked-list/25-0138-copy-list-with-random-pointer/) | Medium | Hashmap old→new / interleave | NC150, TI150 | ✅ |
| 13 | 0430 | [Flatten a Multilevel Doubly Linked List](topics/06-linked-list/26-0430-flatten-a-multilevel-doubly-linked-list/) | Medium | DFS / stack splice |  | ✅ |
| 14 | 0146 | [LRU Cache](topics/06-linked-list/27-0146-lru-cache/) | Medium | Hashmap + doubly linked list | NC150, TI150 | ✅ |
| 15 | 0023 | [Merge k Sorted Lists](topics/06-linked-list/28-0023-merge-k-sorted-lists/) | Hard | Min-heap / divide & conquer | NC150, TI150 | ✅ |
| 16 | 0025 | [Reverse Nodes in k-Group](topics/06-linked-list/29-0025-reverse-nodes-in-k-group/) | Hard | Group reversal with dummy | NC150, TI150 | ✅ |

## 07. Trees

**61/61 done** · 19 Easy · 39 Medium · 3 Hard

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
| 7 | 0094 | [Binary Tree Inorder Traversal](topics/07-trees/14-0094-binary-tree-inorder-traversal/) | Easy | Inorder: recursion, stack, Morris |  | ✅ |
| 8 | 0530 | [Minimum Absolute Difference in BST](topics/07-trees/15-0530-minimum-absolute-difference-in-bst/) | Easy | Inorder, track prev | TI150 | ✅ |
| 8 | 0783 | [Minimum Distance Between BST Nodes](topics/07-trees/16-0783-minimum-distance-between-bst-nodes/) | Easy | Inorder, adjacent difference |  | ✅ |
| 8 | 0897 | [Increasing Order Search Tree](topics/07-trees/17-0897-increasing-order-search-tree/) | Easy | Inorder relink |  | ✅ |
| 9 | 0653 | [Two Sum IV - Input is a BST](topics/07-trees/18-0653-two-sum-iv-input-is-a-bst/) | Easy | DFS + hash set / inorder + two pointers |  | ✅ |
| 10 | 0222 | [Count Complete Tree Nodes](topics/07-trees/19-0222-count-complete-tree-nodes/) | Easy | Compare left/right heights | TI150 | ✅ |
| 11 | 0102 | [Binary Tree Level Order Traversal](topics/07-trees/20-0102-binary-tree-level-order-traversal/) | Medium | BFS by level | NC150, TI150 | ✅ |
| 11 | 0199 | [Binary Tree Right Side View](topics/07-trees/21-0199-binary-tree-right-side-view/) | Medium | BFS, last per level | NC150, TI150 | ✅ |
| 11 | 0515 | [Find Largest Value in Each Tree Row](topics/07-trees/22-0515-find-largest-value-in-each-tree-row/) | Medium | BFS level max |  | ✅ |
| 11 | 0107 | [Binary Tree Level Order Traversal II](topics/07-trees/23-0107-binary-tree-level-order-traversal-ii/) | Medium | BFS, reverse levels |  | ✅ |
| 12 | 0103 | [Binary Tree Zigzag Level Order Traversal](topics/07-trees/24-0103-binary-tree-zigzag-level-order-traversal/) | Medium | BFS, alternate direction | TI150 | ✅ |
| 12 | 0116 | [Populating Next Right Pointers in Each Node](topics/07-trees/25-0116-populating-next-right-pointers-in-each-node/) | Medium | Level links using next pointers |  | ✅ |
| 12 | 0117 | [Populating Next Right Pointers in Each Node II](topics/07-trees/26-0117-populating-next-right-pointers-in-each-node-ii/) | Medium | Level linking with dummy | TI150 | ✅ |
| 13 | 0958 | [Check Completeness of a Binary Tree](topics/07-trees/27-0958-check-completeness-of-a-binary-tree/) | Medium | BFS, no node after a gap |  | ✅ |
| 13 | 0662 | [Maximum Width of Binary Tree](topics/07-trees/28-0662-maximum-width-of-binary-tree/) | Medium | BFS with position indices |  | ✅ |
| 14 | 0314 | [Binary Tree Vertical Order Traversal](topics/07-trees/29-0314-binary-tree-vertical-order-traversal/) | Medium | BFS with column index |  | ✅ |
| 15 | 1448 | [Count Good Nodes in Binary Tree](topics/07-trees/30-1448-count-good-nodes-in-binary-tree/) | Medium | DFS with path max | NC150 | ✅ |
| 15 | 0129 | [Sum Root to Leaf Numbers](topics/07-trees/31-0129-sum-root-to-leaf-numbers/) | Medium | DFS carrying the number | TI150 | ✅ |
| 15 | 0113 | [Path Sum II](topics/07-trees/32-0113-path-sum-ii/) | Medium | DFS with path backtracking |  | ✅ |
| 16 | 0298 | [Binary Tree Longest Consecutive Sequence](topics/07-trees/33-0298-binary-tree-longest-consecutive-sequence/) | Medium | DFS carrying run length |  | ✅ |
| 16 | 0437 | [Path Sum III](topics/07-trees/34-0437-path-sum-iii/) | Medium | Prefix sums on root paths |  | ✅ |
| 17 | 0098 | [Validate Binary Search Tree](topics/07-trees/35-0098-validate-binary-search-tree/) | Medium | DFS with bounds | NC150, TI150 | ✅ |
| 17 | 0230 | [Kth Smallest Element in a BST](topics/07-trees/36-0230-kth-smallest-element-in-a-bst/) | Medium | Inorder traversal | NC150, TI150 | ✅ |
| 17 | 0173 | [Binary Search Tree Iterator](topics/07-trees/37-0173-binary-search-tree-iterator/) | Medium | Controlled inorder with stack | TI150 | ✅ |
| 17 | 0099 | [Recover Binary Search Tree](topics/07-trees/38-0099-recover-binary-search-tree/) | Medium | Inorder with prev, find the swapped pair |  | ✅ |
| 18 | 0701 | [Insert into a Binary Search Tree](topics/07-trees/39-0701-insert-into-a-binary-search-tree/) | Medium | BST descent, attach at null child |  | ✅ |
| 18 | 1008 | [Construct Binary Search Tree from Preorder Traversal](topics/07-trees/40-1008-construct-binary-search-tree-from-preorder-traversal/) | Medium | Preorder + upper bound, shared index |  | ✅ |
| 19 | 0235 | [Lowest Common Ancestor of a Binary Search Tree](topics/07-trees/41-0235-lowest-common-ancestor-of-a-binary-search-tree/) | Medium | BST split point | NC150 | ✅ |
| 19 | 0450 | [Delete Node in a BST](topics/07-trees/42-0450-delete-node-in-a-bst/) | Medium | BST delete with successor |  | ✅ |
| 19 | 0449 | [Serialize and Deserialize BST](topics/07-trees/43-0449-serialize-and-deserialize-bst/) | Medium | Preorder + bounds |  | ✅ |
| 20 | 0236 | [Lowest Common Ancestor of a Binary Tree](topics/07-trees/44-0236-lowest-common-ancestor-of-a-binary-tree/) | Medium | Postorder DFS | TI150 | ✅ |
| 20 | 1650 | [Lowest Common Ancestor of a Binary Tree III](topics/07-trees/45-1650-lowest-common-ancestor-of-a-binary-tree-iii/) | Medium | Parent pointers, two-pointer switch |  | ✅ |
| 20 | 1123 | [Lowest Common Ancestor of Deepest Leaves](topics/07-trees/46-1123-lowest-common-ancestor-of-deepest-leaves/) | Medium | Post-order (depth, node) |  | ✅ |
| 20 | 0865 | [Smallest Subtree with all the Deepest Nodes](topics/07-trees/47-0865-smallest-subtree-with-all-the-deepest-nodes/) | Medium | Postorder returning (height, node) |  | ✅ |
| 21 | 0687 | [Longest Univalue Path](topics/07-trees/48-0687-longest-univalue-path/) | Medium | Post-order arm lengths |  | ✅ |
| 21 | 0549 | [Binary Tree Longest Consecutive Sequence II](topics/07-trees/49-0549-binary-tree-longest-consecutive-sequence-ii/) | Medium | Postorder returning (inc, dec) |  | ✅ |
| 22 | 0863 | [All Nodes Distance K in Binary Tree](topics/07-trees/50-0863-all-nodes-distance-k-in-binary-tree/) | Medium | Parent map + BFS |  | ✅ |
| 23 | 0105 | [Construct Binary Tree from Preorder and Inorder Traversal](topics/07-trees/51-0105-construct-binary-tree-from-preorder-and-inorder-traversal/) | Medium | Recursion + inorder index map | NC150, TI150 | ✅ |
| 23 | 0106 | [Construct Binary Tree from Inorder and Postorder Traversal](topics/07-trees/52-0106-construct-binary-tree-from-inorder-and-postorder-traversal/) | Medium | Recursion + inorder index map | TI150 | ✅ |
| 23 | 0889 | [Construct Binary Tree from Preorder and Postorder Traversal](topics/07-trees/53-0889-construct-binary-tree-from-preorder-and-postorder-traversal/) | Medium | Recursive split by root's left child |  | ✅ |
| 24 | 1382 | [Balance a Binary Search Tree](topics/07-trees/54-1382-balance-a-binary-search-tree/) | Medium | Inorder to array, rebuild |  | ✅ |
| 24 | 0109 | [Convert Sorted List to Binary Search Tree](topics/07-trees/55-0109-convert-sorted-list-to-binary-search-tree/) | Medium | Inorder simulation / middle split |  | ✅ |
| 25 | 0114 | [Flatten Binary Tree to Linked List](topics/07-trees/56-0114-flatten-binary-tree-to-linked-list/) | Medium | Reverse preorder / Morris | TI150 | ✅ |
| 26 | 0427 | [Construct Quad Tree](topics/07-trees/57-0427-construct-quad-tree/) | Medium | Divide & conquer on grid | TI150 | ✅ |
| 27 | 0652 | [Find Duplicate Subtrees](topics/07-trees/58-0652-find-duplicate-subtrees/) | Medium | Subtree serialization + map |  | ✅ |
| 28 | 0124 | [Binary Tree Maximum Path Sum](topics/07-trees/59-0124-binary-tree-maximum-path-sum/) | Hard | DFS gain, update global | NC150, TI150 | ✅ |
| 29 | 0297 | [Serialize and Deserialize Binary Tree](topics/07-trees/60-0297-serialize-and-deserialize-binary-tree/) | Hard | Preorder with null markers | NC150 | ✅ |
| 30 | 0987 | [Vertical Order Traversal of a Binary Tree](topics/07-trees/61-0987-vertical-order-traversal-of-a-binary-tree/) | Hard | DFS with (col, row, val) sort |  | ✅ |

## 08. Tries

**8/8 done** · 0 Easy · 5 Medium · 3 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0208 | [Implement Trie (Prefix Tree)](topics/08-tries/01-0208-implement-trie-prefix-tree/) | Medium | Trie | NC150, TI150 | ✅ |
| 2 | 0648 | [Replace Words](topics/08-tries/02-0648-replace-words/) | Medium | Trie of roots, shortest prefix |  | ✅ |
| 2 | 1268 | [Search Suggestions System](topics/08-tries/03-1268-search-suggestions-system/) | Medium | Trie / sort + binary search |  | ✅ |
| 3 | 0211 | [Design Add and Search Words Data Structure](topics/08-tries/04-0211-design-add-and-search-words-data-structure/) | Medium | Trie + DFS on wildcard | NC150, TI150 | ✅ |
| 4 | 0421 | [Maximum XOR of Two Numbers in an Array](topics/08-tries/05-0421-maximum-xor-of-two-numbers-in-an-array/) | Medium | Binary trie, greedy opposite bit |  | ✅ |
| 5 | 0642 | [Design Search Autocomplete System](topics/08-tries/06-0642-design-search-autocomplete-system/) | Hard | Trie with per-node counts + typing cursor |  | ✅ |
| 6 | 1707 | [Maximum XOR With an Element From Array](topics/08-tries/07-1707-maximum-xor-with-an-element-from-array/) | Hard | Offline queries by limit + binary trie |  | ✅ |
| 7 | 0212 | [Word Search II](topics/08-tries/08-0212-word-search-ii/) | Hard | Trie + grid backtracking | NC150, TI150 | ✅ |

## 09. Heap / Priority Queue

**23/23 done** · 2 Easy · 12 Medium · 9 Hard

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
| 6 | 1054 | [Distant Barcodes](topics/09-heap-priority-queue/12-1054-distant-barcodes/) | Medium | Most frequent first, even then odd slots |  | ✅ |
| 7 | 1834 | [Single-Threaded CPU](topics/09-heap-priority-queue/13-1834-single-threaded-cpu/) | Medium | Sort by time + min-heap |  | ✅ |
| 8 | 2542 | [Maximum Subsequence Score](topics/09-heap-priority-queue/14-2542-maximum-subsequence-score/) | Medium | Sort by min factor + min-heap of sums |  | ✅ |
| 9 | 0295 | [Find Median from Data Stream](topics/09-heap-priority-queue/15-0295-find-median-from-data-stream/) | Hard | Two heaps | NC150, TI150 | ✅ |
| 10 | 0480 | [Sliding Window Median](topics/09-heap-priority-queue/16-0480-sliding-window-median/) | Hard | Two heaps + lazy deletion |  | ✅ |
| 11 | 0358 | [Rearrange String k Distance Apart](topics/09-heap-priority-queue/17-0358-rearrange-string-k-distance-apart/) | Hard | Max-heap + cooldown queue |  | ✅ |
| 12 | 0502 | [IPO](topics/09-heap-priority-queue/18-0502-ipo/) | Hard | Sort by capital + max-heap | TI150 | ✅ |
| 12 | 0857 | [Minimum Cost to Hire K Workers](topics/09-heap-priority-queue/19-0857-minimum-cost-to-hire-k-workers/) | Hard | Sort by ratio + max-heap of quality |  | ✅ |
| 12 | 1383 | [Maximum Performance of a Team](topics/09-heap-priority-queue/20-1383-maximum-performance-of-a-team/) | Hard | Sort by efficiency + min-heap of speeds |  | ✅ |
| 13 | 0630 | [Course Schedule III](topics/09-heap-priority-queue/21-0630-course-schedule-iii/) | Hard | Deadline order + max-heap, drop longest |  | ✅ |
| 14 | 0632 | [Smallest Range Covering Elements from K Lists](topics/09-heap-priority-queue/22-0632-smallest-range-covering-elements-from-k-lists/) | Hard | K-way merge heap + running max |  | ✅ |
| 15 | 0407 | [Trapping Rain Water II](topics/09-heap-priority-queue/23-0407-trapping-rain-water-ii/) | Hard | Min-heap from the border (Dijkstra-like) |  | ✅ |

## 10. Backtracking

**22/22 done** · 0 Easy · 17 Medium · 5 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0078 | [Subsets](topics/10-backtracking/01-0078-subsets/) | Medium | Include/exclude | NC150 | ✅ |
| 1 | 0077 | [Combinations](topics/10-backtracking/02-0077-combinations/) | Medium | Backtrack choose k | TI150 | ✅ |
| 2 | 0046 | [Permutations](topics/10-backtracking/03-0046-permutations/) | Medium | Backtrack with used[] | NC150, TI150 | ✅ |
| 2 | 0017 | [Letter Combinations of a Phone Number](topics/10-backtracking/04-0017-letter-combinations-of-a-phone-number/) | Medium | Backtrack over digit map | NC150, TI150 | ✅ |
| 3 | 0797 | [All Paths From Source to Target](topics/10-backtracking/05-0797-all-paths-from-source-to-target/) | Medium | DFS over a DAG with one shared path |  | ✅ |
| 4 | 0039 | [Combination Sum](topics/10-backtracking/06-0039-combination-sum/) | Medium | Backtrack with reuse | NC150, TI150 | ✅ |
| 4 | 0216 | [Combination Sum III](topics/10-backtracking/07-0216-combination-sum-iii/) | Medium | Backtracking with count and sum |  | ✅ |
| 5 | 0090 | [Subsets II](topics/10-backtracking/08-0090-subsets-ii/) | Medium | Sort + skip duplicates | NC150 | ✅ |
| 5 | 0040 | [Combination Sum II](topics/10-backtracking/09-0040-combination-sum-ii/) | Medium | Sort + skip duplicates, no reuse | NC150 | ✅ |
| 5 | 0047 | [Permutations II](topics/10-backtracking/10-0047-permutations-ii/) | Medium | Backtracking, skip equal siblings |  | ✅ |
| 6 | 0131 | [Palindrome Partitioning](topics/10-backtracking/11-0131-palindrome-partitioning/) | Medium | Backtrack on cut points | NC150 | ✅ |
| 6 | 0093 | [Restore IP Addresses](topics/10-backtracking/12-0093-restore-ip-addresses/) | Medium | Backtracking over 4 segments |  | ✅ |
| 7 | 0079 | [Word Search](topics/10-backtracking/13-0079-word-search/) | Medium | Grid DFS backtracking | NC150, TI150 | ✅ |
| 8 | 0291 | [Word Pattern II](topics/10-backtracking/14-0291-word-pattern-ii/) | Medium | Backtracking with bijection maps |  | ✅ |
| 9 | 2305 | [Fair Distribution of Cookies](topics/10-backtracking/15-2305-fair-distribution-of-cookies/) | Medium | k buckets, prune by best + symmetry |  | ✅ |
| 9 | 0473 | [Matchsticks to Square](topics/10-backtracking/16-0473-matchsticks-to-square/) | Medium | 4 equal buckets, sort desc + prune |  | ✅ |
| 9 | 0698 | [Partition to K Equal Sum Subsets](topics/10-backtracking/17-0698-partition-to-k-equal-sum-subsets/) | Medium | Backtracking buckets / bitmask DP |  | ✅ |
| 10 | 0051 | [N-Queens](topics/10-backtracking/18-0051-n-queens/) | Hard | Backtrack with col/diag sets | NC150 | ✅ |
| 10 | 0052 | [N-Queens II](topics/10-backtracking/19-0052-n-queens-ii/) | Hard | Backtrack with col/diag sets (count) | TI150 | ✅ |
| 11 | 0037 | [Sudoku Solver](topics/10-backtracking/20-0037-sudoku-solver/) | Hard | Backtracking with row/col/box sets |  | ✅ |
| 12 | 0980 | [Unique Paths III](topics/10-backtracking/21-0980-unique-paths-iii/) | Hard | DFS covering every cell |  | ✅ |
| 13 | 0301 | [Remove Invalid Parentheses](topics/10-backtracking/22-0301-remove-invalid-parentheses/) | Hard | BFS by removals / DFS with counts |  | ✅ |

## 11. Graphs

**40/40 done** · 1 Easy · 29 Medium · 10 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0463 | [Island Perimeter](topics/11-graphs/01-0463-island-perimeter/) | Easy | Count edges per land cell |  | ✅ |
| 2 | 0200 | [Number of Islands](topics/11-graphs/02-0200-number-of-islands/) | Medium | Grid DFS/BFS flood fill | NC150, TI150 | ✅ |
| 2 | 0695 | [Max Area of Island](topics/11-graphs/03-0695-max-area-of-island/) | Medium | Grid DFS | NC150 | ✅ |
| 3 | 0694 | [Number of Distinct Islands](topics/11-graphs/04-0694-number-of-distinct-islands/) | Medium | Flood fill + canonical shape key |  | ✅ |
| 4 | 0130 | [Surrounded Regions](topics/11-graphs/05-0130-surrounded-regions/) | Medium | DFS from border | NC150, TI150 | ✅ |
| 4 | 1020 | [Number of Enclaves](topics/11-graphs/06-1020-number-of-enclaves/) | Medium | Flood fill from the border |  | ✅ |
| 4 | 1254 | [Number of Closed Islands](topics/11-graphs/07-1254-number-of-closed-islands/) | Medium | Flood from border, count the rest |  | ✅ |
| 4 | 0417 | [Pacific Atlantic Water Flow](topics/11-graphs/08-0417-pacific-atlantic-water-flow/) | Medium | Reverse DFS from both oceans | NC150 | ✅ |
| 5 | 0547 | [Number of Provinces](topics/11-graphs/09-0547-number-of-provinces/) | Medium | DFS / union-find components |  | ✅ |
| 5 | 0323 | [Number of Connected Components in an Undirected Graph](topics/11-graphs/10-0323-number-of-connected-components-in-an-undirected-graph/) | Medium | Union-Find / DFS | NC150 | ✅ |
| 6 | 0133 | [Clone Graph](topics/11-graphs/11-0133-clone-graph/) | Medium | DFS + hashmap old→new | NC150, TI150 | ✅ |
| 7 | 0994 | [Rotting Oranges](topics/11-graphs/12-0994-rotting-oranges/) | Medium | Multi-source BFS | NC150 | ✅ |
| 7 | 0286 | [Walls and Gates](topics/11-graphs/13-0286-walls-and-gates/) | Medium | Multi-source BFS | NC150 | ✅ |
| 7 | 0542 | [01 Matrix](topics/11-graphs/14-0542-01-matrix/) | Medium | Multi-source BFS from zeros |  | ✅ |
| 7 | 1162 | [As Far from Land as Possible](topics/11-graphs/15-1162-as-far-from-land-as-possible/) | Medium | Multi-source BFS from all land |  | ✅ |
| 8 | 1306 | [Jump Game III](topics/11-graphs/16-1306-jump-game-iii/) | Medium | BFS/DFS over indices |  | ✅ |
| 8 | 0909 | [Snakes and Ladders](topics/11-graphs/17-0909-snakes-and-ladders/) | Medium | BFS on board | TI150 | ✅ |
| 9 | 0433 | [Minimum Genetic Mutation](topics/11-graphs/18-0433-minimum-genetic-mutation/) | Medium | BFS over strings | TI150 | ✅ |
| 9 | 0752 | [Open the Lock](topics/11-graphs/19-0752-open-the-lock/) | Medium | BFS over states |  | ✅ |
| 10 | 0207 | [Course Schedule](topics/11-graphs/20-0207-course-schedule/) | Medium | Cycle detection / Kahn's | NC150, TI150 | ✅ |
| 10 | 0210 | [Course Schedule II](topics/11-graphs/21-0210-course-schedule-ii/) | Medium | Topological sort | NC150, TI150 | ✅ |
| 11 | 1462 | [Course Schedule IV](topics/11-graphs/22-1462-course-schedule-iv/) | Medium | Topological order + reachability sets |  | ✅ |
| 11 | 0310 | [Minimum Height Trees](topics/11-graphs/23-0310-minimum-height-trees/) | Medium | Peel leaves (topological trim) |  | ✅ |
| 12 | 0785 | [Is Graph Bipartite?](topics/11-graphs/24-0785-is-graph-bipartite/) | Medium | 2-coloring BFS/DFS |  | ✅ |
| 12 | 0886 | [Possible Bipartition](topics/11-graphs/25-0886-possible-bipartition/) | Medium | BFS 2-colouring |  | ✅ |
| 13 | 0684 | [Redundant Connection](topics/11-graphs/26-0684-redundant-connection/) | Medium | Union-Find | NC150 | ✅ |
| 13 | 0261 | [Graph Valid Tree](topics/11-graphs/27-0261-graph-valid-tree/) | Medium | n-1 edges + connected | NC150 | ✅ |
| 13 | 0990 | [Satisfiability of Equality Equations](topics/11-graphs/28-0990-satisfiability-of-equality-equations/) | Medium | Union-find, then check != |  | ✅ |
| 14 | 0721 | [Accounts Merge](topics/11-graphs/29-0721-accounts-merge/) | Medium | Union-Find over shared emails |  | ✅ |
| 15 | 0399 | [Evaluate Division](topics/11-graphs/30-0399-evaluate-division/) | Medium | Weighted graph DFS / weighted Union-Find | TI150 | ✅ |
| 16 | 0127 | [Word Ladder](topics/11-graphs/31-0127-word-ladder/) | Hard | BFS with wildcard buckets | NC150, TI150 | ✅ |
| 17 | 0126 | [Word Ladder II](topics/11-graphs/32-0126-word-ladder-ii/) | Hard | Level BFS + parents, backtrack |  | ✅ |
| 18 | 1345 | [Jump Game IV](topics/11-graphs/33-1345-jump-game-iv/) | Hard | BFS with value buckets |  | ✅ |
| 19 | 0773 | [Sliding Puzzle](topics/11-graphs/34-0773-sliding-puzzle/) | Hard | BFS over board states |  | ✅ |
| 20 | 0847 | [Shortest Path Visiting All Nodes](topics/11-graphs/35-0847-shortest-path-visiting-all-nodes/) | Hard | BFS over (node, mask) |  | ✅ |
| 21 | 0827 | [Making A Large Island](topics/11-graphs/36-0827-making-a-large-island/) | Hard | Label islands, try each zero |  | ✅ |
| 22 | 0317 | [Shortest Distance from All Buildings](topics/11-graphs/37-0317-shortest-distance-from-all-buildings/) | Hard | BFS from each building, sum distances |  | ✅ |
| 23 | 0296 | [Best Meeting Point](topics/11-graphs/38-0296-best-meeting-point/) | Hard | Median per axis |  | ✅ |
| 24 | 0305 | [Number of Islands II](topics/11-graphs/39-0305-number-of-islands-ii/) | Hard | Online union-find |  | ✅ |
| 25 | 0685 | [Redundant Connection II](topics/11-graphs/40-0685-redundant-connection-ii/) | Hard | Two-parent candidates + Union-Find |  | ✅ |

## 12. Advanced Graphs

**13/13 done** · 1 Easy · 7 Medium · 5 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0953 | [Verifying an Alien Dictionary](topics/12-advanced-graphs/01-0953-verifying-an-alien-dictionary/) | Easy | Rank map, compare neighbours |  | ✅ |
| 2 | 0743 | [Network Delay Time](topics/12-advanced-graphs/02-0743-network-delay-time/) | Medium | Dijkstra | NC150 | ✅ |
| 3 | 1514 | [Path with Maximum Probability](topics/12-advanced-graphs/03-1514-path-with-maximum-probability/) | Medium | Dijkstra with max-heap of probability |  | ✅ |
| 3 | 1631 | [Path With Minimum Effort](topics/12-advanced-graphs/04-1631-path-with-minimum-effort/) | Medium | Dijkstra on max edge / binary search |  | ✅ |
| 3 | 1102 | [Path With Maximum Minimum Value](topics/12-advanced-graphs/05-1102-path-with-maximum-minimum-value/) | Medium | Maximin Dijkstra (max-heap) |  | ✅ |
| 4 | 1584 | [Min Cost to Connect All Points](topics/12-advanced-graphs/06-1584-min-cost-to-connect-all-points/) | Medium | MST (Prim's) | NC150 | ✅ |
| 4 | 1135 | [Connecting Cities With Minimum Cost](topics/12-advanced-graphs/07-1135-connecting-cities-with-minimum-cost/) | Medium | MST with Kruskal + DSU |  | ✅ |
| 5 | 0787 | [Cheapest Flights Within K Stops](topics/12-advanced-graphs/08-0787-cheapest-flights-within-k-stops/) | Medium | Bellman-Ford, k+1 rounds | NC150 | ✅ |
| 6 | 0778 | [Swim in Rising Water](topics/12-advanced-graphs/09-0778-swim-in-rising-water/) | Hard | Dijkstra on max edge | NC150 | ✅ |
| 7 | 0269 | [Alien Dictionary](topics/12-advanced-graphs/10-0269-alien-dictionary/) | Hard | Topological sort on chars | NC150 | ✅ |
| 8 | 0332 | [Reconstruct Itinerary](topics/12-advanced-graphs/11-0332-reconstruct-itinerary/) | Hard | Hierholzer (Eulerian path) | NC150 | ✅ |
| 9 | 1192 | [Critical Connections in a Network](topics/12-advanced-graphs/12-1192-critical-connections-in-a-network/) | Hard | Tarjan bridges (low-link) |  | ✅ |
| 10 | 1568 | [Minimum Number of Days to Disconnect Island](topics/12-advanced-graphs/13-1568-minimum-number-of-days-to-disconnect-island/) | Hard | Answer ≤ 2: cut vertex check |  | ✅ |

## 13. 1-D Dynamic Programming

**24/24 done** · 2 Easy · 16 Medium · 6 Hard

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
| 13 | 1987 | [Number of Unique Good Subsequences](topics/13-1d-dp/20-1987-number-of-unique-good-subsequences/) | Hard | Distinct subsequences by last digit |  | ✅ |
| 14 | 0140 | [Word Break II](topics/13-1d-dp/21-0140-word-break-ii/) | Hard | Memoized DFS returning sentences |  | ✅ |
| 14 | 0472 | [Concatenated Words](topics/13-1d-dp/22-0472-concatenated-words/) | Hard | Word Break per word (shorter words) |  | ✅ |
| 15 | 0132 | [Palindrome Partitioning II](topics/13-1d-dp/23-0132-palindrome-partitioning-ii/) | Hard | Palindrome table + min cuts DP |  | ✅ |
| 16 | 0354 | [Russian Doll Envelopes](topics/13-1d-dp/24-0354-russian-doll-envelopes/) | Hard | Sort (w asc, h desc) + LIS |  | ✅ |

## 14. 2-D Dynamic Programming

**38/38 done** · 0 Easy · 19 Medium · 19 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0062 | [Unique Paths](topics/14-2d-dp/01-0062-unique-paths/) | Medium | Grid DP | NC150 | ✅ |
| 1 | 0063 | [Unique Paths II](topics/14-2d-dp/02-0063-unique-paths-ii/) | Medium | Grid DP with obstacles | TI150 | ✅ |
| 2 | 0064 | [Minimum Path Sum](topics/14-2d-dp/03-0064-minimum-path-sum/) | Medium | Grid DP | TI150 | ✅ |
| 2 | 0931 | [Minimum Falling Path Sum](topics/14-2d-dp/04-0931-minimum-falling-path-sum/) | Medium | Grid DP from the row above |  | ✅ |
| 2 | 0120 | [Triangle](topics/14-2d-dp/05-0120-triangle/) | Medium | Bottom-up DP | TI150 | ✅ |
| 3 | 0221 | [Maximal Square](topics/14-2d-dp/06-0221-maximal-square/) | Medium | Grid DP, min of 3 neighbors | TI150 | ✅ |
| 3 | 1277 | [Count Square Submatrices with All Ones](topics/14-2d-dp/07-1277-count-square-submatrices-with-all-ones/) | Medium | Maximal-square DP, sum of values |  | ✅ |
| 4 | 1504 | [Count Submatrices With All Ones](topics/14-2d-dp/08-1504-count-submatrices-with-all-ones/) | Medium | Column heights, count by corner |  | ✅ |
| 5 | 0518 | [Coin Change II](topics/14-2d-dp/09-0518-coin-change-ii/) | Medium | Unbounded knapsack (count) | NC150 | ✅ |
| 5 | 0494 | [Target Sum](topics/14-2d-dp/10-0494-target-sum/) | Medium | Subset-sum DP / memo | NC150 | ✅ |
| 6 | 0309 | [Best Time to Buy and Sell Stock with Cooldown](topics/14-2d-dp/11-0309-best-time-to-buy-and-sell-stock-with-cooldown/) | Medium | State machine DP | NC150 | ✅ |
| 6 | 0714 | [Best Time to Buy and Sell Stock with Transaction Fee](topics/14-2d-dp/12-0714-best-time-to-buy-and-sell-stock-with-transaction-fee/) | Medium | Hold/cash state machine |  | ✅ |
| 7 | 1143 | [Longest Common Subsequence](topics/14-2d-dp/13-1143-longest-common-subsequence/) | Medium | Two-string DP | NC150 | ✅ |
| 7 | 0583 | [Delete Operation for Two Strings](topics/14-2d-dp/14-0583-delete-operation-for-two-strings/) | Medium | LCS-based DP |  | ✅ |
| 7 | 0712 | [Minimum ASCII Delete Sum for Two Strings](topics/14-2d-dp/15-0712-minimum-ascii-delete-sum-for-two-strings/) | Medium | LCS-style DP, ASCII deletion cost |  | ✅ |
| 7 | 0516 | [Longest Palindromic Subsequence](topics/14-2d-dp/16-0516-longest-palindromic-subsequence/) | Medium | Interval DP / LCS with reverse |  | ✅ |
| 8 | 0072 | [Edit Distance](topics/14-2d-dp/17-0072-edit-distance/) | Medium | Two-string DP | NC150, TI150 | ✅ |
| 8 | 0097 | [Interleaving String](topics/14-2d-dp/18-0097-interleaving-string/) | Medium | Two-string DP | NC150, TI150 | ✅ |
| 9 | 1039 | [Minimum Score Triangulation of Polygon](topics/14-2d-dp/19-1039-minimum-score-triangulation-of-polygon/) | Medium | Interval DP |  | ✅ |
| 10 | 1289 | [Minimum Falling Path Sum II](topics/14-2d-dp/20-1289-minimum-falling-path-sum-ii/) | Hard | Row DP with best and second-best |  | ✅ |
| 11 | 1312 | [Minimum Insertion Steps to Make a String Palindrome](topics/14-2d-dp/21-1312-minimum-insertion-steps-to-make-a-string-palindrome/) | Hard | n − longest palindromic subsequence |  | ✅ |
| 11 | 1216 | [Valid Palindrome III](topics/14-2d-dp/22-1216-valid-palindrome-iii/) | Hard | n − LPS ≤ k |  | ✅ |
| 12 | 0115 | [Distinct Subsequences](topics/14-2d-dp/23-0115-distinct-subsequences/) | Hard | Two-string DP | NC150 | ✅ |
| 12 | 0940 | [Distinct Subsequences II](topics/14-2d-dp/24-0940-distinct-subsequences-ii/) | Hard | DP with last-occurrence subtraction |  | ✅ |
| 13 | 1092 | [Shortest Common Supersequence](topics/14-2d-dp/25-1092-shortest-common-supersequence/) | Hard | LCS table + reconstruction |  | ✅ |
| 14 | 0044 | [Wildcard Matching](topics/14-2d-dp/26-0044-wildcard-matching/) | Hard | Two-string DP with * |  | ✅ |
| 14 | 0010 | [Regular Expression Matching](topics/14-2d-dp/27-0010-regular-expression-matching/) | Hard | Two-string DP with star | NC150 | ✅ |
| 15 | 0174 | [Dungeon Game](topics/14-2d-dp/28-0174-dungeon-game/) | Hard | Grid DP from the bottom-right |  | ✅ |
| 16 | 0741 | [Cherry Pickup](topics/14-2d-dp/29-0741-cherry-pickup/) | Hard | Two walkers, DP over (step, r1, r2) |  | ✅ |
| 17 | 0329 | [Longest Increasing Path in a Matrix](topics/14-2d-dp/30-0329-longest-increasing-path-in-a-matrix/) | Hard | DFS + memo | NC150 | ✅ |
| 17 | 2328 | [Number of Increasing Paths in a Grid](topics/14-2d-dp/31-2328-number-of-increasing-paths-in-a-grid/) | Hard | DFS + memo on a DAG |  | ✅ |
| 18 | 0123 | [Best Time to Buy and Sell Stock III](topics/14-2d-dp/32-0123-best-time-to-buy-and-sell-stock-iii/) | Hard | State machine DP (2 txns) | TI150 | ✅ |
| 18 | 0188 | [Best Time to Buy and Sell Stock IV](topics/14-2d-dp/33-0188-best-time-to-buy-and-sell-stock-iv/) | Hard | State machine DP (k txns) | TI150 | ✅ |
| 19 | 0312 | [Burst Balloons](topics/14-2d-dp/34-0312-burst-balloons/) | Hard | Interval DP (last to burst) | NC150 | ✅ |
| 19 | 1547 | [Minimum Cost to Cut a Stick](topics/14-2d-dp/35-1547-minimum-cost-to-cut-a-stick/) | Hard | Interval DP over cut positions |  | ✅ |
| 19 | 0664 | [Strange Printer](topics/14-2d-dp/36-0664-strange-printer/) | Hard | Interval DP, merge equal ends |  | ✅ |
| 20 | 1000 | [Minimum Cost to Merge Stones](topics/14-2d-dp/37-1000-minimum-cost-to-merge-stones/) | Hard | Interval DP, splits step by k − 1 |  | ✅ |
| 20 | 0546 | [Remove Boxes](topics/14-2d-dp/38-0546-remove-boxes/) | Hard | Interval DP with glued count dp(i, j, k) |  | ✅ |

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

**18/18 done** · 3 Easy · 11 Medium · 4 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0228 | [Summary Ranges](topics/16-intervals/01-0228-summary-ranges/) | Easy | Linear scan of runs | TI150 | ✅ |
| 1 | 0163 | [Missing Ranges](topics/16-intervals/02-0163-missing-ranges/) | Easy | Gap scan with sentinels |  | ✅ |
| 2 | 0252 | [Meeting Rooms](topics/16-intervals/03-0252-meeting-rooms/) | Easy | Sort + check overlap | NC150 | ✅ |
| 3 | 0056 | [Merge Intervals](topics/16-intervals/04-0056-merge-intervals/) | Medium | Sort by start + merge | NC150, TI150 | ✅ |
| 4 | 0057 | [Insert Interval](topics/16-intervals/05-0057-insert-interval/) | Medium | Merge on the fly | NC150, TI150 | ✅ |
| 5 | 0986 | [Interval List Intersections](topics/16-intervals/06-0986-interval-list-intersections/) | Medium | Two pointers over sorted lists |  | ✅ |
| 6 | 0435 | [Non-overlapping Intervals](topics/16-intervals/07-0435-non-overlapping-intervals/) | Medium | Sort by end, greedy | NC150 | ✅ |
| 6 | 0452 | [Minimum Number of Arrows to Burst Balloons](topics/16-intervals/08-0452-minimum-number-of-arrows-to-burst-balloons/) | Medium | Sort by end, greedy | TI150 | ✅ |
| 6 | 0646 | [Maximum Length of Pair Chain](topics/16-intervals/09-0646-maximum-length-of-pair-chain/) | Medium | Sort by end, greedy |  | ✅ |
| 7 | 0253 | [Meeting Rooms II](topics/16-intervals/10-0253-meeting-rooms-ii/) | Medium | Sorted starts/ends or min-heap | NC150 | ✅ |
| 8 | 0370 | [Range Addition](topics/16-intervals/11-0370-range-addition/) | Medium | Difference array + prefix sum |  | ✅ |
| 8 | 1094 | [Car Pooling](topics/16-intervals/12-1094-car-pooling/) | Medium | Difference array / sweep |  | ✅ |
| 9 | 0729 | [My Calendar I](topics/16-intervals/13-0729-my-calendar-i/) | Medium | Ordered map, check neighbours |  | ✅ |
| 10 | 0731 | [My Calendar II](topics/16-intervals/14-0731-my-calendar-ii/) | Medium | Bookings + double-booked overlaps |  | ✅ |
| 11 | 0352 | [Data Stream as Disjoint Intervals](topics/16-intervals/15-0352-data-stream-as-disjoint-intervals/) | Hard | Ordered map merge on insert |  | ✅ |
| 12 | 1851 | [Minimum Interval to Include Each Query](topics/16-intervals/16-1851-minimum-interval-to-include-each-query/) | Hard | Sort queries + min-heap | NC150 | ✅ |
| 13 | 0218 | [The Skyline Problem](topics/16-intervals/17-0218-the-skyline-problem/) | Hard | Sweep line + max-heap |  | ✅ |
| 14 | 0850 | [Rectangle Area II](topics/16-intervals/18-0850-rectangle-area-ii/) | Hard | Sweep x, union of active y-intervals |  | ✅ |

## 17. Math & Geometry

**23/23 done** · 6 Easy · 15 Medium · 2 Hard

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
| 7 | 0885 | [Spiral Matrix III](topics/17-math-geometry/10-0885-spiral-matrix-iii/) | Medium | Outward spiral, runs 1,1,2,2,... |  | ✅ |
| 8 | 0073 | [Set Matrix Zeroes](topics/17-math-geometry/11-0073-set-matrix-zeroes/) | Medium | First row/col as markers | NC150, TI150 | ✅ |
| 8 | 0289 | [Game of Life](topics/17-math-geometry/12-0289-game-of-life/) | Medium | In-place state encoding | TI150 | ✅ |
| 9 | 0172 | [Factorial Trailing Zeroes](topics/17-math-geometry/13-0172-factorial-trailing-zeroes/) | Medium | Count factors of 5 | TI150 | ✅ |
| 10 | 0204 | [Count Primes](topics/17-math-geometry/14-0204-count-primes/) | Medium | Sieve of Eratosthenes |  | ✅ |
| 11 | 0050 | [Pow(x, n)](topics/17-math-geometry/15-0050-powx-n/) | Medium | Fast exponentiation | NC150, TI150 | ✅ |
| 12 | 0372 | [Super Pow](topics/17-math-geometry/16-0372-super-pow/) | Medium | Modular exponent digit by digit |  | ✅ |
| 13 | 0043 | [Multiply Strings](topics/17-math-geometry/17-0043-multiply-strings/) | Medium | Grade-school multiplication | NC150 | ✅ |
| 14 | 0029 | [Divide Two Integers](topics/17-math-geometry/18-0029-divide-two-integers/) | Medium | Doubling subtraction, overflow care |  | ✅ |
| 15 | 2013 | [Detect Squares](topics/17-math-geometry/19-2013-detect-squares/) | Medium | Point counts + diagonal | NC150 | ✅ |
| 15 | 0939 | [Minimum Area Rectangle](topics/17-math-geometry/20-0939-minimum-area-rectangle/) | Medium | Point set, fix the diagonal |  | ✅ |
| 15 | 0963 | [Minimum Area Rectangle II](topics/17-math-geometry/21-0963-minimum-area-rectangle-ii/) | Medium | Group pairs by (midpoint, length) |  | ✅ |
| 16 | 0060 | [Permutation Sequence](topics/17-math-geometry/22-0060-permutation-sequence/) | Hard | Factorial number system |  | ✅ |
| 17 | 0149 | [Max Points on a Line](topics/17-math-geometry/23-0149-max-points-on-a-line/) | Hard | Slope hashmap (gcd) | TI150 | ✅ |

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

**9/9 done** · 2 Easy · 3 Medium · 4 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0359 | [Logger Rate Limiter](topics/19-design/01-0359-logger-rate-limiter/) | Easy | Hash map of next allowed time |  | ✅ |
| 2 | 0706 | [Design HashMap](topics/19-design/02-0706-design-hashmap/) | Easy | Buckets with chaining |  | ✅ |
| 3 | 0622 | [Design Circular Queue](topics/19-design/03-0622-design-circular-queue/) | Medium | Array ring buffer |  | ✅ |
| 3 | 0362 | [Design Hit Counter](topics/19-design/04-0362-design-hit-counter/) | Medium | Queue / circular buckets |  | ✅ |
| 4 | 0348 | [Design Tic-Tac-Toe](topics/19-design/05-0348-design-tic-tac-toe/) | Medium | Row/col/diagonal counters |  | ✅ |
| 5 | 0895 | [Maximum Frequency Stack](topics/19-design/06-0895-maximum-frequency-stack/) | Hard | Freq map + stack per frequency |  | ✅ |
| 6 | 0716 | [Max Stack](topics/19-design/07-0716-max-stack/) | Hard | Two stacks / list + ordered map |  | ✅ |
| 7 | 0460 | [LFU Cache](topics/19-design/08-0460-lfu-cache/) | Hard | Key map + frequency lists |  | ✅ |
| 8 | 0432 | [All O`one Data Structure](topics/19-design/09-0432-all-oone-data-structure/) | Hard | Linked list of count buckets |  | ✅ |

## 20. Advanced Data Structures

**7/7 done** · 0 Easy · 1 Medium · 6 Hard

| Step | # | Problem | Difficulty | Pattern | Lists | Status |
|-----:|---|---------|------------|---------|-------|--------|
| 1 | 0307 | [Range Sum Query - Mutable](topics/20-advanced-data-structures/01-0307-range-sum-query-mutable/) | Medium | Fenwick tree / segment tree |  | ✅ |
| 2 | 0308 | [Range Sum Query 2D - Mutable](topics/20-advanced-data-structures/02-0308-range-sum-query-2d-mutable/) | Hard | 2-D Fenwick tree |  | ✅ |
| 3 | 0315 | [Count of Smaller Numbers After Self](topics/20-advanced-data-structures/03-0315-count-of-smaller-numbers-after-self/) | Hard | Fenwick over ranks / merge sort |  | ✅ |
| 3 | 0493 | [Reverse Pairs](topics/20-advanced-data-structures/04-0493-reverse-pairs/) | Hard | Merge sort count / Fenwick |  | ✅ |
| 3 | 0327 | [Count of Range Sum](topics/20-advanced-data-structures/05-0327-count-of-range-sum/) | Hard | Prefix sums + merge-sort counting / BIT |  | ✅ |
| 4 | 0732 | [My Calendar III](topics/20-advanced-data-structures/06-0732-my-calendar-iii/) | Hard | Sweep with ordered map / segment tree |  | ✅ |
| 5 | 0715 | [Range Module](topics/20-advanced-data-structures/07-0715-range-module/) | Hard | Ordered map of disjoint intervals |  | ✅ |
