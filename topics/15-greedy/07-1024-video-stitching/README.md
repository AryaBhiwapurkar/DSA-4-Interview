---
number: 1024
title: Video Stitching
difficulty: Medium
topic: Greedy
pattern: Interval cover = Jump Game II over "farthest end from each start"
link: https://leetcode.com/problems/video-stitching/
lists: [Interview Extras]
followup_of: ["0045 Jump Game II"]
related: ["0045 Jump Game II", "1326 Minimum Number of Taps to Open to Water a Garden", "0055 Jump Game"]
---

# 1024. Video Stitching

## ⚡ 30-Second Summary
**Pattern:** Greedy interval cover, solved like Jump Game II
**Key insight:** Only the farthest end reachable from each start matters: `reach[s] = max end of clips starting at s`. Sweep t from 0. Track the farthest end seen so far; when t hits the end of the current "level" (the coverage so far), take one more clip and jump to that farthest end. If the farthest end doesn't move past t, there's a gap → −1.
**Go-to:** reach array + Jump-Game-II sweep, O(n + T) time, O(T) space

## Problem
Given video clips as `[start, end]` and a target length `time`, return the minimum number of clips whose union covers `[0, time]` (clips may be cut freely), or −1 if impossible. [LeetCode](https://leetcode.com/problems/video-stitching/)

**Examples:**
```
Input:  clips = [[0,2],[4,6],[8,10],[1,9],[1,5],[5,9]], time = 10
Output: 3
Why:    [0,2] + [1,9] + [8,10] cover 0 to 10.

Input:  clips = [[0,1],[1,2]], time = 5
Output: -1
Why:    Nothing covers anything after 2.

Input:  clips = [[0,1],[6,8],[0,2],[5,6],[0,4],[0,3],[6,7],[1,3],[4,7],[1,4],[2,5],[2,6],[3,4],[4,5],[5,7],[6,9]], time = 9
Output: 3
Why:    [0,4] + [4,7] + [6,9].
```

**Constraints:**
- 1 ≤ clips.length ≤ 100; 0 ≤ start ≤ end ≤ 100; 1 ≤ time ≤ 100.

## Hints
<details><summary>Hint 1</summary>
If several clips start at the same second, which one would you ever pick?
</details>
<details><summary>Hint 2</summary>
The one ending latest. With reach[s] for every s, this looks like an array problem you know: from position i you can "jump" to reach[i].
</details>
<details><summary>Hint 3</summary>
Jump Game II: sweep t from 0 to time − 1, keep far = max reach seen. When t equals the current end, count one clip and set end = far; if far ≤ t at that moment, return −1.
</details>

## Clarifying Questions
- Can clips be trimmed / overlap? (Yes, any overlap is fine.)
- Is a clip [a, a] useful? (No, zero length.)
- Coverage must start exactly at 0? (Yes.)

## Example Walkthrough
Example 1: reach[0] = 2, reach[1] = 9, reach[4] = 6, reach[5] = 9, reach[8] = 10. Level 1 ends at 2; within it the farthest is 9 (from 1) → clip 2, end 9. Within that, the farthest is 10 (from 8) → clip 3. Answer 3.

## Approaches

### 1. DP over Time: O(T · n) time, O(T) space
dp[t] = min clips to cover [0, t]. For each t and each clip with start < t ≤ end: dp[t] = min(dp[t], dp[start] + 1).

### 2. Greedy Jump Sweep ⭐ Go-to: O(n + T) time, O(T) space
reach[] from the clips, then the Jump Game II sweep. (Sorting clips by start works the same when values are large.)
**Why it's the go-to:** linear and reuses a well-known template.

## Dry Run (Approach 2)
Example 2: clips [[0,1],[1,2]], time = 5 → reach[0] = 1, reach[1] = 2.

| t | far | t == end? | action | count, end |
|---|-----|-----------|--------|------------|
| 0 | 1 | yes (end 0) | take clip | 1, 1 |
| 1 | 2 | yes | take clip | 2, 2 |
| 2 | 2 | yes | far ≤ t → gap | **−1** |

## Edge Case Check
- No clip starts at 0 → first step finds far = 0 → −1. ✅
- One clip [0, time] → 1. ✅
- Clips ending beyond `time` → capped by stopping once end ≥ time. ✅

## ⚠️ Pitfalls
- **Sweeping up to and including `time`:** stop at time − 1, or you count an extra clip.
- **Gap test:** check `far <= t` when you are forced to take a new clip, not on every step.
- **Start values > time:** ignore them (or size the array to cover them).

## 🎯 What the Interviewer Wants
- Reducing interval cover to "farthest reach" and recognising Jump Game II.
- A clean −1 condition.

## Follow-ups
- **Same sweep on an array of jump lengths:** [LC 0045 Jump Game II](../06-0045-jump-game-ii/)
- **Same problem with taps of radius r:** [LC 1326 Minimum Number of Taps to Open to Water a Garden](../15-1326-minimum-number-of-taps-to-open-to-water-a-garden/)
- **Only feasibility:** [LC 0055 Jump Game](../05-0055-jump-game/)
