/*
 * 1383. Maximum Performance of a Team  |  Hard  |  Heap / Priority Queue
 * Link: https://leetcode.com/problems/maximum-performance-of-a-team/
 *
 * Problem: Pick at most k engineers; performance = sum(speed) * min(efficiency).
 *          Return the max performance mod 1e9+7.
 *
 * Examples:
 *   n=6, speed=[2,10,3,1,5,8], eff=[5,4,3,9,7,2], k=2   -> 60
 *   n=6, speed=[2,10,3,1,5,8], eff=[5,4,3,9,7,2], k=3   -> 68
 *   n=6, speed=[2,10,3,1,5,8], eff=[5,4,3,9,7,2], k=4   -> 72
 *   n=3, speed=[100000,100000,100000], eff=[100000000,100000000,100000000], k=3
 *                                                       -> 999790007  (3e13 mod 1e9+7)
 *
 * Approaches:
 *   1. Try every team                         O(2^n * n) time, O(n) space
 *   2. Sort by efficiency + min-heap  ⭐      O(n log n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

// ---------- Approach 1: Try Every Team ----------
int maxPerformanceBrute(int n, const vector<int>& speed, const vector<int>& eff, int k) {
    long long best = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        if (__builtin_popcount(mask) > k) continue;
        long long sum = 0, mn = LLONG_MAX;
        for (int i = 0; i < n; i++)
            if (mask >> i & 1) { sum += speed[i]; mn = min(mn, (long long)eff[i]); }
        best = max(best, sum * mn);
    }
    return best % MOD;
}

// ---------- Approach 2: Sort by Efficiency + Min-heap ⭐ ----------
int maxPerformance(int n, const vector<int>& speed, const vector<int>& efficiency, int k) {
    vector<pair<int, int>> eng;                          // (efficiency, speed)
    for (int i = 0; i < n; i++) eng.push_back({efficiency[i], speed[i]});
    sort(eng.rbegin(), eng.rend());                      // efficiency descending
    priority_queue<int, vector<int>, greater<int>> heap; // the k fastest so far
    long long sum = 0, best = 0;
    for (auto [e, s] : eng) {
        heap.push(s);
        sum += s;
        if ((int)heap.size() > k) { sum -= heap.top(); heap.pop(); }
        best = max(best, sum * e);                       // e is this team's min; any size <= k counts
    }
    return best % MOD;                                   // mod once, after the max
}

// ---------- Driver ----------
int main() {
    vector<int> s = {2, 10, 3, 1, 5, 8}, e = {5, 4, 3, 9, 7, 2};
    vector<tuple<int, vector<int>, vector<int>, int>> tests = {
        {6, s, e, 2}, {6, s, e, 3}, {6, s, e, 4},
        {3, {100000, 100000, 100000}, {100000000, 100000000, 100000000}, 3}};
    for (auto& [n, sp, ef, k] : tests) {
        cout << "brute: " << maxPerformanceBrute(n, sp, ef, k) << "\n";
        cout << "heap : " << maxPerformance(n, sp, ef, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - sort(v.rbegin(), v.rend()) sorts descending (pairs compare by first, then second).
 * - 1'000'000'007 uses C++14 digit separators.
 * - Keep `best` as the real long long max and apply % MOD only when returning.
 */
