/*
 * 1024. Video Stitching  |  Medium  |  Greedy
 * Link: https://leetcode.com/problems/video-stitching/
 *
 * Problem: Min clips [start,end] whose union covers [0,time]; -1 if impossible.
 *
 * Examples:
 *   [[0,2],[4,6],[8,10],[1,9],[1,5],[5,9]], time=10                  -> 3
 *   [[0,1],[1,2]], time=5                                            -> -1
 *   [[0,1],[6,8],[0,2],[5,6],[0,4],[0,3],[6,7],[1,3],[4,7],[1,4],
 *    [2,5],[2,6],[3,4],[4,5],[5,7],[6,9]], time=9                    -> 3
 *   [[0,4],[2,8]], time=5                                            -> 2
 *   [[1,5]], time=3                                                  -> -1   (nothing at 0)
 *
 * Approaches:
 *   1. DP over time               O(T * n) time, O(T) space
 *   2. Greedy jump sweep  ⭐      O(n + T) time, O(T) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: DP over Time ----------
int videoStitchingDP(const vector<vector<int>>& clips, int time) {
    const int INF = 1e9;
    vector<int> dp(time + 1, INF);             // dp[t] = min clips covering [0, t]
    dp[0] = 0;
    for (int t = 1; t <= time; t++)
        for (auto& c : clips)
            if (c[0] < t && t <= c[1] && dp[c[0]] != INF) dp[t] = min(dp[t], dp[c[0]] + 1);
    return dp[time] == INF ? -1 : dp[time];
}

// ---------- Approach 2: Greedy Jump Sweep ⭐ ----------
int videoStitching(const vector<vector<int>>& clips, int time) {
    vector<int> reach(time, 0);                // reach[s] = farthest end of a clip starting at s
    for (auto& c : clips)
        if (c[0] < time) reach[c[0]] = max(reach[c[0]], c[1]);
    int count = 0, end = 0, far = 0;
    for (int t = 0; t < time; t++) {
        far = max(far, reach[t]);
        if (t == end) {                        // current coverage ends here: must take a clip
            if (far <= t) return -1;           // nothing extends past t -> gap
            count++;
            end = far;
            if (end >= time) break;
        }
    }
    return count;
}

// ---------- Driver ----------
int main() {
    vector<pair<vector<vector<int>>, int>> tests = {
        {{{0, 2}, {4, 6}, {8, 10}, {1, 9}, {1, 5}, {5, 9}}, 10},
        {{{0, 1}, {1, 2}}, 5},
        {{{0, 1}, {6, 8}, {0, 2}, {5, 6}, {0, 4}, {0, 3}, {6, 7}, {1, 3}, {4, 7}, {1, 4}, {2, 5}, {2, 6}, {3, 4}, {4, 5}, {5, 7}, {6, 9}}, 9},
        {{{0, 4}, {2, 8}}, 5},
        {{{1, 5}}, 3}};
    for (auto& [c, t] : tests) {
        cout << "dp    : " << videoStitchingDP(c, t) << "\n";
        cout << "greedy: " << videoStitching(c, t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - vector<int> reach(time, 0) sizes the "jump" array to the target, ignoring starts >= time.
 * - const int INF = 1e9; avoids INT_MAX + 1 overflow in dp + 1.
 * - for (auto& [c, t] : tests) unpacks pair<clips, time>.
 */
