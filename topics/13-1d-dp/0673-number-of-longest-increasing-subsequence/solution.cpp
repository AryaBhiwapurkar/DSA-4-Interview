/*
 * 0673. Number of Longest Increasing Subsequence  |  Medium  |  1-D DP
 * Link: https://leetcode.com/problems/number-of-longest-increasing-subsequence/
 *
 * Problem: How many strictly increasing subsequences have the maximum length?
 *
 * Examples:
 *   [1,3,5,4,7]          -> 2
 *   [2,2,2,2,2]          -> 5
 *   [1,2,4,3,5,4,7,2]    -> 3
 *   [5]                  -> 1
 *   [3,2,1]              -> 3
 *
 * Approaches:
 *   1. Enumerate subsequences          O(2^n * n) time, O(n) space
 *   2. O(n^2) DP with len + cnt  ⭐    O(n^2) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Enumerate Subsequences ----------
int findNumberOfLISBrute(const vector<int>& a) {
    int n = a.size(), bestLen = 0, ways = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        int last = INT_MIN, len = 0;
        bool ok = true;
        for (int i = 0; i < n && ok; i++)
            if (mask >> i & 1) {
                if (len > 0 && a[i] <= last) ok = false;   // must be strictly increasing
                last = a[i];
                len++;
            }
        if (!ok) continue;
        if (len > bestLen) { bestLen = len; ways = 1; }
        else if (len == bestLen) ways++;
    }
    return ways;
}

// ---------- Approach 2: O(n^2) DP with len + cnt ⭐ ----------
int findNumberOfLIS(const vector<int>& nums) {
    int n = nums.size();
    vector<int> len(n, 1), cnt(n, 1);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++) {
            if (nums[j] >= nums[i]) continue;
            if (len[j] + 1 > len[i]) { len[i] = len[j] + 1; cnt[i] = cnt[j]; }   // longer: replace
            else if (len[j] + 1 == len[i]) cnt[i] += cnt[j];                      // tie: add
        }
    int best = *max_element(len.begin(), len.end()), total = 0;
    for (int i = 0; i < n; i++)
        if (len[i] == best) total += cnt[i];   // longest may end anywhere
    return total;
}

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{1, 3, 5, 4, 7}, {2, 2, 2, 2, 2}, {1, 2, 4, 3, 5, 4, 7, 2}, {5}, {3, 2, 1}};
    for (auto& t : tests) {
        cout << "brute: " << findNumberOfLISBrute(t) << "\n";
        cout << "dp   : " << findNumberOfLIS(t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - mask >> i & 1 tests bit i (>> binds tighter than &).
 * - vector<int> len(n, 1), cnt(n, 1); declares two filled vectors in one line.
 * - *max_element(...) then a second pass collects every index with the max.
 */
