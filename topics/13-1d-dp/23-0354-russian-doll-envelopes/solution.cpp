/*
 * 0354. Russian Doll Envelopes  |  Hard  |  1-D DP
 * Link: https://leetcode.com/problems/russian-doll-envelopes/
 *
 * Problem: Max number of envelopes nested (both dimensions strictly smaller).
 *
 * Examples:
 *   [[5,4],[6,4],[6,7],[2,3]]                     -> 3
 *   [[1,1],[1,1],[1,1]]                           -> 1
 *   [[4,5],[4,6],[6,7],[2,3],[1,1]]               -> 4
 *   [[1,3],[3,5],[6,7],[6,8],[8,4],[9,5]]         -> 3
 *   [[7,7]]                                       -> 1
 *
 * Approaches:
 *   1. Sort + O(n^2) DP                              O(n^2) time, O(n) space
 *   2. Sort (w asc, h desc) + LIS binary search  ⭐  O(n log n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Sort + O(n^2) DP ----------
int maxEnvelopesQuadratic(vector<vector<int>> env) {
    sort(env.begin(), env.end());
    int n = env.size(), best = 0;
    vector<int> dp(n, 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++)
            if (env[j][0] < env[i][0] && env[j][1] < env[i][1]) dp[i] = max(dp[i], dp[j] + 1);
        best = max(best, dp[i]);
    }
    return best;
}

// ---------- Approach 2: Sort (w asc, h desc) + LIS with Binary Search ⭐ ----------
int maxEnvelopes(vector<vector<int>> envelopes) {
    sort(envelopes.begin(), envelopes.end(), [](const vector<int>& a, const vector<int>& b) {
        return a[0] != b[0] ? a[0] < b[0] : a[1] > b[1];   // equal widths: taller first
    });
    vector<int> tails;                         // tails[k] = smallest end height of a chain of length k+1
    for (auto& e : envelopes) {
        auto it = lower_bound(tails.begin(), tails.end(), e[1]);   // lower_bound -> strictly increasing
        if (it == tails.end()) tails.push_back(e[1]);
        else *it = e[1];
    }
    return tails.size();
}

// ---------- Driver ----------
int main() {
    vector<vector<vector<int>>> tests = {{{5, 4}, {6, 4}, {6, 7}, {2, 3}},
                                         {{1, 1}, {1, 1}, {1, 1}},
                                         {{4, 5}, {4, 6}, {6, 7}, {2, 3}, {1, 1}},
                                         {{1, 3}, {3, 5}, {6, 7}, {6, 8}, {8, 4}, {9, 5}},
                                         {{7, 7}}};
    for (auto& t : tests) {
        cout << "quadratic: " << maxEnvelopesQuadratic(t) << "\n";
        cout << "lis      : " << maxEnvelopes(t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Comparator a[0] != b[0] ? a[0] < b[0] : a[1] > b[1] = asc by width, desc by height.
 * - lower_bound gives strict LIS; upper_bound would give non-decreasing.
 * - *it = value overwrites in place through the iterator.
 */
