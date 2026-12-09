/*
 * 0377. Combination Sum IV  |  Medium  |  1-D DP
 * Link: https://leetcode.com/problems/combination-sum-iv/
 *
 * Problem: Count ORDERED sequences of nums (reusable) that sum to target.
 *
 * Examples:
 *   [1,2,3], 4        -> 7
 *   [9], 3            -> 0
 *   [1], 5            -> 1
 *   [2,3,5], 8        -> 6   (2222, 233, 323, 332, 35, 53)
 *   [3,33,333], 10000 -> 0   (not a multiple of 3; intermediates overflow 32 bits)
 *
 * Approaches:
 *   1. Top-down memo        O(target * n) time, O(target) space
 *   2. Bottom-up DP  ⭐     O(target * n) time, O(target) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Top-down Memo ----------
unsigned waysMemo(const vector<int>& nums, int t, vector<long long>& memo) {
    if (t == 0) return 1;
    if (memo[t] != -1) return memo[t];
    unsigned total = 0;
    for (int x : nums)
        if (x <= t) total += waysMemo(nums, t - x, memo);   // last number is x
    return memo[t] = total;
}

int combinationSum4Memo(const vector<int>& nums, int target) {
    vector<long long> memo(target + 1, -1);
    return waysMemo(nums, target, memo);
}

// ---------- Approach 2: Bottom-up DP ⭐ ----------
int combinationSum4(const vector<int>& nums, int target) {
    vector<unsigned> dp(target + 1, 0);        // unsigned: overflow wraps (defined); answer still exact
    dp[0] = 1;
    for (int t = 1; t <= target; t++)          // target OUTSIDE -> order matters
        for (int x : nums)
            if (x <= t) dp[t] += dp[t - x];
    return dp[target];
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<int>, int>> tests = {{{1, 2, 3}, 4}, {{9}, 3}, {{1}, 5}, {{2, 3, 5}, 8}, {{3, 33, 333}, 10000}};
    for (auto& [nums, target] : tests) {
        cout << "memo  : " << combinationSum4Memo(nums, target) << "\n";
        cout << "bottom: " << combinationSum4(nums, target) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Unsigned overflow wraps modulo 2^32 (signed overflow is undefined behaviour).
 * - Loop order decides the count: target outer = permutations, items outer = combinations.
 * - vector<long long> memo(n, -1) uses -1 as "not computed".
 */
