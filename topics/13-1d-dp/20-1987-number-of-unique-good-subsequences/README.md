---
number: 1987
title: Number of Unique Good Subsequences
difficulty: Hard
topic: 1-D Dynamic Programming
pattern: Count distinct subsequences by last character (overwrite, don't add), handle "0" separately
link: https://leetcode.com/problems/number-of-unique-good-subsequences/
lists: [Interview Extras]
followup_of: ["0940 Distinct Subsequences II"]
related: ["0940 Distinct Subsequences II", "0115 Distinct Subsequences", "0091 Decode Ways"]
---

# 1987. Number of Unique Good Subsequences

## ⚡ 30-Second Summary
**Pattern:** Distinct-subsequence counting, split by the last character
**Key insight:** Keep `end0`, `end1` = number of distinct good subsequences (starting with '1') that end in 0 / 1. When you read a '1', **every** distinct good subsequence plus this '1', plus "1" itself, is exactly the set ending in 1, so `end1 = end0 + end1 + 1` (overwrite, not add: old ones ending in 1 are already in that set). Reading a '0': `end0 = end0 + end1`. The lone "0" is the only good subsequence starting with 0: add 1 if the string contains a '0'.
**Go-to:** Two counters, O(n) time, O(1) space

## Problem
A binary string's subsequence is "good" if it is non-empty and has no leading zero, except "0" itself. Count the **distinct** good subsequences, mod 10⁹+7. [LeetCode](https://leetcode.com/problems/number-of-unique-good-subsequences/)

**Examples:**
```
Input:  binary = "001"
Output: 2
Why:    Only "0" and "1"; "00" and "01" have leading zeros.

Input:  binary = "11"
Output: 2
Why:    "1" and "11"; picking either '1' gives the same "1".

Input:  binary = "101"
Output: 5
Why:    "0", "1", "10", "11", "101".
```

**Constraints:**
- 1 ≤ n ≤ 10⁵; answer mod 10⁹+7.

## Hints
<details><summary>Hint 1</summary>
Ignore the special "0" for now. Count distinct subsequences that start with '1'. What changes when you read one more character?
</details>
<details><summary>Hint 2</summary>
Group the distinct subsequences by their last character. When you read c, which group can change, and what is its new content?
</details>
<details><summary>Hint 3</summary>
New set ending in c = (all distinct ones so far) + c, plus "1" alone if c is '1'. That fully replaces the old group. Add 1 at the end if any '0' exists.
</details>

## Clarifying Questions
- Does "0" count? (Yes, exactly once if the string has a '0'.)
- Distinct by content, not by positions? (Yes.)
- Modulo? (10⁹+7.)

## Example Walkthrough
"101": after '1' → {"1"}. After '0' → ending in 0 = {"10"}. After '1' → ending in 1 = {"1","10"} + '1' plus "1" = {"11","101","1"}. Total 1 + 3 = 4, plus "0" = 5.

## Approaches

### 1. Brute Force with a Set: O(2ⁿ · n) time, O(2ⁿ · n) space
Enumerate every subsequence, keep the good ones in a set. Only for checking small inputs.

### 2. Two Counters by Last Character ⭐ Go-to: O(n) time, O(1) space
`end1 = end0 + end1 + 1` on '1'; `end0 = end0 + end1` on '0'; answer `end0 + end1 + hasZero`.
**Why it's the go-to:** two lines once the "overwrite by last character" idea from 0940 is in place.

## Dry Run (Approach 2)
binary = "101".

| char | end0 | end1 | note |
|------|-----:|-----:|------|
| '1' | 0 | 1 | "1" |
| '0' | 1 | 1 | "10" |
| '1' | 1 | 3 | "1", "11", "101" |
| end | | | 1 + 3 + 1 (has '0') = **5** |

## Edge Case Check
- "0" → 1. ✅
- All zeros → 1. ✅
- All ones, length n → n ("1", "11", ...). ✅

## ⚠️ Pitfalls
- **Adding instead of overwriting** `end1 += ...`: double counts subsequences already ending in that digit.
- **Counting subsequences that start with '0':** they're only valid as the single "0"; never extend from it.
- **Forgetting the lone "0"**, or adding it when the string has no '0'.
- **Modulo:** reduce after every update; in C++ use `long long` for the sums.

## 🎯 What the Interviewer Wants
- Recognising the 0940 distinct-subsequence trick and adapting it to the leading-zero rule.
- O(n) / O(1) with careful modular arithmetic.

## Follow-ups
- **Distinct subsequences over 26 letters:** [LC 0940 Distinct Subsequences II](../../14-2d-dp/24-0940-distinct-subsequences-ii/)
- **Count occurrences of a target subsequence:** [LC 0115 Distinct Subsequences](../../14-2d-dp/23-0115-distinct-subsequences/)
- **Counting DP over digits:** [LC 0091 Decode Ways](../07-0091-decode-ways/)
