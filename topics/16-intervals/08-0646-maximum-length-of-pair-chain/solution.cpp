/*
 * 0646. Maximum Length of Pair Chain  |  Medium  |  Intervals
 * Link: https://leetcode.com/problems/maximum-length-of-pair-chain/
 *
 * Problem: Longest chain of pairs where each next left > previous right
 *          (pairs may be reordered).
 *
 * Examples:
 *   [[1,2],[2,3],[3,4]]                  -> 2
 *   [[1,2],[7,8],[4,5]]                  -> 3
 *   [[-10,-8],[8,9],[-5,0],[6,10],[-6,-4],[1,7],[9,10],[-4,7]]   -> 4
 *   [[1,5]]                              -> 1
 *
 * Approaches:
 *   1. Sort by start + LIS-style DP    O(n^2) time, O(n) space
 *   2. Sort by end + greedy  ⭐        O(n log n) time, O(1) extra space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Sort by Start + LIS-style DP ----------
int findLongestChainDP(vector<vector<int>> pairs) {
    sort(pairs.begin(), pairs.end());
    int n = pairs.size(), best = 0;
    vector<int> dp(n, 1);                      // dp[i] = longest chain ending with pair i
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++)
            if (pairs[j][1] < pairs[i][0]) dp[i] = max(dp[i], dp[j] + 1);
        best = max(best, dp[i]);
    }
    return best;
}

// ---------- Approach 2: Sort by End + Greedy ⭐ ----------
int findLongestChain(vector<vector<int>> pairs) {
    sort(pairs.begin(), pairs.end(), [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
    int cur = INT_MIN, len = 0;
    for (auto& p : pairs)
        if (p[0] > cur) {                      // strictly after the last chosen end
            cur = p[1];                        // earliest end leaves the most room
            len++;
        }
    return len;
}

// ---------- Driver ----------
int main() {
    vector<vector<vector<int>>> tests = {{{1, 2}, {2, 3}, {3, 4}},
                                         {{1, 2}, {7, 8}, {4, 5}},
                                         {{-10, -8}, {8, 9}, {-5, 0}, {6, 10}, {-6, -4}, {1, 7}, {9, 10}, {-4, 7}},
                                         {{1, 5}}};
    for (auto& t : tests) {
        cout << "dp    : " << findLongestChainDP(t) << "\n";
        cout << "greedy: " << findLongestChain(t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Take the vector by value when the function sorts it, so the caller's copy is untouched.
 * - sort with a lambda comparing a[1] < b[1] orders by end.
 * - INT_MIN as the "nothing chosen yet" end works because left >= -1000.
 */
