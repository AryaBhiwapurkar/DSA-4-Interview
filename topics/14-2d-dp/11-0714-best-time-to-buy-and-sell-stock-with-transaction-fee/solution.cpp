/*
 * 0714. Best Time to Buy and Sell Stock with Transaction Fee  |  Medium  |  2-D DP
 * Link: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-transaction-fee/
 *
 * Problem: Unlimited trades, one share at a time, pay `fee` per completed trade. Max profit.
 *
 * Examples:
 *   [1,3,2,8,4,9], fee 2      -> 8
 *   [1,3,7,5,10,3], fee 3     -> 6
 *   [5], fee 1                -> 0
 *   [9,7,5,3], fee 0          -> 0
 *
 * Approaches:
 *   1. Memoised recursion on (day, holding)   O(n) time, O(n) space
 *   2. Hold/free state machine  ⭐             O(n) time, O(1) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Memoised Recursion ----------
int maxProfitMemo(const vector<int>& p, int fee) {
    int n = p.size();
    vector<array<int, 2>> memo(n, {INT_MIN, INT_MIN});
    function<int(int, int)> f = [&](int i, int h) -> int {
        if (i == n) return 0;
        if (memo[i][h] != INT_MIN) return memo[i][h];
        int skip = f(i + 1, h);
        int act = h ? p[i] - fee + f(i + 1, 0)    // sell (fee paid here)
                    : -p[i] + f(i + 1, 1);        // buy
        return memo[i][h] = max(skip, act);
    };
    return f(0, 0);
}

// ---------- Approach 2: Hold/Free State Machine ⭐ ----------
int maxProfit(const vector<int>& prices, int fee) {
    int hold = -prices[0], free = 0;
    for (size_t i = 1; i < prices.size(); i++) {
        int p = prices[i];
        free = max(free, hold + p - fee);   // sell today
        hold = max(hold, free - p);         // buy today
    }
    return free;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {{{1, 3, 2, 8, 4, 9}, 2}, {{1, 3, 7, 5, 10, 3}, 3}, {{5}, 1}, {{9, 7, 5, 3}, 0}};
    for (auto& [p, fee] : tests) {
        cout << "memo : " << maxProfitMemo(p, fee) << "\n";
        cout << "state: " << maxProfit(p, fee) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<array<int,2>> memo(n, {INT_MIN, INT_MIN}) gives a sentinel per (day, state).
 * - function<int(int,int)> allows a recursive lambda capturing by reference.
 * - return memo[i][h] = max(...) stores and returns in one statement.
 */
