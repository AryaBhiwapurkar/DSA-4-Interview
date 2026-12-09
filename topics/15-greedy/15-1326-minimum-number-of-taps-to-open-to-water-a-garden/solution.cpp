/*
 * 1326. Minimum Number of Taps to Open to Water a Garden  |  Hard  |  Greedy
 * Link: https://leetcode.com/problems/minimum-number-of-taps-to-open-to-water-a-garden/
 *
 * Problem: Tap i waters [i - ranges[i], i + ranges[i]]. Min taps to water the
 *          whole segment [0, n]; -1 if impossible.
 *
 * Examples:
 *   n=5, [3,4,1,1,0,0]          -> 1
 *   n=3, [0,0,0,0]              -> -1
 *   n=7, [1,2,1,0,2,1,0,1]      -> 3
 *   n=8, [4,0,0,0,0,0,0,0,4]    -> 2
 *   n=8, [4,0,0,0,4,0,0,0,4]    -> 1
 *
 * Approaches:
 *   1. DP over positions               O(n * R) time, O(n) space
 *   2. Reach array + jump sweep  ⭐    O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: DP over Positions ----------
int minTapsDP(int n, const vector<int>& ranges) {
    const int INF = 1e9;
    vector<int> dp(n + 1, INF);                // dp[x] = min taps watering [0, x]
    dp[0] = 0;
    vector<pair<int, int>> taps;
    for (int i = 0; i <= n; i++) taps.push_back({max(0, i - ranges[i]), min(n, i + ranges[i])});
    sort(taps.begin(), taps.end());            // by left end, so dp[l] is final when used
    for (auto [l, r] : taps) {
        if (dp[l] == INF) continue;
        for (int x = l + 1; x <= r; x++) dp[x] = min(dp[x], dp[l] + 1);
    }
    return dp[n] == INF ? -1 : dp[n];
}

// ---------- Approach 2: Reach Array + Jump Sweep ⭐ ----------
int minTaps(int n, const vector<int>& ranges) {
    vector<int> reach(n + 1, 0);               // reach[l] = farthest right end from left end l
    for (int i = 0; i <= n; i++) {
        int l = max(0, i - ranges[i]), r = min(n, i + ranges[i]);
        reach[l] = max(reach[l], r);
    }
    int taps = 0, end = 0, far = 0;
    for (int i = 0; i < n; i++) {
        far = max(far, reach[i]);
        if (i == end) {                        // coverage ends here: open another tap
            if (far <= i) return -1;           // nothing waters past i
            taps++;
            end = far;
            if (end >= n) break;
        }
    }
    return taps;
}

// ---------- Driver ----------
int main() {
    vector<pair<int, vector<int>>> tests = {{5, {3, 4, 1, 1, 0, 0}},
                                            {3, {0, 0, 0, 0}},
                                            {7, {1, 2, 1, 0, 2, 1, 0, 1}},
                                            {8, {4, 0, 0, 0, 0, 0, 0, 0, 4}},
                                            {8, {4, 0, 0, 0, 4, 0, 0, 0, 4}}};
    for (auto& [n, r] : tests) {
        cout << "dp    : " << minTapsDP(n, r) << "\n";
        cout << "greedy: " << minTaps(n, r) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - max(0, i - r) / min(n, i + r) clip an interval to the garden.
 * - sort on vector<pair<int,int>> orders by first, then second.
 * - for (auto [l, r] : taps) copies each pair into two named ints.
 */
