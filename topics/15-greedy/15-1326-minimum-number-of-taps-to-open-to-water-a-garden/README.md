---
number: 1326
title: Minimum Number of Taps to Open to Water a Garden
difficulty: Hard
topic: Greedy
pattern: Convert taps to intervals, then Jump Game II interval cover
link: https://leetcode.com/problems/minimum-number-of-taps-to-open-to-water-a-garden/
lists: [Interview Extras]
followup_of: ["1024 Video Stitching"]
related: ["1024 Video Stitching", "0045 Jump Game II"]
---

# 1326. Minimum Number of Taps to Open to Water a Garden

## ⚡ 30-Second Summary
**Pattern:** Interval cover via farthest reach
**Key insight:** Tap i waters `[max(0, i − r), min(n, i + r)]`. That's just a set of intervals, so the problem becomes Video Stitching: build `reach[left] = max right`, then run the Jump Game II sweep from 0 to n. The "Hard" label is mostly the reduction.
**Go-to:** reach array + jump sweep, O(n) time, O(n) space

## Problem
A garden spans the points 0 to n on a line, with a tap at every integer point i that waters the interval `[i − ranges[i], i + ranges[i]]`. Return the minimum number of taps to open so the whole garden is watered, or −1 if impossible. [LeetCode](https://leetcode.com/problems/minimum-number-of-taps-to-open-to-water-a-garden/)

**Examples:**
```
Input:  n = 5, ranges = [3,4,1,1,0,0]
Output: 1
Why:    Tap 1 alone waters [-3, 5], which covers the whole garden.

Input:  n = 3, ranges = [0,0,0,0]
Output: -1
Why:    Every tap waters a single point, so the gaps between points stay dry.
```

**Constraints:**
- 1 ≤ n ≤ 10⁴; ranges.length = n + 1; 0 ≤ ranges[i] ≤ 100.

## Hints
<details><summary>Hint 1</summary>
What does each tap look like as an interval on [0, n]?
</details>
<details><summary>Hint 2</summary>
Now it's "fewest intervals covering [0, n]". For each left end, which interval would you keep?
</details>
<details><summary>Hint 3</summary>
reach[left] = max right. Sweep i from 0 to n − 1 tracking the farthest reach; when i equals the current end, open one more tap and jump to the farthest reach; if it doesn't move past i, return −1.
</details>

## Clarifying Questions
- Do we need the points between integers watered too? (Yes, the full segment [0, n].)
- Can a tap's range go outside the garden? (Yes; clip it to [0, n].)
- Is ranges[i] = 0 useful? (Only for the single point i, which never bridges a gap.)

## Example Walkthrough
Example 1: tap 0 → [0,3], tap 1 → [0,5], tap 2 → [1,3], tap 3 → [2,4]. reach[0] = 5. At i = 0 the farthest is 5 → one tap covers everything.

## Approaches

### 1. DP over Positions: O(n · R) time, O(n) space
dp[x] = min taps to water [0, x]. For each tap [l, r], for each x in (l, r]: dp[x] = min(dp[x], dp[l] + 1), processing taps in order of l so dp[l] is final.

### 2. Reach Array + Jump Sweep ⭐ Go-to: O(n) time, O(n) space
Same sweep as Video Stitching / Jump Game II.
**Why it's the go-to:** linear and identical to a template you already know.

## Dry Run (Approach 2)
n = 7, ranges = [1,2,1,0,2,1,0,1] → reach[0] = 3, reach[1] = 3, reach[2] = 6, reach[3] = 3, reach[4] = 6, reach[6] = 7.

| i | far | i == end? | taps, end |
|---|-----|-----------|-----------|
| 0 | 3 | yes | 1, 3 |
| 1–2 | 6 | no | |
| 3 | 6 | yes | 2, 6 |
| 4–5 | 6 | no | |
| 6 | 7 | yes | 3, 7 → **3** |

## Edge Case Check
- All ranges 0 (n ≥ 1) → −1. ✅
- One tap covering everything → 1. ✅
- Ranges reaching past both ends → clipped. ✅

## ⚠️ Pitfalls
- **Not clipping** `i − r` to 0 (negative index) or `i + r` to n.
- **Thinking points are enough:** [0,0,0,0] waters every integer point but not the segments between, so the answer is −1.
- **Off-by-one in the sweep:** loop i from 0 to n − 1, like Jump Game II.

## 🎯 What the Interviewer Wants
- The reduction: taps → intervals → farthest reach per left end.
- Reusing the Jump Game II sweep with the −1 check.

## Follow-ups
- **Same sweep with clips:** [LC 1024 Video Stitching](../07-1024-video-stitching/)
- **Pure jump version:** [LC 0045 Jump Game II](../06-0045-jump-game-ii/)
