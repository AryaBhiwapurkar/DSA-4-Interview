---
number: 1493
title: Longest Subarray of 1's After Deleting One Element
difficulty: Medium
topic: Sliding Window
pattern: Variable window with at most one zero; answer = window length − 1
link: https://leetcode.com/problems/longest-subarray-of-1s-after-deleting-one-element/
lists: [Interview Extras]
followup_of: ["1004 Max Consecutive Ones III"]
related: ["1004 Max Consecutive Ones III", "0424 Longest Repeating Character Replacement", "0003 Longest Substring Without Repeating Characters"]
---

# 1493. Longest Subarray of 1's After Deleting One Element

## ⚡ 30-Second Summary
**Pattern:** Sliding window with a budget of one zero
**Key insight:** Deleting one element and taking the longest run of 1s is the same as finding the longest window with **at most one zero**, then subtracting 1 for the deleted element. The −1 also covers the all-ones case, where you're forced to delete a 1.
**Go-to:** Sliding window, O(n) time, O(1) space

## Problem
Given a binary array, you must delete exactly one element. Return the length of the longest non-empty run of 1s in the result (0 if there is none). [LeetCode](https://leetcode.com/problems/longest-subarray-of-1s-after-deleting-one-element/)

**Examples:**
```
Input:  nums = [1,1,0,1]
Output: 3
Why:    Delete the 0; the three 1s join up.

Input:  nums = [0,1,1,1,0,1,1,0,1]
Output: 5
Why:    Delete the 0 at index 4: 1,1,1 and 1,1 merge into five 1s.

Input:  nums = [1,1,1]
Output: 2
Why:    A deletion is mandatory, so one 1 must go.
```

**Constraints:**
- 1 ≤ n ≤ 10⁵; nums[i] ∈ {0, 1}.

## Hints
<details><summary>Hint 1</summary>
After deleting a 0, which two runs of 1s become one?
</details>
<details><summary>Hint 2</summary>
That's a window containing at most one 0. How does the answer relate to that window's length?
</details>
<details><summary>Hint 3</summary>
Grow r; count zeros; while zeros > 1, move l (decrement when nums[l] was 0). Answer = max(r − l) (length − 1 for the deletion).
</details>

## Clarifying Questions
- Is the deletion mandatory? (Yes, even if the array is all 1s.)
- Empty result? (Return 0.)
- Only 0s and 1s? (Yes.)

## Example Walkthrough
Example 2: the window [1,1,1,0,1,1] (indices 1–6) has one zero and length 6 → 5. Adding index 7 (another 0) forces l past index 4.

## Approaches

### 1. Try Every Deletion: O(n²) time, O(1) space
For each index, scan the array skipping it and track the longest run of 1s.

### 2. Sliding Window, at Most One Zero ⭐ Go-to: O(n) time, O(1) space
**Why it's the go-to:** it's 1004 with k = 1, plus the mandatory −1.

(Alternative O(n): prefix/suffix run lengths, answer = max(left[i−1] + right[i+1]).)

## Dry Run (Approach 2)
`[1,1,0,1]`.

| r | nums[r] | zeros | l | window − 1 | best |
|---|---------|-------|---|------------|------|
| 0 | 1 | 0 | 0 | 0 | 0 |
| 1 | 1 | 0 | 0 | 1 | 1 |
| 2 | 0 | 1 | 0 | 2 | 2 |
| 3 | 1 | 1 | 0 | 3 | **3** |

## Edge Case Check
- All 1s → n − 1. ✅
- All 0s → 0. ✅
- Single element → 0. ✅

## ⚠️ Pitfalls
- **Forgetting the −1:** the all-ones case returns n instead of n − 1.
- **Moving l only once:** l may need several steps to get past the earlier zero; shrink with `while`, not `if`.
- **Counting the deleted zero as part of the run:** the answer is window length minus one.

## 🎯 What the Interviewer Wants
- Reframing "delete one" as "window with at most one zero".
- Handling the mandatory deletion correctly.

## Follow-ups
- **Budget of k zeros (flips):** [LC 1004 Max Consecutive Ones III](../07-1004-max-consecutive-ones-iii/)
- **Budget on replacements by character:** [LC 0424 Longest Repeating Character Replacement](../08-0424-longest-repeating-character-replacement/)
- **Classic variable window:** [LC 0003 Longest Substring Without Repeating Characters](../03-0003-longest-substring-without-repeating-characters/)
