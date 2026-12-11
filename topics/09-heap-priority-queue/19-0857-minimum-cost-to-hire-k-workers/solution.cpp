/*
 * 0857. Minimum Cost to Hire K Workers  |  Hard  |  Heap / Priority Queue
 * Link: https://leetcode.com/problems/minimum-cost-to-hire-k-workers/
 *
 * Problem: Hire k workers; pay proportional to quality, each at least their
 *          wage. Minimise total pay.
 *
 * Examples:
 *   quality [10,20,5],      wage [70,50,30],   k=2   -> 105.00000
 *   quality [3,1,10,10,1],  wage [4,8,2,2,7],  k=3   -> 30.66667
 *   quality [1],            wage [5],          k=1   -> 5.00000
 *   quality [4,4,4],        wage [8,8,8],      k=2   -> 16.00000
 *
 * Approaches:
 *   1. Try each captain                     O(n^2 log n) time, O(n) space
 *   2. Sort by ratio + max-heap  ⭐         O(n log n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Try Each Captain ----------
double mincostToHireWorkersBrute(const vector<int>& q, const vector<int>& w, int k) {
    int n = q.size();
    double best = DBL_MAX;
    for (int i = 0; i < n; i++) {
        double r = (double)w[i] / q[i];
        vector<int> qs;
        for (int j = 0; j < n; j++)
            if ((double)w[j] / q[j] <= r) qs.push_back(q[j]);   // can be paid at rate r
        if ((int)qs.size() < k) continue;
        sort(qs.begin(), qs.end());
        best = min(best, r * accumulate(qs.begin(), qs.begin() + k, 0));
    }
    return best;
}

// ---------- Approach 2: Sort by Ratio + Max-heap ⭐ ----------
double mincostToHireWorkers(const vector<int>& quality, const vector<int>& wage, int k) {
    int n = quality.size();
    vector<pair<double, int>> workers;         // (ratio, quality)
    for (int i = 0; i < n; i++) workers.push_back({(double)wage[i] / quality[i], quality[i]});
    sort(workers.begin(), workers.end());
    priority_queue<int> pq;                    // max-heap: evict the largest quality
    int sumQ = 0;
    double best = DBL_MAX;
    for (auto& [r, q] : workers) {
        pq.push(q);
        sumQ += q;
        if ((int)pq.size() > k) { sumQ -= pq.top(); pq.pop(); }
        if ((int)pq.size() == k) best = min(best, r * sumQ);   // r = max ratio so far
    }
    return best;
}

// ---------- Driver ----------
int main() {
    vector<tuple<vector<int>, vector<int>, int>> tests = {{{10, 20, 5}, {70, 50, 30}, 2},
                                                          {{3, 1, 10, 10, 1}, {4, 8, 2, 2, 7}, 3},
                                                          {{1}, {5}, 1},
                                                          {{4, 4, 4}, {8, 8, 8}, 2}};
    cout << fixed << setprecision(5);
    for (auto& [q, w, k] : tests) {
        cout << "captain: " << mincostToHireWorkersBrute(q, w, k) << "\n";
        cout << "heap   : " << mincostToHireWorkers(q, w, k) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - (double)wage / quality: cast before dividing, or the ratio truncates.
 * - accumulate(b, b + k, 0) sums the first k elements (int start value -> int sum).
 * - Sorting vector<pair<double,int>> orders by ratio first.
 * - cout << fixed << setprecision(5) prints 30.66667.
 */
