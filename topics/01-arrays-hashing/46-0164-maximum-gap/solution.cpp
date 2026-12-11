/*
 * 0164. Maximum Gap  |  Medium  |  Arrays & Hashing
 * Link: https://leetcode.com/problems/maximum-gap/
 *
 * Problem: Largest difference between neighbours in sorted order (0 if n < 2),
 *          in linear time and space.
 *
 * Examples:
 *   [3,6,9,1]        -> 3
 *   [10]             -> 0
 *   [1,1,1,1]        -> 0
 *   [1,10000000]     -> 9999999
 *   [1,3,100]        -> 97
 *   [100,3,2,1]      -> 97
 *
 * Approaches:
 *   1. Sort and scan                 O(n log n) time, O(n) space
 *   2. Pigeonhole buckets  ⭐        O(n) time, O(n) space   <- go-to
 */

#include <bits/stdc++.h>
using namespace std;

// ---------- Approach 1: Sort and Scan ----------
int maximumGapSort(vector<int> a) {
    sort(a.begin(), a.end());
    int best = 0;
    for (size_t i = 1; i < a.size(); i++) best = max(best, a[i] - a[i - 1]);
    return best;
}

// ---------- Approach 2: Pigeonhole Buckets ⭐ ----------
int maximumGap(const vector<int>& nums) {
    int n = nums.size();
    if (n < 2) return 0;
    auto [mn, mx] = minmax_element(nums.begin(), nums.end());
    int lo = *mn, hi = *mx;
    if (lo == hi) return 0;
    int width = max(1, (hi - lo) / (n - 1));           // never 0
    int count = (hi - lo) / width + 1;
    vector<int> bmin(count, INT_MAX), bmax(count, INT_MIN);
    for (int x : nums) {
        int b = (x - lo) / width;
        bmin[b] = min(bmin[b], x);
        bmax[b] = max(bmax[b], x);
    }
    int best = 0, prev = bmax[0];                      // bucket 0 always holds lo
    for (int b = 1; b < count; b++) {
        if (bmin[b] == INT_MAX) continue;              // empty bucket
        best = max(best, bmin[b] - prev);              // the gap is always between buckets
        prev = bmax[b];
    }
    return best;
}

// ---------- Driver ----------
int main() {
    vector<vector<int>> tests = {{3, 6, 9, 1}, {10}, {1, 1, 1, 1}, {1, 10000000}, {1, 3, 100}, {100, 3, 2, 1}};
    for (auto& nums : tests) {
        cout << "sort   : " << maximumGapSort(nums) << "\n";
        cout << "buckets: " << maximumGap(nums) << "\n";
        cout << "---\n";
    }
}

/*
 * Syntax notes (C++):
 * - auto [mn, mx] = minmax_element(b, e); returns iterators to the min and max in one pass.
 * - INT_MAX / INT_MIN act as "empty" sentinels for per-bucket min / max.
 * - Clamp a computed width with max(1, ...) to avoid dividing by zero.
 */
