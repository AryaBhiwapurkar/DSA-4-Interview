---
number: 260
title: Single Number III
difficulty: Medium
topic: Bit Manipulation
pattern: XOR all, split by the lowest differing bit
link: https://leetcode.com/problems/single-number-iii/
lists: [Interview Extras]
followup_of: ["0136 Single Number"]
related: ["0136 Single Number", "0137 Single Number II", "0268 Missing Number"]
---

# 0260. Single Number III

## ⚡ 30-Second Summary
**Pattern:** XOR, then partition
**Key insight:** XOR of everything cancels the pairs and leaves `x = a ^ b` (a ≠ b, so x ≠ 0). Any set bit of x is a bit where a and b differ. Take the lowest one, `x & −x`, and split all numbers into "bit set" and "bit clear" groups. Pairs land together, a and b land apart, so XOR-ing each group gives a and b.
**Go-to:** XOR + split by lowest set bit, O(n) time, O(1) space

## Problem
Every number in the array appears exactly twice except two numbers that appear once. Return those two (any order) in linear time and constant extra space. [LeetCode](https://leetcode.com/problems/single-number-iii/)

**Examples:**
```
Input:  nums = [1,2,1,3,2,5]
Output: [3,5]
Why:    1 and 2 appear twice; 3 and 5 once.

Input:  nums = [-1,0]
Output: [-1,0]
Why:    Both appear once.

Input:  nums = [0,1]
Output: [1,0]
Why:    Both appear once; any order is accepted.
```

**Constraints:**
- 2 ≤ n ≤ 3 · 10⁴; values span the full 32-bit range.
- O(n) time, O(1) extra space.

## Hints
<details><summary>Hint 1</summary>
XOR of everything gives you something about the two answers. What?
</details>
<details><summary>Hint 2</summary>
x = a ^ b. Since a ≠ b, x has at least one set bit. What does that bit tell you?
</details>
<details><summary>Hint 3</summary>
Let d = x & −x. XOR the numbers with (num & d) ≠ 0 into one value and the rest into another. Those two values are the answers.
</details>

## Clarifying Questions
- Output order? (Any; the code prints sorted.)
- Exactly two singles and every other value exactly twice? (Yes.)

## Example Walkthrough
[1,2,1,3,2,5]: x = 3 ^ 5 = 110₂ → d = 010₂. Bit set: 2, 3, 2 → XOR = 3. Bit clear: 1, 1, 5 → XOR = 5. Answer [3,5].

## Approaches

### 1. Hash Map Counts: O(n) time, O(n) space
Count each value, return the two with count 1.

### 2. XOR + Split by Lowest Set Bit ⭐ Go-to: O(n) time, O(1) space
**Why it's the go-to:** meets the O(1) space requirement; the classic follow-up to 0136.

## Dry Run (Approach 2)
nums = [0, −2³¹, 3, 3] (the tricky overflow case).

| step | value |
|------|-------|
| x = XOR all | 0 ^ −2³¹ = −2³¹ (bit 31 only) |
| d = x & −x | −2³¹ (in C++ compute on unsigned: −x overflows int) |
| bit-31 group | −2³¹ → a = −2³¹ |
| other group | 0, 3, 3 → b = 0 |

Answer **[−2³¹, 0]**.

## Edge Case Check
- Answers 0 and something → still split correctly. ✅
- a ^ b = INT_MIN → `-x` overflows signed int in C++; use unsigned. ✅
- n = 2 → both elements. ✅

## ⚠️ Pitfalls
- **C++ `x & -x` with x = INT_MIN:** signed overflow (UB). Cast to `unsigned` first.
- **Python negatives:** `x & -x` works on Python's infinite two's complement, so no masking is needed here.
- **Using `x & 1` as the split bit:** wrong whenever a and b have the same parity.

## 🎯 What the Interviewer Wants
- Building from 0136 to the partition idea.
- Explaining why one differing bit is enough.

## Follow-ups
- **One single, others twice:** [LC 0136 Single Number](../01-0136-single-number/)
- **One single, others three times:** [LC 0137 Single Number II](../12-0137-single-number-ii/)
- **XOR to find a missing value:** [LC 0268 Missing Number](../02-0268-missing-number/)
