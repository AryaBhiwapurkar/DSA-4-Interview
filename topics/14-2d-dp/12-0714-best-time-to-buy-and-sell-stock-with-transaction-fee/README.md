---
number: 714
title: Best Time to Buy and Sell Stock with Transaction Fee
difficulty: Medium
topic: 2-D DP
pattern: State machine DP: hold / free, fee paid on sell
link: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-transaction-fee/
lists: [Interview Extras]
followup_of: ["0122 Best Time to Buy and Sell Stock II"]
related: ["0122 Best Time to Buy and Sell Stock II", "0309 Best Time to Buy and Sell Stock with Cooldown", "0188 Best Time to Buy and Sell Stock IV"]
---

# 0714. Best Time to Buy and Sell Stock with Transaction Fee

## ⚡ 30-Second Summary
**Pattern:** Two-state DP over days
**Key insight:** Each day you either **hold** a share or are **free**. `free = max(free, hold + price − fee)` (sell today) and `hold = max(hold, free − price)` (buy today). Two variables, one pass. Without the fee this is 0122; the fee is what stops the "take every rise" greedy from working.
**Go-to:** Hold/free state machine, O(n) time, O(1) space

## Problem
Given daily prices and a fee charged per completed transaction (buy + sell), return the max profit with unlimited transactions, holding at most one share at a time. [LeetCode](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-transaction-fee/)

**Examples:**
```
Input:  prices = [1,3,2,8,4,9], fee = 2
Output: 8
Why:    Buy 1 sell 8 (+5 after fee), buy 4 sell 9 (+3 after fee).

Input:  prices = [1,3,7,5,10,3], fee = 3
Output: 6
Why:    One long trade 1 → 10 nets 6; splitting it pays the fee twice for less.
```

**Constraints:**
- 1 ≤ n ≤ 5·10⁴; prices, fee ≤ 5·10⁴.

## Hints
<details><summary>Hint 1</summary>
At the end of each day, what are the only two situations you can be in?
</details>
<details><summary>Hint 2</summary>
Holding a share or not. Write the best profit for each in terms of yesterday's two values.
</details>
<details><summary>Hint 3</summary>
free' = max(free, hold + p − fee); hold' = max(hold, free − p). Start hold = −prices[0], free = 0. Answer = free.
</details>

## Clarifying Questions
- Fee per transaction or per action? (Once per buy-sell pair.)
- Hold multiple shares? (No, at most one.)
- Sell and buy on the same day? (Allowed; it just loses a fee.)

## Example Walkthrough
Example 1: buy at 1 (hold = −1). At 8: free = −1 + 8 − 2 = 5. At 4: hold = max(−1, 5 − 4) = 1. At 9: free = 1 + 9 − 2 = 8.

## Approaches

### 1. Memoised Recursion on (day, holding): O(n) time, O(n) space
`f(i, h)` = best from day i; choose skip, or buy/sell.

### 2. Hold/Free State Machine ⭐ Go-to: O(n) time, O(1) space
**Why it's the go-to:** the same template as 0122/0309/0123; two lines in the loop.

## Dry Run (Approach 2)
prices = [1,3,2,8,4,9], fee = 2.

| day | price | hold | free |
|-----|-------|------|------|
| 0 | 1 | −1 | 0 |
| 1 | 3 | −1 | max(0, −1+3−2)=0 |
| 2 | 2 | max(−1, 0−2)=−1 | 0 |
| 3 | 8 | −1 | max(0, −1+8−2)=5 |
| 4 | 4 | max(−1, 5−4)=1 | 5 |
| 5 | 9 | 1 | max(5, 1+9−2)=**8** |

## Edge Case Check
- One day → 0. ✅
- Falling prices → 0 (never buy). ✅
- Rises smaller than the fee → 0. ✅

## ⚠️ Pitfalls
- **Charging the fee on both buy and sell:** once per transaction.
- **Greedy "sum of rises":** breaks once fees exist (Example 2).
- **Updating in the wrong order with stale values:** using the new free in hold is fine here (same-day sell+buy only loses money), but be deliberate.

## 🎯 What the Interviewer Wants
- Modelling as states and transitions.
- O(1) space and the link to the other stock problems.

## Follow-ups
- **No fee:** [LC 0122 Best Time to Buy and Sell Stock II](../../15-greedy/01-0122-best-time-to-buy-and-sell-stock-ii/)
- **Cooldown instead of fee:** [LC 0309 Best Time to Buy and Sell Stock with Cooldown](../11-0309-best-time-to-buy-and-sell-stock-with-cooldown/)
- **At most k transactions:** [LC 0188 Best Time to Buy and Sell Stock IV](../33-0188-best-time-to-buy-and-sell-stock-iv/)
