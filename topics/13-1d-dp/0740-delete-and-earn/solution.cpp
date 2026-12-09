/*
 * 0740. Delete and Earn  |  Medium  |  1-D DP
 * Link: https://leetcode.com/problems/delete-and-earn/
 *
 * Problem: Taking value v earns v but deletes every v-1 and v+1. Max total.
 *
 * Examples:
 *   [3,4,2]          -> 6
 *   [2,2,3,3,3,4]    -> 9
 *   [5]              -> 5
 *   [1,3,5]          -> 9   (no conflicts)
 *   [1,1,1,2,4,5,5,5,6] -> 18  (three 1s + three 5s)
 *
 * Approaches:
 *   1. Sorted distinct values + gap check   O(n log n) time, O(n) space
 *   2. Value buckets + House Robber  ⭐      O(n + maxV) time, O(maxV) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Sorted Distinct Values + Gap Check ----------
int deleteAndEarnSorted(const vector<int>& nums) {
    map<int, int> sum;                           // value -> total points, sorted by value
    for (int x : nums) sum[x] += x;
    int prev1 = 0, prev2 = 0, lastVal = INT_MIN;
    for (auto [v, pts] : sum) {
        int cur = (v == lastVal + 1) ? max(prev1, prev2 + pts)   // conflicts with previous value
                                     : prev1 + pts;               // gap: no conflict, just add
        prev2 = prev1;
        prev1 = cur;
        lastVal = v;
    }
    return prev1;
}

// ---------- Approach 2: Value Buckets + House Robber ⭐ ----------
int deleteAndEarn(const vector<int>& nums) {
    int mx = *max_element(nums.begin(), nums.end());
    vector<int> points(mx + 1, 0);
    for (int x : nums) points[x] += x;           // taking v means taking every copy
    int prev2 = 0, prev1 = 0;                    // dp[v-2], dp[v-1]
    for (int v = 0; v <= mx; v++) {
        int cur = max(prev1, prev2 + points[v]); // House Robber over the value axis
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{3, 4, 2}, {2, 2, 3, 3, 3, 4}, {5}, {1, 3, 5}, {1, 1, 1, 2, 4, 5, 5, 5, 6}};
    for (auto& t : tests) {
        cout << "sorted : " << deleteAndEarnSorted(t) << "\n";
        cout << "buckets: " << deleteAndEarn(t) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - map<int,int> iterates keys in sorted order, so it doubles as "sorted distinct values".
 * - *max_element(begin, end) gives the largest value for sizing the bucket array.
 * - Two rolling ints (prev2, prev1) replace the dp array.
 */
