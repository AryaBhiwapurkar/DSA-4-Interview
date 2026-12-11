---
number: 664
title: Strange Printer
difficulty: Hard
topic: 2-D Dynamic Programming
pattern: Interval DP: let s[i] share a stroke with a later equal char
link: https://leetcode.com/problems/strange-printer/
lists: [Interview Extras]
followup_of: []
related: ["0312 Burst Balloons", "0546 Remove Boxes", "1547 Minimum Cost to Cut a Stick"]
---

# 0664. Strange Printer

## ⚡ 30-Second Summary
**Pattern:** Interval DP where the first character's stroke may be reused
**Key insight:** Look at `s[i]`, the first character of the interval. Either it is printed by its **own** stroke (`1 + f(i+1, j)`), or its stroke also covers a later `s[k] == s[i]`. In that case the stroke is laid across i..k first, and the part between, `i+1..k−1`, is printed on top independently. That gives `f(i+1, k−1) + f(k, j)`: s[k] now "carries" the stroke, so s[i] costs nothing extra. Take the minimum over all such k.
**Go-to:** Interval DP, O(n³) time, O(n²) space

## Problem
A printer prints a run of one repeated character per turn, anywhere, overwriting what's there. Return the minimum number of turns to print a given string. [LeetCode](https://leetcode.com/problems/strange-printer/)

**Examples:**
```
Input:  s = "aaabbb"
Output: 2
Why:    One stroke of a's, one of b's.

Input:  s = "aba"
Output: 2
Why:    Print "aaa", then a 'b' over the middle.
```

**Constraints:**
- 1 ≤ n ≤ 100; lowercase letters.

## Hints
<details><summary>Hint 1</summary>
Strokes can be nested: a long stroke first, shorter ones on top. Which character of an interval is easiest to reason about?
</details>
<details><summary>Hint 2</summary>
The first one, s[i]. Its stroke can stop at i, or extend to some later k with s[k] == s[i]. What happens to the characters in between?
</details>
<details><summary>Hint 3</summary>
f(i, j) = 1 + f(i+1, j); for each k in (i, j] with s[k] == s[i]: f(i, j) = min(f(i, j), f(i+1, k−1) + f(k, j)). f(empty) = 0, f(i, i) = 1.
</details>

## Clarifying Questions
- Does a stroke have to be contiguous? (Yes, one character over a contiguous range.)
- Can later strokes overwrite earlier ones? (Yes.)
- Empty string? (n ≥ 1.)

## Example Walkthrough
"aba": printing 'a' alone costs 1 + f("ba") = 1 + 2 = 3. Or let the first 'a' share the stroke with the last 'a' (k = 2): f("b") + f("a") = 1 + 1 = 2. Answer 2.

## Approaches

### 1. Plain Recursion: exponential time, O(n) space
The same recurrence without a memo; it recomputes overlapping intervals.

### 2. Interval DP ⭐ Go-to: O(n³) time, O(n²) space
Fill `dp[i][j]` with i going down from n − 1 and j going up from i, so `dp[i+1][…]` and `dp[k][j]` are ready.
**Why it's the go-to:** the standard accepted solution, and the recurrence explains itself once you focus on s[i]. (Collapsing runs of equal letters first is a cheap speed-up.)

## Dry Run (Approach 2)
s = "abab".

| interval | own stroke for s[i] | share with k (s[k] = s[i]) | dp |
|----------|---------------------|----------------------------|----|
| "b" (3,3) | – | – | 1 |
| "ab" (2,3) | 1 + 1 = 2 | none | 2 |
| "bab" (1,3) | 1 + dp("ab") = 3 | k=3: dp("a") + dp("b") = 2 | 2 |
| "abab" (0,3) | 1 + dp("bab") = 3 | k=2: dp("b") + dp("ab") = 1 + 2 = 3 | **3** |

## Edge Case Check
- Single character → 1. ✅
- All the same letter → 1. ✅
- All distinct letters → n. ✅

## ⚠️ Pitfalls
- **Greedy "count letter changes":** fails on "aba" (gives 3, answer 2).
- **Empty inner interval:** when k = i + 1, f(i+1, k−1) is empty and must be 0.
- **Wrong fill order:** dp[i][j] reads dp[i+1][…] and dp[k][j] with k > i, so iterate i downward.

## 🎯 What the Interviewer Wants
- Finding the "first character shares its stroke" recurrence and justifying it.
- Interval DP fill order and O(n³).

## Follow-ups
- **Interval DP with an extra "carried count" dimension:** [LC 0546 Remove Boxes](../38-0546-remove-boxes/)
- **Choose the last element of an interval:** [LC 0312 Burst Balloons](../34-0312-burst-balloons/)
- **Choose the first cut of an interval:** [LC 1547 Minimum Cost to Cut a Stick](../35-1547-minimum-cost-to-cut-a-stick/)
