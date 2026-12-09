/*
 * 1547. Minimum Cost to Cut a Stick  |  Hard  |  2-D Dynamic Programming
 * Link: https://leetcode.com/problems/minimum-cost-to-cut-a-stick/
 *
 * Problem: Cut a stick of length n at all given positions in any order; each cut
 *          costs the current piece's length. Minimise the total.
 *
 * Examples:
 *   n=7,  cuts=[1,3,4,5]      -> 16
 *   n=9,  cuts=[5,6,1,4,2]    -> 22
 *   n=10, cuts=[5]            -> 10
 *   n=4,  cuts=[1,2,3]        -> 8
 *
 * Approaches:
 *   1. Plain recursion on (left, right)     exponential time, O(m) space
 *   2. Interval DP on sorted cuts  ⭐       O(m^3) time, O(m^2) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Plain Recursion on (left, right) ----------
int cutCost(int lo, int hi, const vector<int>& cuts) {
    int best = INT_MAX;
    for (int x : cuts)
        if (lo < x && x < hi)                       // x is the first cut in this piece
            best = min(best, (hi - lo) + cutCost(lo, x, cuts) + cutCost(x, hi, cuts));
    return best == INT_MAX ? 0 : best;              // no cut inside: free
}

int minCostRecursive(int n, const vector<int>& cuts) { return cutCost(0, n, cuts); }

// ---------- Approach 2: Interval DP on Sorted Cuts ⭐ ----------
int minCost(int n, vector<int> cuts) {
    sort(cuts.begin(), cuts.end());
    cuts.insert(cuts.begin(), 0);                   // sentinels: the two stick ends
    cuts.push_back(n);
    int m = cuts.size();
    vector<vector<int>> dp(m, vector<int>(m, 0));   // dp[i][i+1] = 0: nothing to cut
    for (int len = 2; len < m; len++)
        for (int i = 0; i + len < m; i++) {
            int j = i + len;
            dp[i][j] = INT_MAX;
            for (int k = i + 1; k < j; k++) dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j]);
            dp[i][j] += cuts[j] - cuts[i];          // the first cut costs the piece length
        }
    return dp[0][m - 1];
}

// ---------- Driver ----------
int main() {
    vector<pair<int, vector<int>>> tests = {{7, {1, 3, 4, 5}}, {9, {5, 6, 1, 4, 2}}, {10, {5}}, {4, {1, 2, 3}}};
    for (auto& [n, c] : tests) {
        cout << "recursive: " << minCostRecursive(n, c) << "\n";
        cout << "interval : " << minCost(n, c) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - Taking vector<int> cuts by value lets the function sort and pad its own copy.
 * - v.insert(v.begin(), x) prepends (O(m), fine once).
 * - Add the piece length after the min loop so INT_MAX is never added to.
 */
