---
number: 93
title: Restore IP Addresses
difficulty: Medium
topic: Backtracking
pattern: Partition a string into 4 valid segments (cut-point backtracking)
link: https://leetcode.com/problems/restore-ip-addresses/
lists: [Interview Extras]
followup_of: []
related: ["0131 Palindrome Partitioning", "0017 Letter Combinations of a Phone Number", "0468 Validate IP Address"]
---

# 0093. Restore IP Addresses

## ⚡ 30-Second Summary
**Pattern:** Partition backtracking with a fixed number of parts
**Key insight:** An IPv4 address is 4 segments of 1–3 digits, each in 0–255 with no leading zero (except "0" itself). At each step try a segment of length 1, 2 or 3; recurse on the rest; at 4 segments, accept only if the string is used up. Prune when the remaining length can't fit the parts left (each needs 1–3 digits).
**Go-to:** Backtracking over segment lengths, O(3⁴) = O(1) branches, O(n) per address

## Problem
Given a string of digits, return every valid IPv4 address that can be formed by inserting three dots (without reordering or removing digits). [LeetCode](https://leetcode.com/problems/restore-ip-addresses/)

**Examples:**
```
Input:  s = "25525511135"
Output: ["255.255.11.135","255.255.111.35"]
Why:    Only these two ways split the digits into four parts that are each 0–255.

Input:  s = "0000"
Output: ["0.0.0.0"]
Why:    Each part must be a single 0 ("00" has a leading zero).

Input:  s = "101023"
Output: ["1.0.10.23","1.0.102.3","10.1.0.23","10.10.2.3","101.0.2.3"]
Why:    All splits whose four parts are valid.
```

**Constraints:**
- 1 ≤ s.length ≤ 20; digits only. Anything outside 4–12 characters has no answer.

## Hints
<details><summary>Hint 1</summary>
How many dots, and how long can each segment be?
</details>
<details><summary>Hint 2</summary>
Three dots and four segments of 1–3 digits. What makes a segment invalid?
</details>
<details><summary>Hint 3</summary>
A leading zero (unless it's exactly "0") or a value > 255. Recurse with (start index, segments so far); try lengths 1..3; finish when 4 segments use the whole string.
</details>

## Clarifying Questions
- Leading zeros? ("0" is fine; "01", "00" are not.)
- Output order? (Any.)
- Can digits be reordered or dropped? (No.)

## Example Walkthrough
"0000": the first segment can only be "0" ("00" and "000" have leading zeros); the same holds for every segment → "0.0.0.0".

## Approaches

### 1. Three Nested Loops Over Cut Lengths: O(3³ · n) time, O(1) extra space
Pick lengths a, b, c ∈ {1,2,3} for the first three segments; the fourth is the rest; validate all four.

### 2. Backtracking ⭐ Go-to: O(3⁴ · n) time, O(n) space
Same search, written as the general partition template with pruning.
**Why it's the go-to:** it generalises (k parts, different validity rules) and matches LC 131's shape.

## Dry Run (Approach 2)
"25525511135" (11 digits): the first segment can only be 2 or 3 digits long: with a 1-digit first segment, 10 digits remain for 3 parts, more than 9.

| parts so far | rest | try | valid? |
|--------------|------|-----|--------|
| [255] | 25511135 | 255 | ✓ |
| [255,255] | 11135 | 1 / 11 / 111 | rest 1135 / 135 / 35 |
| [255,255,1] | 1135 | 4 digits left for 1 part | ✗ prune |
| [255,255,11] | 135 | 135 | ✓ → **255.255.11.135** |
| [255,255,111] | 35 | 35 | ✓ → **255.255.111.35** |

## Edge Case Check
- Length < 4 or > 12 → []. ✅
- All zeros ("0000") → one answer. ✅
- A 3-digit segment > 255 ("256") → rejected. ✅

## ⚠️ Pitfalls
- **Leading zeros:** "01" is invalid, "0" is valid.
- **Converting a long substring to int** before checking its length: in C++, `stoi` on 4+ digits can overflow. Limit the length to 3 first.
- **Accepting 4 segments without using the whole string.**

## 🎯 What the Interviewer Wants
- The partition template with a validity check and pruning.
- Careful string rules (leading zero, ≤ 255).

## Follow-ups
- **Partition with a different validity rule:** [LC 0131 Palindrome Partitioning](../11-0131-palindrome-partitioning/)
- **Fixed-depth string generation:** [LC 0017 Letter Combinations of a Phone Number](../04-0017-letter-combinations-of-a-phone-number/)
- **Validate one IPv4/IPv6 string:** [LC 0468 Validate IP Address](../../01-arrays-hashing/29-0468-validate-ip-address/)
